#include "global.h"
#include "overworld_wild.h"
#include "battle_setup.h"
#include "event_data.h"
#include "event_object_movement.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "metatile_behavior.h"
#include "overworld.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "wild_encounter.h"
#include "constants/event_object_movement.h"
#include "constants/event_objects.h"
#include "constants/pokemon.h"
#include "constants/trainer_types.h"

#define OW_WILD_MAX_REROLLS   16
#define OW_WILD_CELL_COUNT    72
#define OW_WILD_SPAWN_DELAY   30 // frames after spawn before first wander roll
#define OW_WILD_MAX_SLOTS     2
#define OW_WILD_SLOT_NONE     OW_WILD_MAX_SLOTS // EWRAM must zero-init; 2 = "none"

enum
{
    OW_WILD_STATE_NONE,
    OW_WILD_STATE_ACTIVE,
    OW_WILD_STATE_STARTING_BATTLE,
};

struct OwWildSlot
{
    u8 state;
    u8 objectId;
    u8 wanderTimer;
    bool8 surfing;
    s16 x;
    s16 y;
    struct Pokemon pending;
};

static EWRAM_DATA struct OwWildSlot sOwWildSlots[OW_WILD_MAX_SLOTS];
static EWRAM_DATA bool8 sOwWildPaused;
static EWRAM_DATA u8 sOwWildEngagedSlot; // OW_WILD_SLOT_NONE when idle
static EWRAM_DATA u8 sOwWildQueuedSlot;  // OW_WILD_SLOT_NONE when idle

static const u8 sOwWildLocalIds[OW_WILD_MAX_SLOTS] = {
    OBJ_EVENT_ID_OW_WILD,
    OBJ_EVENT_ID_OW_WILD_2,
};

static u16 GetOwWildGraphicsId(struct Pokemon *mon, bool8 allowShinyGfx)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    bool32 shiny = allowShinyGfx && IsMonShiny(mon);
    bool32 female = GetMonGender(mon) == MON_FEMALE;

    return species + OBJ_EVENT_MON
        + (shiny ? OBJ_EVENT_MON_SHINY : 0)
        + (female ? OBJ_EVENT_MON_FEMALE : 0);
}

static bool8 OwWildHasGraphics(struct Pokemon *mon, bool8 shiny)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    bool32 female = GetMonGender(mon) == MON_FEMALE;
    return SpeciesToGraphicsInfo(species, shiny, female) != NULL;
}

static u8 Chebyshev(s8 x, s8 y)
{
    u8 ax = (x < 0) ? -x : x;
    u8 ay = (y < 0) ? -y : y;
    return (ax > ay) ? ax : ay;
}

// Map roll 0-1023 onto one of 72 cells (d4:8 each, d3:12 each, d2:30 each).
static u8 RollToCellIndex(u16 roll)
{
    if (roll < 256)
        return roll / 8;
    if (roll < 544)
        return 32 + (roll - 256) / 12;
    return 56 + (roll - 544) / 30;
}

// Corner-ring d4 cells remapped to cardinal stubs at |coord|=5.
// Same cell count / odds; only the landing tile changes.
static void RemapOwWildSpawnOffset(s8 *dx, s8 *dy)
{
    static const s8 sRemap[][4] =
    {
        {-4, -4, -5,  1},
        {-4, -3, -5,  0},
        {-3, -4, -5, -1},
        {-4,  4,  1,  5},
        {-4,  3,  0,  5},
        {-3,  4, -1,  5},
        { 4,  4,  5, -1},
        { 4,  3,  5,  0},
        { 3,  4,  5,  1},
        { 4, -4,  1, -5},
        { 4, -3,  0, -5},
        { 3, -4, -1, -5},
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sRemap); i++)
    {
        if (*dx == sRemap[i][0] && *dy == sRemap[i][1])
        {
            *dx = sRemap[i][2];
            *dy = sRemap[i][3];
            return;
        }
    }
}

static void CellIndexToOffset(u8 index, s8 *dx, s8 *dy)
{
    u8 wantDist;
    u8 count = 0;
    s8 y, x;

    if (index < 32)
    {
        wantDist = 4;
    }
    else if (index < 56)
    {
        wantDist = 3;
        index -= 32;
    }
    else
    {
        wantDist = 2;
        index -= 56;
    }

    for (y = 4; y >= -4; y--)
    {
        for (x = -4; x <= 4; x++)
        {
            if (Chebyshev(x, y) != wantDist)
                continue;
            if (count == index)
            {
                *dx = x;
                *dy = y;
                RemapOwWildSpawnOffset(dx, dy);
                return;
            }
            count++;
        }
    }

    *dx = 0;
    *dy = 2;
}

static void GetPlayerAbsCoords(s16 *x, s16 *y)
{
    *x = gSaveBlock1Ptr->pos.x + MAP_OFFSET;
    *y = gSaveBlock1Ptr->pos.y + MAP_OFFSET;
}

static bool8 TileOccupied(s16 x, s16 y)
{
    u8 i;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active
         && gObjectEvents[i].currentCoords.x == x
         && gObjectEvents[i].currentCoords.y == y)
            return TRUE;
    }
    return FALSE;
}

// Spawn stays on encounter terrain (grass / surf water). Wander may leave grass onto
// any walkable non-water land tile — leaving grass must not despawn the sprite.
static bool8 IsOwWildTileValid(s16 x, s16 y, bool8 surfing, bool8 forSpawn)
{
    u8 behavior;

    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    if (TileOccupied(x, y))
        return FALSE;

    behavior = MapGridGetMetatileBehaviorAt(x, y);
    if (surfing)
    {
        if (!MetatileBehavior_IsSurfableWaterOrUnderwater(behavior)
         && !MetatileBehavior_IsWaterWildEncounter(behavior))
            return FALSE;
    }
    else if (forSpawn)
    {
        if (!MetatileBehavior_IsLandWildEncounter(behavior))
            return FALSE;
    }
    else
    {
        // Wander: walkable land only (may leave grass).
        if (MetatileBehavior_IsSurfableWaterOrUnderwater(behavior))
            return FALSE;
    }

    return TRUE;
}

static bool8 PickSpawnTile(s16 *outX, s16 *outY, bool8 surfing)
{
    u8 attempt;
    s16 playerX, playerY;

    GetPlayerAbsCoords(&playerX, &playerY);

    for (attempt = 0; attempt < OW_WILD_MAX_REROLLS; attempt++)
    {
        u8 index = RollToCellIndex(Random() % 1024);
        s8 dx, dy;
        s16 x, y;

        CellIndexToOffset(index, &dx, &dy);
        // User +y is up; map +y is down.
        x = playerX + dx;
        y = playerY - dy;
        if (IsOwWildTileValid(x, y, surfing, TRUE))
        {
            *outX = x;
            *outY = y;
            return TRUE;
        }
    }
    return FALSE;
}

static u8 CountActiveOwWildSlots(void)
{
    u8 i, n = 0;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_ACTIVE
         || sOwWildSlots[i].state == OW_WILD_STATE_STARTING_BATTLE)
            n++;
    }
    return n;
}

static u8 FindFreeOwWildSlot(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_NONE)
            return i;
    }
    return OW_WILD_SLOT_NONE;
}

static struct ObjectEvent *GetOwWildObject(u8 slot)
{
    u8 i;
    u8 localId;

    if (slot >= OW_WILD_MAX_SLOTS || sOwWildSlots[slot].state == OW_WILD_STATE_NONE)
        return NULL;

    localId = sOwWildLocalIds[slot];
    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].localId == localId)
            return &gObjectEvents[i];
    }
    return NULL;
}

static bool8 IsOutsideView(s16 x, s16 y)
{
    s16 left = gSaveBlock1Ptr->pos.x - 2;
    s16 right = gSaveBlock1Ptr->pos.x + 17;
    s16 top = gSaveBlock1Ptr->pos.y;
    s16 bottom = gSaveBlock1Ptr->pos.y + 16;

    return (x < left || x > right || y < top || y > bottom);
}

static bool8 IsAdjacentToPlayer(s16 x, s16 y)
{
    s16 playerX, playerY;
    s16 dx, dy;

    GetPlayerAbsCoords(&playerX, &playerY);
    dx = x - playerX;
    dy = y - playerY;
    if (dx < 0)
        dx = -dx;
    if (dy < 0)
        dy = -dy;
    return (dx <= 1 && dy <= 1);
}

static bool8 SpawnOwWildObjectAt(u8 slot, s16 x, s16 y, bool8 surfing, u8 movementType);

static void RemoveOwWildObject(u8 slot)
{
    struct ObjectEvent *objectEvent;

    if (slot >= OW_WILD_MAX_SLOTS)
        return;

    objectEvent = GetOwWildObject(slot);
    if (objectEvent != NULL)
        RemoveObjectEvent(objectEvent);
    sOwWildSlots[slot].objectId = 0;
}

static void ClearOwWildSlot(u8 slot)
{
    if (slot >= OW_WILD_MAX_SLOTS)
        return;

    RemoveOwWildObject(slot);
    memset(&sOwWildSlots[slot], 0, sizeof(sOwWildSlots[slot]));
    sOwWildSlots[slot].state = OW_WILD_STATE_NONE;
    if (sOwWildEngagedSlot == slot)
        sOwWildEngagedSlot = OW_WILD_SLOT_NONE;
    if (sOwWildQueuedSlot == slot)
        sOwWildQueuedSlot = OW_WILD_SLOT_NONE;
}

void OverworldWild_Clear(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
        ClearOwWildSlot(i);
    sOwWildPaused = FALSE;
    sOwWildEngagedSlot = OW_WILD_SLOT_NONE;
    sOwWildQueuedSlot = OW_WILD_SLOT_NONE;
}

static void RememberOwWildCoords(u8 slot, s16 x, s16 y)
{
    sOwWildSlots[slot].x = x;
    sOwWildSlots[slot].y = y;
}

static void SyncOwWildCoordsFromObject(u8 slot, struct ObjectEvent *objectEvent)
{
    if (objectEvent != NULL)
        RememberOwWildCoords(slot, objectEvent->currentCoords.x, objectEvent->currentCoords.y);
}

// Bag / Settings / Party leave the object-event slot but may drop the sprite.
static bool8 TryRestoreOwWildObject(u8 slot)
{
    struct OwWildSlot *s;

    if (slot >= OW_WILD_MAX_SLOTS)
        return FALSE;
    s = &sOwWildSlots[slot];
    if (s->state != OW_WILD_STATE_ACTIVE)
        return FALSE;
    if (GetOwWildObject(slot) != NULL)
        return TRUE;
    if (GetMonData(&s->pending, MON_DATA_SPECIES) == SPECIES_NONE)
        return FALSE;
    if (IsOutsideView(s->x, s->y))
        return FALSE;
    if (!SpawnOwWildObjectAt(slot, s->x, s->y, s->surfing, MOVEMENT_TYPE_FACE_DOWN))
        return FALSE;
    return TRUE;
}

void OverworldWild_OnReturnToField(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_ACTIVE)
        {
            if (!TryRestoreOwWildObject(i))
                ClearOwWildSlot(i);
        }
    }

    // Sequential path: after battling one of two adjacent OW wilds, start the other.
    if (sOwWildQueuedSlot < OW_WILD_MAX_SLOTS
     && sOwWildSlots[sOwWildQueuedSlot].state == OW_WILD_STATE_ACTIVE)
    {
        u8 slot = sOwWildQueuedSlot;
        sOwWildQueuedSlot = OW_WILD_SLOT_NONE;
        // Fall through into battle start below via helper.
        {
            struct OwWildSlot *s = &sOwWildSlots[slot];
            s->state = OW_WILD_STATE_STARTING_BATTLE;
            sOwWildEngagedSlot = slot;
            gParties[B_TRAINER_1][0] = s->pending;
            if (s->surfing)
                gIsSurfingEncounter = TRUE;
            s->wanderTimer = 0;
            sOwWildPaused = TRUE;
            BattleSetup_StartWildBattle();
        }
        return;
    }

    // Battle (or bag) pause freezes remaining OW wilds; resume their wander cycle.
    if (CountActiveOwWildSlots() != 0)
        sOwWildPaused = FALSE;
}

bool8 OverworldWild_IsEnabled(void)
{
    return gSaveBlock2Ptr->overworldWild == OPTIONS_OW_WILD_ON;
}

bool8 OverworldWild_IsActive(void)
{
    return CountActiveOwWildSlots() != 0;
}

bool8 OverworldWild_IsFull(void)
{
    return CountActiveOwWildSlots() >= OW_WILD_MAX_SLOTS;
}

void OverworldWild_Pause(void)
{
    sOwWildPaused = TRUE;
}

void OverworldWild_Unpause(void)
{
    sOwWildPaused = FALSE;
}

// Drop engaged field sprite(s) once the battle transition finishes.
void OverworldWild_OnBattleBegin(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_STARTING_BATTLE)
            ClearOwWildSlot(i);
    }
    sOwWildEngagedSlot = OW_WILD_SLOT_NONE;
}

static u8 MovementTypeFacingPlayer(u8 playerDir)
{
    switch (playerDir)
    {
    case DIR_NORTH: return MOVEMENT_TYPE_FACE_DOWN;
    case DIR_SOUTH: return MOVEMENT_TYPE_FACE_UP;
    case DIR_WEST:  return MOVEMENT_TYPE_FACE_RIGHT;
    case DIR_EAST:  return MOVEMENT_TYPE_FACE_LEFT;
    default:        return MOVEMENT_TYPE_FACE_DOWN;
    }
}

// Fishing / forced reveal: allow the water tile in front even if it has land collision.
static bool8 IsRevealTileOk(s16 x, s16 y, bool8 onWater)
{
    u8 behavior;

    if (TileOccupied(x, y))
        return FALSE;

    behavior = MapGridGetMetatileBehaviorAt(x, y);
    if (onWater)
    {
        return MetatileBehavior_IsSurfableWaterOrUnderwater(behavior)
            || MetatileBehavior_IsWaterWildEncounter(behavior);
    }

    if (MapGridGetCollisionAt(x, y))
        return FALSE;
    return TRUE;
}

static bool8 SpawnOwWildObjectAt(u8 slot, s16 x, s16 y, bool8 surfing, u8 movementType)
{
    u16 graphicsId;
    u8 objectId;
    struct ObjectEventTemplate template;
    struct OwWildSlot *s = &sOwWildSlots[slot];
    bool8 shinyWanted = IsMonShiny(&s->pending);

    if (!OwWildHasGraphics(&s->pending, FALSE))
        return FALSE;

    if (shinyWanted && OwWildHasGraphics(&s->pending, TRUE))
        graphicsId = GetOwWildGraphicsId(&s->pending, TRUE);
    else
        graphicsId = GetOwWildGraphicsId(&s->pending, FALSE);

    template.localId = sOwWildLocalIds[slot];
    template.graphicsId = graphicsId;
    template.kind = OBJ_KIND_NORMAL;
    template.x = x - MAP_OFFSET;
    template.y = y - MAP_OFFSET;
    template.elevation = gObjectEvents[gPlayerAvatar.objectEventId].currentElevation;
    template.movementType = movementType;
    template.movementRangeX = 0;
    template.movementRangeY = 0;
    template.trainerType = TRAINER_TYPE_NONE;
    template.trainerRange_berryTreeId = 0;
    template.flagId = 0;

    objectId = SpawnSpecialObjectEvent(&template);
    if (objectId >= OBJECT_EVENTS_COUNT)
        return FALSE;

    s->objectId = objectId;
    s->surfing = surfing;
    RememberOwWildCoords(slot, x, y);
    return TRUE;
}

static bool8 TryStartOwWildBattle(u8 slot, bool8 queueOtherIfAdjacent)
{
    struct OwWildSlot *s;
    struct OwWildSlot *otherSlot;
    u8 other;
    u8 partnerSlot = OW_WILD_SLOT_NONE;

    if (slot >= OW_WILD_MAX_SLOTS)
        return FALSE;
    // Already transitioning into a wild battle from another slot this frame.
    // (Engaged index alone is not enough — EWRAM zero-init looks like slot 0.)
    for (other = 0; other < OW_WILD_MAX_SLOTS; other++)
    {
        if (sOwWildSlots[other].state == OW_WILD_STATE_STARTING_BATTLE)
            return FALSE;
    }
    s = &sOwWildSlots[slot];
    if (s->state != OW_WILD_STATE_ACTIVE)
        return FALSE;

    // If both are adjacent, start a true wild double (catch can target one).
    if (queueOtherIfAdjacent)
    {
        for (other = 0; other < OW_WILD_MAX_SLOTS; other++)
        {
            if (other == slot)
                continue;
            if (sOwWildSlots[other].state == OW_WILD_STATE_ACTIVE
             && IsAdjacentToPlayer(sOwWildSlots[other].x, sOwWildSlots[other].y))
            {
                partnerSlot = other;
                break;
            }
        }
    }

    sOwWildQueuedSlot = OW_WILD_SLOT_NONE;
    s->wanderTimer = 0;
    sOwWildPaused = TRUE;
    s->state = OW_WILD_STATE_STARTING_BATTLE;
    sOwWildEngagedSlot = slot;
    if (s->surfing)
        gIsSurfingEncounter = TRUE;

    if (partnerSlot < OW_WILD_MAX_SLOTS)
    {
        otherSlot = &sOwWildSlots[partnerSlot];
        otherSlot->state = OW_WILD_STATE_STARTING_BATTLE;
        otherSlot->wanderTimer = 0;
        ZeroEnemyPartyMons();
        gParties[B_TRAINER_1][0] = s->pending;
        gParties[B_TRAINER_1][1] = otherSlot->pending;
        BattleSetup_StartDoubleWildBattle();
        return TRUE;
    }

    // Single: keep the OW sprite frozen on-field through the wipe transition.
    gParties[B_TRAINER_1][0] = s->pending;
    BattleSetup_StartWildBattle();
    return TRUE;
}

bool8 OverworldWild_TrySpawnFromPending(bool8 surfing)
{
    s16 x, y;
    u8 slot;

    if (!OverworldWild_IsEnabled())
        return FALSE;
    if (OverworldWild_IsFull())
        return FALSE;

    slot = FindFreeOwWildSlot();
    if (slot == OW_WILD_SLOT_NONE)
        return FALSE;

    sOwWildSlots[slot].pending = gParties[B_TRAINER_1][0];

    if (!PickSpawnTile(&x, &y, surfing)
     || !SpawnOwWildObjectAt(slot, x, y, surfing, MOVEMENT_TYPE_FACE_DOWN))
    {
        ClearOwWildSlot(slot);
        return FALSE;
    }

    sOwWildSlots[slot].wanderTimer = OW_WILD_SPAWN_DELAY;
    sOwWildSlots[slot].state = OW_WILD_STATE_ACTIVE;
    sOwWildPaused = FALSE;
    return TRUE;
}

// Spawn the pending wild mon on the tile in front of the player (no battle yet).
// Fishing reveal replaces any existing OW wilds so the hook mon is alone.
bool8 OverworldWild_TryRevealInFront(bool8 onWater)
{
    s16 playerX, playerY, x, y;
    u8 dir;
    u8 slot;

    if (!OverworldWild_IsEnabled())
        return FALSE;

    OverworldWild_Clear();

    slot = 0;
    sOwWildSlots[slot].pending = gParties[B_TRAINER_1][0];
    if (GetMonData(&sOwWildSlots[slot].pending, MON_DATA_SPECIES) == SPECIES_NONE)
        return FALSE;

    dir = GetPlayerFacingDirection();
    GetPlayerAbsCoords(&playerX, &playerY);
    x = playerX + gDirectionToVectors[dir].x;
    y = playerY + gDirectionToVectors[dir].y;

    if (!IsRevealTileOk(x, y, onWater)
     || !SpawnOwWildObjectAt(slot, x, y, onWater, MovementTypeFacingPlayer(dir)))
    {
        ClearOwWildSlot(slot);
        return FALSE;
    }

    sOwWildSlots[slot].wanderTimer = 0;
    sOwWildPaused = TRUE; // hold still through the hook message
    sOwWildSlots[slot].state = OW_WILD_STATE_ACTIVE;
    return TRUE;
}

bool8 OverworldWild_StartRevealedBattle(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        if (sOwWildSlots[i].state == OW_WILD_STATE_ACTIVE)
            return TryStartOwWildBattle(i, FALSE);
    }
    return FALSE;
}

// Roll 0-1023 for the wait before the next wander step.
static u8 RollWanderDelay(void)
{
    u16 roll = Random() % 1024;

    if (roll < 256)
        return 16;
    if (roll < 512)
        return 32;
    if (roll < 768)
        return 64;
    return 96;
}

static bool8 TryWanderOneStep(u8 slot, struct ObjectEvent *objectEvent)
{
    u8 dirs[4] = { DIR_SOUTH, DIR_NORTH, DIR_WEST, DIR_EAST };
    u8 i;
    u8 start = Random() % 4;

    for (i = 0; i < 4; i++)
    {
        u8 dir = dirs[(start + i) % 4];
        s16 x = objectEvent->currentCoords.x + gDirectionToVectors[dir].x;
        s16 y = objectEvent->currentCoords.y + gDirectionToVectors[dir].y;
        u8 action;

        if (!IsOwWildTileValid(x, y, sOwWildSlots[slot].surfing, FALSE))
            continue;

        switch (dir)
        {
        default:
        case DIR_SOUTH: action = MOVEMENT_ACTION_WALK_NORMAL_DOWN; break;
        case DIR_NORTH: action = MOVEMENT_ACTION_WALK_NORMAL_UP; break;
        case DIR_WEST:  action = MOVEMENT_ACTION_WALK_NORMAL_LEFT; break;
        case DIR_EAST:  action = MOVEMENT_ACTION_WALK_NORMAL_RIGHT; break;
        }

        // ObjectEventSetHeldMovement returns TRUE if movement was already overridden.
        if (!ObjectEventSetHeldMovement(objectEvent, action))
            return TRUE;
    }
    return FALSE;
}

bool8 OverworldWild_OnPlayerStep(void)
{
    u8 i;
    u8 adjacent[OW_WILD_MAX_SLOTS];
    u8 adjCount = 0;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
    {
        struct ObjectEvent *objectEvent;

        if (sOwWildSlots[i].state != OW_WILD_STATE_ACTIVE)
            continue;

        objectEvent = GetOwWildObject(i);
        if (objectEvent == NULL)
        {
            if (!TryRestoreOwWildObject(i))
                ClearOwWildSlot(i);
            continue;
        }

        SyncOwWildCoordsFromObject(i, objectEvent);

        if (IsOutsideView(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
        {
            ClearOwWildSlot(i);
            continue;
        }

        if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
            adjacent[adjCount++] = i;
    }

    if (adjCount == 0)
        return FALSE;

    // Lowest index first; if both adjacent, queue the other for after this battle.
    return TryStartOwWildBattle(adjacent[0], adjCount > 1);
}

static void UpdateOwWildSlot(u8 slot)
{
    struct OwWildSlot *s = &sOwWildSlots[slot];
    struct ObjectEvent *objectEvent;

    if (s->state != OW_WILD_STATE_ACTIVE)
        return;

    objectEvent = GetOwWildObject(slot);
    if (objectEvent == NULL)
    {
        if (sOwWildPaused)
            return;
        if (!TryRestoreOwWildObject(slot))
            ClearOwWildSlot(slot);
        return;
    }

    SyncOwWildCoordsFromObject(slot, objectEvent);

    if (IsOutsideView(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
    {
        ClearOwWildSlot(slot);
        return;
    }

    ObjectEventClearHeldMovementIfFinished(objectEvent);

    if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
    {
        // Collect both in OnPlayerStep; Update only starts if exactly one is adjacent
        // to avoid racing a second start. Prefer OnPlayerStep for engage.
        u8 other;
        bool8 otherAdj = FALSE;

        for (other = 0; other < OW_WILD_MAX_SLOTS; other++)
        {
            if (other != slot
             && sOwWildSlots[other].state == OW_WILD_STATE_ACTIVE
             && IsAdjacentToPlayer(sOwWildSlots[other].x, sOwWildSlots[other].y))
                otherAdj = TRUE;
        }
        TryStartOwWildBattle(slot, otherAdj);
        return;
    }

    if (ArePlayerFieldControlsLocked() || sOwWildPaused)
        return;

    if (s->wanderTimer > 0)
    {
        s->wanderTimer--;
        return;
    }

    if (ObjectEventIsMovementOverridden(objectEvent))
        return;

    TryWanderOneStep(slot, objectEvent);
    SyncOwWildCoordsFromObject(slot, objectEvent);
    s->wanderTimer = RollWanderDelay();

    if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
    {
        u8 other;
        bool8 otherAdj = FALSE;

        for (other = 0; other < OW_WILD_MAX_SLOTS; other++)
        {
            if (other != slot
             && sOwWildSlots[other].state == OW_WILD_STATE_ACTIVE
             && IsAdjacentToPlayer(sOwWildSlots[other].x, sOwWildSlots[other].y))
                otherAdj = TRUE;
        }
        TryStartOwWildBattle(slot, otherAdj);
    }
}

void OverworldWild_Update(void)
{
    u8 i;

    for (i = 0; i < OW_WILD_MAX_SLOTS; i++)
        UpdateOwWildSlot(i);
}
