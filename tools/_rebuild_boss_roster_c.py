#!/usr/bin/env python3
"""Rebuild src/boss_roster.c engine for slim ace pools; drop old 16-slot tables."""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "src/boss_roster.c"
text = SRC.read_text(encoding="utf-8", errors="replace")
lines = text.splitlines(keepends=True)

def slice_inclusive(start_pat, end_pat_exclusive=None):
    start = None
    end = len(lines)
    for i, ln in enumerate(lines):
        if start is None and start_pat in ln:
            start = i
        elif start is not None and end_pat_exclusive and end_pat_exclusive in ln:
            end = i
            break
    if start is None:
        raise SystemExit(f"missing start {start_pat!r}")
    return "".join(lines[start:end])

# Keep blocks
scaling = slice_inclusive("void ApplyDynamicBossScaling", "u8 GetBestBossMoveIndex")
# GetBestBossMoveIndex through GetLeaderId end is awkward; take evolution helpers + ApplyDynamicEvolution
evo_helpers = slice_inclusive("// - HHHH - Helpers for (D)Evolution", "// - KKKK7 - EV allocation")
leader_map = slice_inclusive("u8 GetLeaderIdFromTrainerId", "// - HHHH - Helpers for (D)Evolution")
counter = slice_inclusive("static inline u8 GetRandomAvailableMon", "// First rival on Route 103")
route103 = slice_inclusive("static bool8 IsRoute103Rival", "// - KKKK15 - Party builder")
# Party trim from Special_Arm through RestoreParty
# Reference table banner is a single-line match (multiline end pats never match).
trim = slice_inclusive("void Special_ArmBossRosterBattle", "//=====================//")

NEW_ENGINE = r'''
#include "global.h"
#include "pokemon.h"
#include "random.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/abilities.h"
#include "constants/wild_families.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle.h"
#include "constants/battle.h"
#include "data.h"
#include "boss_roster.h"
#include "event_data.h"
#include "gameplay_data.h"
#include "wild_families.h"
#include "string_util.h"

extern u8 GetPlayerEffectiveAverage(void);

struct BossRosterInfo {
    const struct BossRosterPool *pool;
    u8 category;
    bool8 lockStarterAce;
};

#define BOSS_FILLER_POOL_MAX 96
#define BOSS_WORKING_SIZE 6
#define BOSS_ACE_SLOT 5

static u32 sBossSeed;
static const struct BossAceEntry *sWorkingAces[BOSS_WORKING_SIZE];
static bool8 sWorkingIsAce[BOSS_WORKING_SIZE];

static bool8 GetBossRosterInfo(u8 leaderId, struct BossRosterInfo *info);
static inline u8 GetBestBossMonCounter(struct Pokemon *playerMon, struct Pokemon *tempBossPool, u8 availableMask, u8 mode);

'''

SEED_AND_HELPERS = r'''
static inline void InitBossSeed(u32 trainerId, u8 leaderId, u8 resetCount)
{
    sBossSeed = trainerId ^ (leaderId * 0x1A2B3C) ^ ((u32)resetCount * 0x01010101u);
}

static inline u16 GetBossRoll(u8 mode, u16 max)
{
    if (max == 0)
        return 0;
    if (mode == 1)
    {
        sBossSeed = (sBossSeed * 1103515245u) + 12345u;
        return ((sBossSeed >> 16) & 0xFFFF) % max;
    }
    return Random() % max;
}

static void ShuffleIndices(u8 *indices, u8 count, u8 mode)
{
    u8 i;
    for (i = count; i > 1; i--)
    {
        u16 roll = GetBossRoll(mode, i);
        u8 temp = indices[i - 1];
        indices[i - 1] = indices[roll];
        indices[roll] = temp;
    }
}

static void BumpBossResetCount(void)
{
    u8 n = gSaveBlock3Ptr->bossResetCount;
    n = (n + 1) & 0xF;
    gSaveBlock3Ptr->bossResetCount = n;
}

// Exported for reset_system.c
void BossRoster_OnReset(void)
{
    BumpBossResetCount();
}

static u8 RivalStarterAceSlot(u16 trainerId)
{
    switch (trainerId)
    {
    case TRAINER_BRENDAN_ROUTE_103_TREECKO:
    case TRAINER_BRENDAN_ROUTE_110_TREECKO:
    case TRAINER_BRENDAN_ROUTE_119_TREECKO:
    case TRAINER_BRENDAN_RUSTBORO_TREECKO:
    case TRAINER_BRENDAN_LILYCOVE_TREECKO:
    case TRAINER_MAY_ROUTE_103_TREECKO:
    case TRAINER_MAY_ROUTE_110_TREECKO:
    case TRAINER_MAY_ROUTE_119_TREECKO:
    case TRAINER_MAY_RUSTBORO_TREECKO:
    case TRAINER_MAY_LILYCOVE_TREECKO:
        return 1;
    case TRAINER_BRENDAN_ROUTE_103_TORCHIC:
    case TRAINER_BRENDAN_ROUTE_110_TORCHIC:
    case TRAINER_BRENDAN_ROUTE_119_TORCHIC:
    case TRAINER_BRENDAN_RUSTBORO_TORCHIC:
    case TRAINER_BRENDAN_LILYCOVE_TORCHIC:
    case TRAINER_MAY_ROUTE_103_TORCHIC:
    case TRAINER_MAY_ROUTE_110_TORCHIC:
    case TRAINER_MAY_ROUTE_119_TORCHIC:
    case TRAINER_MAY_RUSTBORO_TORCHIC:
    case TRAINER_MAY_LILYCOVE_TORCHIC:
        return 2;
    case TRAINER_BRENDAN_ROUTE_103_MUDKIP:
    case TRAINER_BRENDAN_ROUTE_110_MUDKIP:
    case TRAINER_BRENDAN_ROUTE_119_MUDKIP:
    case TRAINER_BRENDAN_RUSTBORO_MUDKIP:
    case TRAINER_BRENDAN_LILYCOVE_MUDKIP:
    case TRAINER_MAY_ROUTE_103_MUDKIP:
    case TRAINER_MAY_ROUTE_110_MUDKIP:
    case TRAINER_MAY_ROUTE_119_MUDKIP:
    case TRAINER_MAY_RUSTBORO_MUDKIP:
    case TRAINER_MAY_LILYCOVE_MUDKIP:
        return 0;
    case TRAINER_RIVAL_OAKS_LAB_BULBASAUR:
    case TRAINER_RIVAL_ROUTE22_EARLY_BULBASAUR:
    case TRAINER_RIVAL_CERULEAN_BULBASAUR:
    case TRAINER_RIVAL_SS_ANNE_BULBASAUR:
    case TRAINER_RIVAL_POKEMON_TOWER_BULBASAUR:
    case TRAINER_RIVAL_SILPH_BULBASAUR:
    case TRAINER_RIVAL_ROUTE22_LATE_BULBASAUR:
    case TRAINER_CHAMPION_FIRST_BULBASAUR:
    case TRAINER_CHAMPION_REMATCH_BULBASAUR:
        return 0;
    case TRAINER_RIVAL_OAKS_LAB_CHARMANDER:
    case TRAINER_RIVAL_ROUTE22_EARLY_CHARMANDER:
    case TRAINER_RIVAL_CERULEAN_CHARMANDER:
    case TRAINER_RIVAL_SS_ANNE_CHARMANDER:
    case TRAINER_RIVAL_POKEMON_TOWER_CHARMANDER:
    case TRAINER_RIVAL_SILPH_CHARMANDER:
    case TRAINER_RIVAL_ROUTE22_LATE_CHARMANDER:
    case TRAINER_CHAMPION_FIRST_CHARMANDER:
    case TRAINER_CHAMPION_REMATCH_CHARMANDER:
        return 1;
    case TRAINER_RIVAL_OAKS_LAB_SQUIRTLE:
    case TRAINER_RIVAL_ROUTE22_EARLY_SQUIRTLE:
    case TRAINER_RIVAL_CERULEAN_SQUIRTLE:
    case TRAINER_RIVAL_SS_ANNE_SQUIRTLE:
    case TRAINER_RIVAL_POKEMON_TOWER_SQUIRTLE:
    case TRAINER_RIVAL_SILPH_SQUIRTLE:
    case TRAINER_RIVAL_ROUTE22_LATE_SQUIRTLE:
    case TRAINER_CHAMPION_FIRST_SQUIRTLE:
    case TRAINER_CHAMPION_REMATCH_SQUIRTLE:
        return 2;
    default:
        return 0;
    }
}

static inline void ApplyBossIVs(struct Pokemon *mon)
{
    u8 diffLevel = gSaveBlock2Ptr->diffLevel;
    u8 ivVal;

    if (diffLevel > 6)
        diffLevel = 6;
    ivVal = 1 + (5 * diffLevel);
    SetMonData(mon, MON_DATA_HP_IV, &ivVal);
    SetMonData(mon, MON_DATA_ATK_IV, &ivVal);
    SetMonData(mon, MON_DATA_DEF_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPATK_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPDEF_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPEED_IV, &ivVal);
}

// 52 + 2*level to top 2 non-HP base stats; 6 to 3rd. Ties: Atk, Def, SpA, SpD, Spe.
static void ApplyBossAutoEVs(struct Pokemon *mon)
{
    enum Species species = GetMonData(mon, MON_DATA_SPECIES);
    u8 level = GetMonData(mon, MON_DATA_LEVEL);
    u16 bases[5];
    u8 order[5] = {0, 1, 2, 3, 4}; // Atk Def SpA SpD Spe
    u16 evs[6] = {0};
    u16 per;
    u8 i, j;
    u8 tmp;

    bases[0] = gSpeciesInfo[species].baseAttack;
    bases[1] = gSpeciesInfo[species].baseDefense;
    bases[2] = gSpeciesInfo[species].baseSpAttack;
    bases[3] = gSpeciesInfo[species].baseSpDefense;
    bases[4] = gSpeciesInfo[species].baseSpeed;

    for (i = 0; i < 4; i++)
    {
        for (j = i + 1; j < 5; j++)
        {
            if (bases[order[j]] > bases[order[i]]
             || (bases[order[j]] == bases[order[i]] && order[j] < order[i]))
            {
                tmp = order[i];
                order[i] = order[j];
                order[j] = tmp;
            }
        }
    }

    per = 52 + (2 * level);
    if (per > 252)
        per = 252;
    evs[order[0] + 1] = per;
    evs[order[1] + 1] = per;
    evs[order[2] + 1] = 6;

    SetMonData(mon, MON_DATA_HP_EV, &evs[0]);
    SetMonData(mon, MON_DATA_ATK_EV, &evs[1]);
    SetMonData(mon, MON_DATA_DEF_EV, &evs[2]);
    SetMonData(mon, MON_DATA_SPATK_EV, &evs[3]);
    SetMonData(mon, MON_DATA_SPDEF_EV, &evs[4]);
    SetMonData(mon, MON_DATA_SPEED_EV, &evs[5]);
}

static u8 NatureBoostingHighestLoweringLowest(enum Species species)
{
    u16 bases[5];
    u8 high = 0;
    u8 low = 0;
    u8 i;
    u8 nature;

    // Map: 0 Atk 1 Def 2 SpA 3 SpD 4 Spe -> STAT_ATK..STAT_SPEED
    bases[0] = gSpeciesInfo[species].baseAttack;
    bases[1] = gSpeciesInfo[species].baseDefense;
    bases[2] = gSpeciesInfo[species].baseSpAttack;
    bases[3] = gSpeciesInfo[species].baseSpDefense;
    bases[4] = gSpeciesInfo[species].baseSpeed;

    for (i = 1; i < 5; i++)
    {
        if (bases[i] > bases[high] || (bases[i] == bases[high] && i < high))
            high = i;
        if (bases[i] < bases[low] || (bases[i] == bases[low] && i < low))
            low = i;
    }

    if (high == low)
        return NATURE_HARDY;

    // STAT_ATK=1 .. STAT_SPEED=5
    for (nature = 0; nature < NUM_NATURES; nature++)
    {
        if (gNaturesInfo[nature].statUp == (enum Stat)(high + 1)
         && gNaturesInfo[nature].statDown == (enum Stat)(low + 1))
            return nature;
    }
    return NATURE_HARDY;
}

static u32 RollBossPersonalityForNature(u8 nature)
{
    u32 personality;
    do {
        personality = (Random() << 16) | Random();
    } while ((personality % NUM_NATURES) != nature);
    return personality;
}

static u8 AceBandForLevel(u8 level)
{
    if (level <= 15)
        return 0;
    if (level <= 27)
        return 1;
    if (level <= 40)
        return 2;
    return 3;
}

static void ApplyAceBandMovesAndItem(struct Pokemon *mon, const struct BossAceEntry *ace, u8 level)
{
    u8 band = AceBandForLevel(level);
    u8 i;
    u16 item;

    for (i = 0; i < 4; i++)
        SetMonMoveSlot(mon, ace->bands[band].moves[i], i);

    item = ace->bands[band].heldItem;
    if (item != ITEM_NONE)
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
}

static enum Species SpeciesAtForcedStage(enum Species family, u8 forcedStage)
{
    enum Species cur = family;
    u8 steps;
    u8 i;

    if (forcedStage <= 1 || family == SPECIES_NONE)
        return family;

    steps = forcedStage - 1;
    for (i = 0; i < steps; i++)
    {
        const struct Evolution *evos = GetSpeciesEvolutions(cur);
        enum Species next = SPECIES_NONE;
        int e;

        if (evos == NULL)
            break;
        for (e = 0; evos[e].method != EVOLUTIONS_END; e++)
        {
            if (evos[e].targetSpecies != SPECIES_NONE)
            {
                next = evos[e].targetSpecies;
                break;
            }
        }
        if (next == SPECIES_NONE || next == cur)
            break;
        cur = next;
    }
    return cur;
}

static void ApplyBossStageOrEvolution(struct Pokemon *mon, const struct BossAceEntry *ace, bool8 isAce)
{
    if (isAce && ace != NULL && ace->forcedStage > 0)
    {
        enum Species target = SpeciesAtForcedStage(ace->family, ace->forcedStage);
        u16 maxHP;

        if (target != SPECIES_NONE && target != GetMonData(mon, MON_DATA_SPECIES))
        {
            SetMonData(mon, MON_DATA_SPECIES, &target);
            SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[target].speciesName);
            CalculateMonStats(mon);
            maxHP = GetMonData(mon, MON_DATA_MAX_HP);
            SetMonData(mon, MON_DATA_HP, &maxHP);
        }
        return;
    }
    ApplyDynamicEvolution(mon, EVO_ZERO_LEVEL_BOSS);
}

static u8 CollectFillerFamilyIndices(u32 viableTypes, u16 *outIndices)
{
    u8 count = 0;
    u8 t3Count = 0;
    u32 i;

    for (i = 0; i < gWildFamilyCount && t3Count < BOSS_FILLER_POOL_MAX; i++)
    {
        const struct WildFamilyInfo *family = &gWildFamilies[i];
        if (family->spawn == SPECIES_NONE || family->tier != T_3)
            continue;
        if ((family->types & viableTypes) == 0)
            continue;
        if (!IsSpeciesAllowedByGenCap(family->spawn))
            continue;
        outIndices[t3Count++] = i;
    }
    count = t3Count;

    if (count < 8)
    {
        for (i = 0; i < gWildFamilyCount && count < BOSS_FILLER_POOL_MAX; i++)
        {
            const struct WildFamilyInfo *family = &gWildFamilies[i];
            u8 j;
            bool8 dup = FALSE;

            if (family->spawn == SPECIES_NONE || family->tier != T_2)
                continue;
            if ((family->types & viableTypes) == 0)
                continue;
            if (!IsSpeciesAllowedByGenCap(family->spawn))
                continue;
            for (j = 0; j < t3Count; j++)
            {
                if (outIndices[j] == i)
                {
                    dup = TRUE;
                    break;
                }
            }
            if (dup)
                continue;
            outIndices[count++] = i;
        }
    }
    return count;
}

static enum Species PickWeightedFamilySpawn(const u16 *indices, u8 count, u8 mode,
                                           const enum Species *used, u8 usedCount)
{
    u16 weights[BOSS_FILLER_POOL_MAX];
    u16 total = 0;
    u16 roll, cursor = 0;
    u8 i, j;

    if (count == 0)
        return SPECIES_NONE;

    for (i = 0; i < count; i++)
    {
        enum Species pick = gWildFamilies[indices[i]].spawn;
        bool8 taken = FALSE;
        u8 weight = GetRegionHomeTicketMult(pick);

        for (j = 0; j < usedCount; j++)
        {
            if (used[j] == pick)
            {
                taken = TRUE;
                break;
            }
        }
        if (taken || pick == SPECIES_NONE)
        {
            weights[i] = 0;
            continue;
        }
        weights[i] = weight;
        total += weight;
    }

    if (total == 0)
        return gWildFamilies[indices[0]].spawn;

    roll = GetBossRoll(mode, total);
    for (i = 0; i < count; i++)
    {
        if (weights[i] == 0)
            continue;
        cursor += weights[i];
        if (roll < cursor)
            return gWildFamilies[indices[i]].spawn;
    }
    return gWildFamilies[indices[count - 1]].spawn;
}

static u8 CollectLegalAceIndices(const struct BossRosterPool *pool, u8 *out)
{
    u8 count = 0;
    u8 i;

    for (i = 0; i < BOSS_ACE_COUNT; i++)
    {
        if (pool->aces[i].family == SPECIES_NONE)
            continue;
        if (!IsSpeciesAllowedByGenCap(pool->aces[i].family))
            continue;
        out[count++] = i;
    }
    return count;
}

static bool8 DraftBossWorkingPool(u8 leaderId, u16 trainerId,
                                  enum Species *outSpecies, u8 *outLevels,
                                  const struct BossAceEntry **outAceRefs, bool8 *outIsAce)
{
    struct BossRosterInfo info;
    const struct BossRosterPool *pool;
    u8 mode = gSaveBlock2Ptr->diffBossRosters;
    u16 familyIndices[BOSS_FILLER_POOL_MAX];
    u8 familyCount;
    enum Species used[BOSS_WORKING_SIZE];
    u8 usedCount = 0;
    u8 aceIndices[BOSS_ACE_COUNT];
    u8 aceCount;
    u8 acePick;
    u8 i;

    if (mode == 0)
        return FALSE;
    if (!GetBossRosterInfo(leaderId, &info) || info.pool == NULL)
        return FALSE;

    pool = info.pool;
    aceCount = CollectLegalAceIndices(pool, aceIndices);
    if (aceCount == 0)
        return FALSE;

    if (mode == 1)
    {
        u32 tId = (gSaveBlock2Ptr->playerTrainerId[0])
                | (gSaveBlock2Ptr->playerTrainerId[1] << 8)
                | (gSaveBlock2Ptr->playerTrainerId[2] << 16)
                | (gSaveBlock2Ptr->playerTrainerId[3] << 24);
        InitBossSeed(tId, leaderId, gSaveBlock3Ptr->bossResetCount);
    }

    familyCount = CollectFillerFamilyIndices(pool->viableTypes, familyIndices);
    for (i = 0; i < 5; i++)
    {
        enum Species pick = PickWeightedFamilySpawn(familyIndices, familyCount, mode, used, usedCount);
        if (pick == SPECIES_NONE)
            return FALSE;
        outSpecies[i] = pick;
        outLevels[i] = pool->normalLevel;
        outAceRefs[i] = NULL;
        outIsAce[i] = FALSE;
        used[usedCount++] = pick;
    }

    if (info.lockStarterAce)
    {
        acePick = RivalStarterAceSlot(trainerId);
        if (acePick >= BOSS_ACE_COUNT || pool->aces[acePick].family == SPECIES_NONE
         || !IsSpeciesAllowedByGenCap(pool->aces[acePick].family))
            acePick = aceIndices[0];
    }
    else
    {
        ShuffleIndices(aceIndices, aceCount, mode);
        acePick = aceIndices[0];
    }

    outSpecies[BOSS_ACE_SLOT] = pool->aces[acePick].family;
    outLevels[BOSS_ACE_SLOT] = pool->aceLevel;
    outAceRefs[BOSS_ACE_SLOT] = &pool->aces[acePick];
    outIsAce[BOSS_ACE_SLOT] = TRUE;
    return TRUE;
}

static bool8 GetBossRosterInfo(u8 leaderId, struct BossRosterInfo *info)
{
    struct BossRosterInfo leader = {NULL, BOSS_CATEGORY_LEADER, FALSE};
    struct BossRosterInfo rival = {NULL, BOSS_CATEGORY_RIVAL, FALSE};
    struct BossRosterInfo rivalStarter = {NULL, BOSS_CATEGORY_RIVAL, TRUE};

    switch (leaderId)
    {
    case BOSS_ROSTER_ROXANNE: leader.pool = &gRoxanneBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BRAWLY: leader.pool = &gBrawlyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_WATTSON: leader.pool = &gWattsonBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_FLANNERY: leader.pool = &gFlanneryBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_NORMAN: leader.pool = &gNormanBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_WINONA: leader.pool = &gWinonaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_TATE_AND_LIZA: leader.pool = &gTateAndLizaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_JUAN: leader.pool = &gJuanBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_SIDNEY: leader.pool = &gSidneyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_PHOEBE: leader.pool = &gPhoebeBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_GLACIA: leader.pool = &gGlaciaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_DRAKE: leader.pool = &gDrakeBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_WALLACE: leader.pool = &gWallaceBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_RIVAL: rivalStarter.pool = &gRivalBossPool; *info = rivalStarter; return TRUE;
    case BOSS_ROSTER_WALLY: rival.pool = &gWallyBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_ARCHIE: rival.pool = &gArchieBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_MAXIE: rival.pool = &gMaxieBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_MATT: rival.pool = &gMattBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_SHELLY: rival.pool = &gShellyBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_TABITHA: rival.pool = &gTabithaBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_STEVEN: rival.pool = &gStevenBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_BROCK: leader.pool = &gBrockBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_MISTY: leader.pool = &gMistyBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_LT_SURGE: leader.pool = &gLtSurgeBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_ERIKA: leader.pool = &gErikaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_KOGA: leader.pool = &gKogaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_SABRINA: leader.pool = &gSabrinaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BLAINE: leader.pool = &gBlaineBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_GIOVANNI: rival.pool = &gGiovanniBossPool; *info = rival; return TRUE;
    case BOSS_ROSTER_LORELEI: leader.pool = &gLoreleiBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_BRUNO_KANTO: leader.pool = &gBrunoKantoBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_AGATHA: leader.pool = &gAgathaBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_LANCE_KANTO: leader.pool = &gLanceKantoBossPool; *info = leader; return TRUE;
    case BOSS_ROSTER_RIVAL_KANTO: rivalStarter.pool = &gRivalKantoBossPool; *info = rivalStarter; return TRUE;
    case BOSS_ROSTER_CHAMPION_KANTO: rivalStarter.pool = &gChampionKantoBossPool; *info = rivalStarter; return TRUE;
    default: return FALSE;
    }
}

bool8 BuildDynamicBossParty(u8 leaderId, u8 bossType, u16 trainerId, struct Pokemon *enemyParty)
{
    struct BossRosterInfo info;
    enum Species species[BOSS_WORKING_SIZE];
    u8 levels[BOSS_WORKING_SIZE];
    const struct BossAceEntry *aceRefs[BOSS_WORKING_SIZE];
    bool8 isAce[BOSS_WORKING_SIZE];
    struct Pokemon tempBossPool[BOSS_WORKING_SIZE];
    u8 mode = gSaveBlock2Ptr->diffBossRosters;
    u8 partySize;
    u8 i;
    u16 diffAI = gSaveBlock2Ptr->diffAI;
    u16 threshold = 250 + (75 * diffAI);
    u8 availableMask = 0x3F;
    bool8 aceChosen = FALSE;

    if (!GetBossRosterInfo(leaderId, &info))
        return FALSE;
    if (!DraftBossWorkingPool(leaderId, trainerId, species, levels, aceRefs, isAce))
        return FALSE;

    for (i = 0; i < BOSS_WORKING_SIZE; i++)
    {
        u8 nature = NatureBoostingHighestLoweringLowest(species[i]);
        u32 personality = RollBossPersonalityForNature(nature);
        u8 abilityNum = 0;

        CreateMon(&tempBossPool[i], species[i], levels[i], personality, OTID_STRUCT_PLAYER_ID);
        if (isAce[i] && aceRefs[i] != NULL)
            abilityNum = aceRefs[i]->abilityNum;
        SetMonData(&tempBossPool[i], MON_DATA_ABILITY_NUM, &abilityNum);
        ApplyBossAutoEVs(&tempBossPool[i]);
        ApplyBossIVs(&tempBossPool[i]);
        sWorkingAces[i] = aceRefs[i];
        sWorkingIsAce[i] = isAce[i];
    }

    ApplyDynamicBossScaling(tempBossPool, BOSS_WORKING_SIZE);
    if (IsRoute103Rival(trainerId))
        CapRoute103RivalLevels(tempBossPool, BOSS_WORKING_SIZE);

    for (i = 0; i < BOSS_WORKING_SIZE; i++)
    {
        u8 scaledLevel;

        ApplyBossStageOrEvolution(&tempBossPool[i], aceRefs[i], isAce[i]);
        scaledLevel = GetMonData(&tempBossPool[i], MON_DATA_LEVEL);
        if (isAce[i] && aceRefs[i] != NULL)
            ApplyAceBandMovesAndItem(&tempBossPool[i], aceRefs[i], scaledLevel);
        else
            GiveMonInitialMoveset(&tempBossPool[i]);
        CalculateMonStats(&tempBossPool[i]);
    }

    partySize = CalculatePlayerPartyCount();
    if (gSpecialVar_0x8005 >= 1 && gSpecialVar_0x8005 < partySize)
        partySize = gSpecialVar_0x8005;
    if (bossType == BOSS_TYPE_CHAMPION)
        partySize = 6;
    if (partySize < 1)
        partySize = 1;
    if (partySize > PARTY_SIZE)
        partySize = PARTY_SIZE;

    for (i = 0; i < partySize; i++)
    {
        u8 selectedIdx;

        if (i == partySize - 1 && !aceChosen)
        {
            selectedIdx = BOSS_ACE_SLOT;
        }
        else
        {
            u16 aiRoll = GetBossRoll(mode, 1024);
            struct Pokemon *playerMon = &gParties[B_TRAINER_PLAYER][i];

            if (aiRoll > threshold)
                selectedIdx = GetRandomAvailableMon(availableMask, mode);
            else
                selectedIdx = GetBestBossMonCounter(playerMon, tempBossPool, availableMask, mode);
        }

        if (selectedIdx == BOSS_ACE_SLOT)
            aceChosen = TRUE;

        enemyParty[i] = tempBossPool[selectedIdx];
        availableMask &= ~(1u << selectedIdx);
    }

    for (i = partySize; i < PARTY_SIZE; i++)
        ZeroMonData(&enemyParty[i]);

    return TRUE;
}

'''

# CapRoute103 is inside route103 slice - need CapRoute103RivalLevels function which is after IsRoute103Rival
# route103 slice was to Party builder - includes CapRoute103RivalLevels. Good.

# Fix: CapRoute103RivalLevels is used before it's defined if we put Draft before route103.
# Order: leader_map, evo_helpers, seed helpers + draft helpers that don't need Cap,
# counter, route103 (IsRoute103 + Cap), BuildDynamicBossParty, trim, include data

# Actually Build is in NEW_ENGINE's SEED_AND_HELPERS - CapRoute103 must come before Build.
# Split SEED_AND_HELPERS: put Draft helpers before Build, but Build after CapRoute103.

parts = [
    NEW_ENGINE,
    scaling,
    "\n",
    leader_map,
    "\n",
    evo_helpers,
    "\n",
    SEED_AND_HELPERS.split("bool8 BuildDynamicBossParty")[0],  # everything before Build
    "\n",
    counter,
    "\n",
    route103,  # includes CapRoute103RivalLevels
    "\n",
    "bool8 BuildDynamicBossParty" + SEED_AND_HELPERS.split("bool8 BuildDynamicBossParty")[1],
    "\n",
    trim,
    '\n#include "data/boss_rosters.h"\n',
]

out = "".join(parts)
# Fix CapRoute103 forward: Build references CapRoute103RivalLevels and IsRoute103Rival - both in route103 before Build. Good.
# GetBossRosterInfo is used in Draft before its definition - Draft is before GetBossRosterInfo in SEED_AND_HELPERS!
# Looking at my SEED_AND_HELPERS - DraftBossWorkingPool calls GetBossRosterInfo, then GetBossRosterInfo is defined, then Build.
# In C, static functions need forward decl or order. I have forward decl for GetBossRosterInfo at top. Good.

SRC.write_text(out, encoding="utf-8")
print(f"wrote {SRC} ({len(out.splitlines())} lines)")
