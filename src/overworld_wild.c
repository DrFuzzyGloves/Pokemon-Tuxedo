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

enum
{
    OW_WILD_STATE_NONE,
    OW_WILD_STATE_ACTIVE,
    OW_WILD_STATE_STARTING_BATTLE,
};

static EWRAM_DATA u8 sOwWildState = OW_WILD_STATE_NONE;
static EWRAM_DATA u8 sOwWildObjectId = 0;
static EWRAM_DATA u8 sOwWildWanderTimer = 0;
static EWRAM_DATA bool8 sOwWildSurfing = FALSE;
static EWRAM_DATA bool8 sOwWildPaused = FALSE;
static EWRAM_DATA s16 sOwWildX = 0;
static EWRAM_DATA s16 sOwWildY = 0;
static EWRAM_DATA struct Pokemon sOwWildPending;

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

static struct ObjectEvent *GetOwWildObject(void)
{
    u8 i;

    if (sOwWildState == OW_WILD_STATE_NONE)
        return NULL;

    for (i = 0; i < OBJECT_EVENTS_COUNT; i++)
    {
        if (gObjectEvents[i].active && gObjectEvents[i].localId == OBJ_EVENT_ID_OW_WILD)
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

static bool8 SpawnOwWildObjectAt(s16 x, s16 y, bool8 surfing, u8 movementType);

static void RemoveOwWildObject(void)
{
    struct ObjectEvent *objectEvent = GetOwWildObject();

    if (objectEvent != NULL)
        RemoveObjectEvent(objectEvent);
    sOwWildObjectId = 0;
}

void OverworldWild_Clear(void)
{
    if (sOwWildState == OW_WILD_STATE_NONE)
        return;

    RemoveOwWildObject();
    memset(&sOwWildPending, 0, sizeof(sOwWildPending));
    sOwWildState = OW_WILD_STATE_NONE;
    sOwWildWanderTimer = 0;
    sOwWildSurfing = FALSE;
    sOwWildPaused = FALSE;
    sOwWildX = 0;
    sOwWildY = 0;
}

static void RememberOwWildCoords(s16 x, s16 y)
{
    sOwWildX = x;
    sOwWildY = y;
}

static void SyncOwWildCoordsFromObject(struct ObjectEvent *objectEvent)
{
    if (objectEvent != NULL)
        RememberOwWildCoords(objectEvent->currentCoords.x, objectEvent->currentCoords.y);
}

// Bag / Settings / Party leave the object-event slot but may drop the sprite.
// Re-create the field sprite at the last known tile when coming back.
static bool8 TryRestoreOwWildObject(void)
{
    if (sOwWildState != OW_WILD_STATE_ACTIVE)
        return FALSE;
    if (GetOwWildObject() != NULL)
        return TRUE;
    if (GetMonData(&sOwWildPending, MON_DATA_SPECIES) == SPECIES_NONE)
        return FALSE;
    if (IsOutsideView(sOwWildX, sOwWildY))
        return FALSE;
    if (!SpawnOwWildObjectAt(sOwWildX, sOwWildY, sOwWildSurfing, MOVEMENT_TYPE_FACE_DOWN))
        return FALSE;
    return TRUE;
}

void OverworldWild_OnReturnToField(void)
{
    if (sOwWildState != OW_WILD_STATE_ACTIVE)
        return;
    if (!TryRestoreOwWildObject())
        OverworldWild_Clear();
}

bool8 OverworldWild_IsEnabled(void)
{
    return gSaveBlock2Ptr->overworldWild == OPTIONS_OW_WILD_ON;
}

bool8 OverworldWild_IsActive(void)
{
    return sOwWildState == OW_WILD_STATE_ACTIVE
        || sOwWildState == OW_WILD_STATE_STARTING_BATTLE;
}

void OverworldWild_Pause(void)
{
    sOwWildPaused = TRUE;
}

void OverworldWild_Unpause(void)
{
    sOwWildPaused = FALSE;
}

// Drop the field sprite once the battle transition finishes and CB2_InitBattle is about to run.
void OverworldWild_OnBattleBegin(void)
{
    if (sOwWildState == OW_WILD_STATE_STARTING_BATTLE)
        OverworldWild_Clear();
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

static bool8 SpawnOwWildObjectAt(s16 x, s16 y, bool8 surfing, u8 movementType)
{
    u16 graphicsId;
    u8 objectId;
    struct ObjectEventTemplate template;
    bool8 shinyWanted = IsMonShiny(&sOwWildPending);

    if (!OwWildHasGraphics(&sOwWildPending, FALSE))
        return FALSE;

    if (shinyWanted && OwWildHasGraphics(&sOwWildPending, TRUE))
        graphicsId = GetOwWildGraphicsId(&sOwWildPending, TRUE);
    else
        graphicsId = GetOwWildGraphicsId(&sOwWildPending, FALSE);

    template.localId = OBJ_EVENT_ID_OW_WILD;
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

    sOwWildObjectId = objectId;
    sOwWildSurfing = surfing;
    RememberOwWildCoords(x, y);
    return TRUE;
}

static bool8 TryStartOwWildBattle(void)
{
    if (sOwWildState != OW_WILD_STATE_ACTIVE)
        return FALSE;

    // Keep the OW sprite frozen on-field through the wipe transition.
    // OverworldWild_OnBattleBegin removes it when the battle actually starts.
    sOwWildState = OW_WILD_STATE_STARTING_BATTLE;
    gParties[B_TRAINER_1][0] = sOwWildPending;
    if (sOwWildSurfing)
        gIsSurfingEncounter = TRUE;

    sOwWildWanderTimer = 0;
    sOwWildPaused = TRUE;

    BattleSetup_StartWildBattle();
    return TRUE;
}

bool8 OverworldWild_TrySpawnFromPending(bool8 surfing)
{
    s16 x, y;

    if (!OverworldWild_IsEnabled())
        return FALSE;
    if (OverworldWild_IsActive())
        return FALSE;

    sOwWildPending = gParties[B_TRAINER_1][0];

    if (!PickSpawnTile(&x, &y, surfing)
     || !SpawnOwWildObjectAt(x, y, surfing, MOVEMENT_TYPE_FACE_DOWN))
    {
        memset(&sOwWildPending, 0, sizeof(sOwWildPending));
        return FALSE;
    }

    sOwWildWanderTimer = OW_WILD_SPAWN_DELAY; // sit 30 frames, then begin wander loop
    sOwWildPaused = FALSE;
    sOwWildState = OW_WILD_STATE_ACTIVE;
    return TRUE;
}

// Spawn the pending wild mon on the tile in front of the player (no battle yet).
// Used when fishing shows "on the hook" so the sprite is visible during that message.
bool8 OverworldWild_TryRevealInFront(bool8 onWater)
{
    s16 playerX, playerY, x, y;
    u8 dir;

    if (!OverworldWild_IsEnabled())
        return FALSE;

    if (OverworldWild_IsActive())
        OverworldWild_Clear();

    sOwWildPending = gParties[B_TRAINER_1][0];
    if (GetMonData(&sOwWildPending, MON_DATA_SPECIES) == SPECIES_NONE)
        return FALSE;

    dir = GetPlayerFacingDirection();
    GetPlayerAbsCoords(&playerX, &playerY);
    x = playerX + gDirectionToVectors[dir].x;
    y = playerY + gDirectionToVectors[dir].y;

    if (!IsRevealTileOk(x, y, onWater)
     || !SpawnOwWildObjectAt(x, y, onWater, MovementTypeFacingPlayer(dir)))
    {
        memset(&sOwWildPending, 0, sizeof(sOwWildPending));
        return FALSE;
    }

    sOwWildWanderTimer = 0;
    sOwWildPaused = TRUE; // hold still through the hook message
    sOwWildState = OW_WILD_STATE_ACTIVE;
    return TRUE;
}

bool8 OverworldWild_StartRevealedBattle(void)
{
    if (sOwWildState != OW_WILD_STATE_ACTIVE)
        return FALSE;

    sOwWildState = OW_WILD_STATE_STARTING_BATTLE;
    gParties[B_TRAINER_1][0] = sOwWildPending;
    sOwWildWanderTimer = 0;
    sOwWildPaused = TRUE;
    BattleSetup_StartWildBattle();
    return TRUE;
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

static bool8 TryWanderOneStep(struct ObjectEvent *objectEvent)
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

        if (!IsOwWildTileValid(x, y, sOwWildSurfing, FALSE))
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
    struct ObjectEvent *objectEvent;

    if (sOwWildState != OW_WILD_STATE_ACTIVE)
        return FALSE;

    objectEvent = GetOwWildObject();
    if (objectEvent == NULL)
    {
        if (!TryRestoreOwWildObject())
            OverworldWild_Clear();
        return FALSE;
    }

    SyncOwWildCoordsFromObject(objectEvent);

    if (IsOutsideView(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
    {
        OverworldWild_Clear();
        return FALSE;
    }

    if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
        return TryStartOwWildBattle();

    return FALSE;
}

void OverworldWild_Update(void)
{
    struct ObjectEvent *objectEvent;

    if (sOwWildState != OW_WILD_STATE_ACTIVE)
        return;

    objectEvent = GetOwWildObject();
    if (objectEvent == NULL)
    {
        // Paused in bag/settings: wait for OnReturnToField restore.
        // Otherwise try once, then give up.
        if (sOwWildPaused)
            return;
        if (!TryRestoreOwWildObject())
            OverworldWild_Clear();
        return;
    }

    SyncOwWildCoordsFromObject(objectEvent);

    if (IsOutsideView(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
    {
        OverworldWild_Clear();
        return;
    }

    // Held walks finish with heldMovementFinished but stay "overridden" until cleared.
    // Without this, the sprite moves once and never accepts another step.
    ObjectEventClearHeldMovementIfFinished(objectEvent);

    if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
    {
        TryStartOwWildBattle();
        return;
    }

    if (ArePlayerFieldControlsLocked() || sOwWildPaused)
        return;

    if (sOwWildWanderTimer > 0)
    {
        sOwWildWanderTimer--;
        return;
    }

    // Still mid-step — wait until ClearHeldMovementIfFinished frees it.
    if (ObjectEventIsMovementOverridden(objectEvent))
        return;

    TryWanderOneStep(objectEvent);
    SyncOwWildCoordsFromObject(objectEvent);
    sOwWildWanderTimer = RollWanderDelay();

    if (IsAdjacentToPlayer(objectEvent->currentCoords.x, objectEvent->currentCoords.y))
        TryStartOwWildBattle();
}
