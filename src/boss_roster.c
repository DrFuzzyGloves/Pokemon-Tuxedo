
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
#include "battle_gimmick.h"
#include "item.h"
#include "move.h"
#include "constants/form_change_types.h"
#include "constants/hold_effects.h"
#include "constants/pokemon.h"

extern u8 GetPlayerEffectiveAverage(void);

struct BossRosterInfo {
    const struct BossRosterPool *pool;
    u8 category;
    bool8 lockStarterAce;
};

#define BOSS_FILLER_POOL_MAX 96
#define BOSS_WORKING_SIZE 8
#define BOSS_FILLER_COUNT 6
#define BOSS_ACE_SLOT_A 6
#define BOSS_ACE_SLOT_B 7

enum BossDraftKind
{
    BOSS_DRAFT_NORMAL,
    BOSS_DRAFT_SINGLE_ACE,
    BOSS_DRAFT_ACE_PAIR,
};

static u32 sBossSeed;
static const struct BossAceEntry *sWorkingAces[BOSS_WORKING_SIZE];
static bool8 sWorkingIsAce[BOSS_WORKING_SIZE];
static u8 sDraftKind;
static u8 sDraftCount;

static bool8 GetBossRosterInfo(u8 leaderId, struct BossRosterInfo *info);
static inline u8 GetBestBossMonCounter(struct Pokemon *playerMon, struct Pokemon *tempBossPool, u8 availableMask, u8 mode);

void ApplyDynamicBossScaling(struct Pokemon *pool, u8 poolSize)
{
    // 1. Classic Bypass
    if (gSaveBlock2Ptr->diffLevel == 0)
        return;

    // 2. Fetch Player Anchor and Calculate Dynamic Bounds
    u8 playerAvg = GetPlayerEffectiveAverage();
    u8 diffLevel = gSaveBlock2Ptr->diffLevel;

    // - HHHH13 - Separate floor/ceiling % around the player average (was a single ± bound).
    // Same value for now; matches prior ±15.
    u8 lowerPercents[7] = {0, 12, 11, 10, 9, 8, 7};
    u8 upperPercents[7] = {0, 7, 8, 9, 10, 11, 12};
    s8 levelShifts[7]   = {0, -2, -1, 0, 1, 2, 3};
    s8 percentShifts[7] = {0, -5, -3, 0, 3, 5, 8};

    u8 minBound = ((u32)playerAvg * (100 - lowerPercents[diffLevel])) / 100;
    u8 maxBound = ((u32)playerAvg * (100 + upperPercents[diffLevel])) / 100;

    // 3. Process Each Pokemon Individually in the passed pool
    for (u8 i = 0; i < poolSize; i++)
    {
        if (GetMonData(&pool[i], MON_DATA_SPECIES) != SPECIES_NONE &&
            !GetMonData(&pool[i], MON_DATA_IS_EGG))
        {
            s16 currentLevel = GetMonData(&pool[i], MON_DATA_LEVEL);
            s16 targetLevel = currentLevel;

            // First clamp: Move to nearest bound if outside
            if (targetLevel < minBound) targetLevel = minBound;
            else if (targetLevel > maxBound) targetLevel = maxBound;

            // Calculate flat and percent bonuses independently based on clamped targetLevel
            s16 flatBonus = levelShifts[diffLevel];
            s16 percentBonus = (targetLevel * percentShifts[diffLevel]) / 100;

            // Apply both individual bonuses to the level
            targetLevel = targetLevel + flatBonus + percentBonus;

            // Second clamp: Strict bounds enforcement
            if (targetLevel < minBound) targetLevel = minBound;
            else if (targetLevel > maxBound) targetLevel = maxBound;

            // The Hard Limits
            if (targetLevel < 1) targetLevel = 1;
            if (targetLevel > MAX_LEVEL) targetLevel = MAX_LEVEL;

            // Save the new level back to the Pokemon
            u8 finalLevel = (u8)targetLevel;
            SetMonData(&pool[i], MON_DATA_LEVEL, &finalLevel);

            // - HHHH3 - Level Scaling - XP Update
            u16 species = GetMonData(&pool[i], MON_DATA_SPECIES);
            u32 newExp = gExperienceTables[gSpeciesInfo[species].growthRate][finalLevel];
            SetMonData(&pool[i], MON_DATA_EXP, &newExp);

            // - HHHH4 - Level Scaling - Updating Stats
            CalculateMonStats(&pool[i]);

            // Set current HP to match new calculated MAX_HP
            u16 maxHP = GetMonData(&pool[i], MON_DATA_MAX_HP);
            SetMonData(&pool[i], MON_DATA_HP, &maxHP);
        }
    }
}

// Evaluate all 4 moves of an AI boss and return the index of the best one based on type matching

u8 GetLeaderIdFromTrainerId(u16 trainerId)
{
    switch (trainerId)
    {
        case TRAINER_ROXANNE_1:
        case TRAINER_ROXANNE_2:
        case TRAINER_ROXANNE_3:
        case TRAINER_ROXANNE_4:
        case TRAINER_ROXANNE_5:
            return 0;
        case TRAINER_BRAWLY_1:
        case TRAINER_BRAWLY_2:
        case TRAINER_BRAWLY_3:
        case TRAINER_BRAWLY_4:
        case TRAINER_BRAWLY_5:
            return 1;
        case TRAINER_WATTSON_1:
        case TRAINER_WATTSON_2:
        case TRAINER_WATTSON_3:
        case TRAINER_WATTSON_4:
        case TRAINER_WATTSON_5:
            return 2;
        case TRAINER_FLANNERY_1:
        case TRAINER_FLANNERY_2:
        case TRAINER_FLANNERY_3:
        case TRAINER_FLANNERY_4:
        case TRAINER_FLANNERY_5:
            return 3;
        case TRAINER_NORMAN_1:
        case TRAINER_NORMAN_2:
        case TRAINER_NORMAN_3:
        case TRAINER_NORMAN_4:
        case TRAINER_NORMAN_5:
            return 4;
        case TRAINER_WINONA_1:
        case TRAINER_WINONA_2:
        case TRAINER_WINONA_3:
        case TRAINER_WINONA_4:
        case TRAINER_WINONA_5:
            return 5;
        case TRAINER_TATE_AND_LIZA_1:
        case TRAINER_TATE_AND_LIZA_2:
        case TRAINER_TATE_AND_LIZA_3:
        case TRAINER_TATE_AND_LIZA_4:
        case TRAINER_TATE_AND_LIZA_5:
            return 6;
        case TRAINER_JUAN_1:
        case TRAINER_JUAN_2:
        case TRAINER_JUAN_3:
        case TRAINER_JUAN_4:
        case TRAINER_JUAN_5:
            return 7;
        case TRAINER_SIDNEY:
            return 8;
        case TRAINER_PHOEBE:
            return 9;
        case TRAINER_GLACIA:
            return 10;
        case TRAINER_DRAKE:
            return 11;
        case TRAINER_WALLACE:
            return BOSS_ROSTER_WALLACE;

        // Brendan and May share one pool. The trainer id says which starter is the ace.
        case TRAINER_BRENDAN_ROUTE_103_TREECKO:
        case TRAINER_BRENDAN_ROUTE_110_TREECKO:
        case TRAINER_BRENDAN_ROUTE_119_TREECKO:
        case TRAINER_BRENDAN_RUSTBORO_TREECKO:
        case TRAINER_BRENDAN_LILYCOVE_TREECKO:
        case TRAINER_BRENDAN_ROUTE_103_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_110_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_119_TORCHIC:
        case TRAINER_BRENDAN_RUSTBORO_TORCHIC:
        case TRAINER_BRENDAN_LILYCOVE_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_103_MUDKIP:
        case TRAINER_BRENDAN_ROUTE_110_MUDKIP:
        case TRAINER_BRENDAN_ROUTE_119_MUDKIP:
        case TRAINER_BRENDAN_RUSTBORO_MUDKIP:
        case TRAINER_BRENDAN_LILYCOVE_MUDKIP:
        case TRAINER_MAY_ROUTE_103_TREECKO:
        case TRAINER_MAY_ROUTE_110_TREECKO:
        case TRAINER_MAY_ROUTE_119_TREECKO:
        case TRAINER_MAY_RUSTBORO_TREECKO:
        case TRAINER_MAY_LILYCOVE_TREECKO:
        case TRAINER_MAY_ROUTE_103_TORCHIC:
        case TRAINER_MAY_ROUTE_110_TORCHIC:
        case TRAINER_MAY_ROUTE_119_TORCHIC:
        case TRAINER_MAY_RUSTBORO_TORCHIC:
        case TRAINER_MAY_LILYCOVE_TORCHIC:
        case TRAINER_MAY_ROUTE_103_MUDKIP:
        case TRAINER_MAY_ROUTE_110_MUDKIP:
        case TRAINER_MAY_ROUTE_119_MUDKIP:
        case TRAINER_MAY_RUSTBORO_MUDKIP:
        case TRAINER_MAY_LILYCOVE_MUDKIP:
        case TRAINER_BRENDAN_PLACEHOLDER:
        case TRAINER_MAY_PLACEHOLDER:
            return BOSS_ROSTER_RIVAL;

        case TRAINER_WALLY_MAUVILLE:
        case TRAINER_WALLY_VR_1:
        case TRAINER_WALLY_VR_2:
        case TRAINER_WALLY_VR_3:
        case TRAINER_WALLY_VR_4:
        case TRAINER_WALLY_VR_5:
            return BOSS_ROSTER_WALLY;

        case TRAINER_ARCHIE:
            return BOSS_ROSTER_ARCHIE;
        case TRAINER_MAXIE_MAGMA_HIDEOUT:
        case TRAINER_MAXIE_MT_CHIMNEY:
        case TRAINER_MAXIE_MOSSDEEP:
            return BOSS_ROSTER_MAXIE;
        case TRAINER_MATT:
            return BOSS_ROSTER_MATT;
        case TRAINER_SHELLY_WEATHER_INSTITUTE:
        case TRAINER_SHELLY_SEAFLOOR_CAVERN:
            return BOSS_ROSTER_SHELLY;
        case TRAINER_TABITHA_MT_CHIMNEY:
        case TRAINER_TABITHA_MAGMA_HIDEOUT:
        case TRAINER_TABITHA_MOSSDEEP:
            return BOSS_ROSTER_TABITHA;

        case TRAINER_STEVEN:
            return BOSS_ROSTER_STEVEN;

        // Kanto / FRLG gym leaders
        case TRAINER_LEADER_BROCK:
            return BOSS_ROSTER_BROCK;
        case TRAINER_LEADER_MISTY:
            return BOSS_ROSTER_MISTY;
        case TRAINER_LEADER_LT_SURGE:
            return BOSS_ROSTER_LT_SURGE;
        case TRAINER_LEADER_ERIKA:
            return BOSS_ROSTER_ERIKA;
        case TRAINER_LEADER_KOGA:
            return BOSS_ROSTER_KOGA;
        case TRAINER_LEADER_SABRINA:
            return BOSS_ROSTER_SABRINA;
        case TRAINER_LEADER_BLAINE:
            return BOSS_ROSTER_BLAINE;

        // Giovanni: Rocket hideout, Silph, and Viridian Gym share one pool
        case TRAINER_BOSS_GIOVANNI:
        case TRAINER_BOSS_GIOVANNI_2:
        case TRAINER_LEADER_GIOVANNI:
            return BOSS_ROSTER_GIOVANNI;

        case TRAINER_ELITE_FOUR_LORELEI:
        case TRAINER_ELITE_FOUR_LORELEI_2:
            return BOSS_ROSTER_LORELEI;
        case TRAINER_ELITE_FOUR_BRUNO:
        case TRAINER_ELITE_FOUR_BRUNO_2:
            return BOSS_ROSTER_BRUNO_KANTO;
        case TRAINER_ELITE_FOUR_AGATHA:
        case TRAINER_ELITE_FOUR_AGATHA_2:
            return BOSS_ROSTER_AGATHA;
        case TRAINER_ELITE_FOUR_LANCE:
        case TRAINER_ELITE_FOUR_LANCE_2:
            return BOSS_ROSTER_LANCE_KANTO;

        // Blue / rival — suffix names the rival's starter
        case TRAINER_RIVAL_OAKS_LAB_SQUIRTLE:
        case TRAINER_RIVAL_OAKS_LAB_BULBASAUR:
        case TRAINER_RIVAL_OAKS_LAB_CHARMANDER:
        case TRAINER_RIVAL_ROUTE22_EARLY_SQUIRTLE:
        case TRAINER_RIVAL_ROUTE22_EARLY_BULBASAUR:
        case TRAINER_RIVAL_ROUTE22_EARLY_CHARMANDER:
        case TRAINER_RIVAL_CERULEAN_SQUIRTLE:
        case TRAINER_RIVAL_CERULEAN_BULBASAUR:
        case TRAINER_RIVAL_CERULEAN_CHARMANDER:
        case TRAINER_RIVAL_SS_ANNE_SQUIRTLE:
        case TRAINER_RIVAL_SS_ANNE_BULBASAUR:
        case TRAINER_RIVAL_SS_ANNE_CHARMANDER:
        case TRAINER_RIVAL_POKEMON_TOWER_SQUIRTLE:
        case TRAINER_RIVAL_POKEMON_TOWER_BULBASAUR:
        case TRAINER_RIVAL_POKEMON_TOWER_CHARMANDER:
        case TRAINER_RIVAL_SILPH_SQUIRTLE:
        case TRAINER_RIVAL_SILPH_BULBASAUR:
        case TRAINER_RIVAL_SILPH_CHARMANDER:
        case TRAINER_RIVAL_ROUTE22_LATE_SQUIRTLE:
        case TRAINER_RIVAL_ROUTE22_LATE_BULBASAUR:
        case TRAINER_RIVAL_ROUTE22_LATE_CHARMANDER:
            return BOSS_ROSTER_RIVAL_KANTO;

        case TRAINER_CHAMPION_FIRST_SQUIRTLE:
        case TRAINER_CHAMPION_FIRST_BULBASAUR:
        case TRAINER_CHAMPION_FIRST_CHARMANDER:
        case TRAINER_CHAMPION_REMATCH_SQUIRTLE:
        case TRAINER_CHAMPION_REMATCH_BULBASAUR:
        case TRAINER_CHAMPION_REMATCH_CHARMANDER:
            return BOSS_ROSTER_CHAMPION_KANTO;

        default: return 0xFF; // 0xFF means "This is just a normal route trainer"
    }
}


// - HHHH - Helpers for (D)Evolution
static u8 GetRequiredEvolutionLevel(u16 preEvo, u16 targetSpecies)
{
    const struct Evolution *evolutions = GetSpeciesEvolutions(preEvo);
    
    if (evolutions == NULL) 
        return 0;
        
    for (int i = 0; evolutions[i].method != EVOLUTIONS_END; i++)
    {
        if (evolutions[i].targetSpecies == targetSpecies)
        {
            // Obtaining Evolution method
            if (evolutions[i].method == EVO_LEVEL) 
            {
                return evolutions[i].param;
            }
        }
    }
    return 0;
}
// -------------------------------------

// - HHHH12 - Level Scaling - Regional form from a held item
// The plain form waits when the Pokémon is holding the item that takes the other form.
static bool8 RegionalItemClaimsPlainEvolution(const struct Evolution *evolutions, int index, u16 held)
{
    u16 method = evolutions[index].method;
    u16 param = evolutions[index].param;
    int k, p;

    if (evolutions[index].params != NULL)
        return FALSE;

    for (k = 0; evolutions[k].method != EVOLUTIONS_END; k++)
    {
        if (k == index || evolutions[k].params == NULL)
            continue;
        if (evolutions[k].method != method || evolutions[k].param != param)
            continue;
        for (p = 0; evolutions[k].params[p].condition != CONDITIONS_END; p++)
        {
            if (evolutions[k].params[p].condition == IF_HOLD_REGION_ITEM
             && ItemIsFromRegion(held, evolutions[k].params[p].arg1))
                return TRUE;
        }
    }
    return FALSE;
}

// - KKKK22 - Boss evolution
// - HHHH8 - Level Scaling - Boss evolve and devolve
// zeroEvoLevel is the stand-in when the data lists 0. A real level uses its own number.
void ApplyDynamicEvolution(struct Pokemon *mon, u8 zeroEvoLevel)
{
    u16 currentSpecies = GetMonData(mon, MON_DATA_SPECIES);
    u8 level = GetMonData(mon, MON_DATA_LEVEL);

    // --- PART 1: DE-EVOLUTION ---
    bool8 devolved = TRUE;
    while (devolved)
    {
        devolved = FALSE;

        u16 preEvo = GetSpeciesPreEvolution(currentSpecies);

        if (preEvo != SPECIES_NONE && preEvo != currentSpecies)
        {
            u8 requiredLevel = GetRequiredEvolutionLevel(preEvo, currentSpecies);

            if (requiredLevel > 0 && level < requiredLevel)
            {
                currentSpecies = preEvo;
                SetMonData(mon, MON_DATA_SPECIES, &currentSpecies);

                CalculateMonStats(mon);
                u16 maxHP = GetMonData(mon, MON_DATA_MAX_HP);
                SetMonData(mon, MON_DATA_HP, &maxHP);
                SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[currentSpecies].speciesName);

                devolved = TRUE;
            }
        }
    }

    // --- PART 2: FORWARD EVOLUTION ---
    bool8 evolved = TRUE;

    while (evolved)
    {
        evolved = FALSE;

        u16 possibleTargets[16];
        u8 possibleEvoLevels[16];
        u16 possibleEvoTypes[16];
        u8 validEvos = 0;

        const struct Evolution *evolutions = GetSpeciesEvolutions(currentSpecies);

        if (evolutions != NULL)
        {
            for (int i = 0; evolutions[i].method != EVOLUTIONS_END && validEvos < 16; i++)
            {
                u16 method = evolutions[i].method;
                u16 param = evolutions[i].param;
                u16 target = evolutions[i].targetSpecies;
                u8 requiredLevel;
                u8 evoType;

                if (target == SPECIES_NONE)
                    continue;

                // - HHHH10 - Level Scaling - A solo way to evolve
                // A real level that also asks for a held item only counts when the Pokémon is holding it.
                // A real level that also asks for missing health only counts when that much health is missing.
                // - HHHH12 - Level Scaling - Regional form from a held item
                {
                    u16 held = GetMonData(mon, MON_DATA_HELD_ITEM);

                    if (evolutions[i].params != NULL)
                    {
                        const struct EvolutionParam *extra = evolutions[i].params;
                        u32 hp = GetMonData(mon, MON_DATA_HP);
                        u32 maxHp = GetMonData(mon, MON_DATA_MAX_HP);
                        bool8 blocked = FALSE;
                        int p;

                        for (p = 0; extra[p].condition != CONDITIONS_END; p++)
                        {
                            if (extra[p].condition == IF_HOLD_REGION_ITEM && !ItemIsFromRegion(held, extra[p].arg1))
                                blocked = TRUE;
                            if ((method == EVO_LEVEL || method == EVO_LEVEL_BATTLE_ONLY) && param > 0)
                            {
                                if (extra[p].condition == IF_HOLD_ITEM && held != extra[p].arg1)
                                    blocked = TRUE;
                                if (extra[p].condition == IF_CURRENT_DAMAGE_GE && (hp == 0 || maxHp < extra[p].arg1 || maxHp - hp < extra[p].arg1))
                                    blocked = TRUE;
                            }
                        }
                        if (blocked)
                            continue;
                    }
                    else if (RegionalItemClaimsPlainEvolution(evolutions, i, held))
                    {
                        continue;
                    }
                }

                // 0 means a condition or a trade. 1 is that path, 0 is a real level, 2 is a stone or other item.
                if (param == 0)
                {
                    requiredLevel = zeroEvoLevel;
                    evoType = 1;
                }
                else if (method == EVO_LEVEL || method == EVO_LEVEL_BATTLE_ONLY)
                {
                    if (param > MAX_LEVEL)
                        continue;
                    requiredLevel = param;
                    evoType = 0;
                }
                else
                {
                    // - HHHH11 - Evolution items / stones on scaled wild/trainer/boss mons
                    requiredLevel = 50;
                    evoType = 2;
                }

                if (level < requiredLevel)
                    continue;

                possibleTargets[validEvos] = target;
                possibleEvoLevels[validEvos] = requiredLevel;
                possibleEvoTypes[validEvos] = evoType;
                validEvos++;
            }
        }

        if (validEvos > 0)
        {
            u8 choice = Random() % validEvos;
            u16 targetSpecies = possibleTargets[choice];
            u8 evoReq = possibleEvoLevels[choice];
            u16 evoType = possibleEvoTypes[choice];
            s16 evoChance;

            if (evoType == 0)
                evoChance = 700 + ((level - evoReq) * 70);
            else if (evoType == 1)
                evoChance = 400 + ((level - evoReq) * 40);
            else
                evoChance = 200 + ((level - evoReq) * 20);

            if (evoChance < 0)
                evoChance = 0;
            if (evoType == 2)
            {
                if (evoChance > 500)
                    evoChance = 500;
            }
            else if (evoChance > 1010)
            {
                evoChance = 1010;
            }

            u16 roll = Random() & 1023;

            if (roll < evoChance)
            {
                currentSpecies = targetSpecies;

                SetMonData(mon, MON_DATA_SPECIES, &currentSpecies);

                CalculateMonStats(mon);
                u16 maxHP = GetMonData(mon, MON_DATA_MAX_HP);
                SetMonData(mon, MON_DATA_HP, &maxHP);
                SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[currentSpecies].speciesName);

                evolved = TRUE;
            }
            else if (evoType == 0 && evoChance == 1000 && GetMonData(mon, MON_DATA_HELD_ITEM) == ITEM_NONE)
            {
                u16 everstone = ITEM_EVERSTONE;
                SetMonData(mon, MON_DATA_HELD_ITEM, &everstone);
            }
        }
    }
}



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

static const struct BossAceBand *GetAceBand(const struct BossAceEntry *ace, u8 level)
{
    return &ace->bands[AceBandForLevel(level)];
}

static void ApplyAceBandLoadout(struct Pokemon *mon, const struct BossAceEntry *ace, u8 level)
{
    const struct BossAceBand *band = GetAceBand(ace, level);
    u8 i;
    u16 item;
    u8 abilityNum = band->abilityNum;

    for (i = 0; i < 4; i++)
        SetMonMoveSlot(mon, band->moves[i], i);

    item = band->heldItem;
    if (item != ITEM_NONE)
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);

    SetMonData(mon, MON_DATA_ABILITY_NUM, &abilityNum);
}

// First mega stone listed for the species, or ITEM_NONE.
static enum Item GetMegaStoneForSpecies(enum Species species)
{
    const struct FormChange *formChanges = GetSpeciesFormChanges(species);
    u32 i;

    if (formChanges == NULL)
        return ITEM_NONE;

    for (i = 0; formChanges[i].method != FORM_CHANGE_TERMINATOR; i++)
    {
        if (formChanges[i].method == FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM)
            return formChanges[i].param1;
    }
    return ITEM_NONE;
}

static bool8 SpeciesCanMegaEvolve(enum Species species)
{
    if (GetMegaStoneForSpecies(species) != ITEM_NONE)
        return TRUE;
    return DoesSpeciesHaveFormChangeMethod(species, FORM_CHANGE_BATTLE_MEGA_EVOLUTION_MOVE);
}

static enum Item GetTypeZCrystal(enum Type type)
{
    static const u16 sTypeZCrystals[NUMBER_OF_MON_TYPES] =
    {
        [TYPE_NORMAL] = ITEM_NORMALIUM_Z,
        [TYPE_FIGHTING] = ITEM_FIGHTINIUM_Z,
        [TYPE_FLYING] = ITEM_FLYINIUM_Z,
        [TYPE_POISON] = ITEM_POISONIUM_Z,
        [TYPE_GROUND] = ITEM_GROUNDIUM_Z,
        [TYPE_ROCK] = ITEM_ROCKIUM_Z,
        [TYPE_BUG] = ITEM_BUGINIUM_Z,
        [TYPE_GHOST] = ITEM_GHOSTIUM_Z,
        [TYPE_STEEL] = ITEM_STEELIUM_Z,
        [TYPE_FIRE] = ITEM_FIRIUM_Z,
        [TYPE_WATER] = ITEM_WATERIUM_Z,
        [TYPE_GRASS] = ITEM_GRASSIUM_Z,
        [TYPE_ELECTRIC] = ITEM_ELECTRIUM_Z,
        [TYPE_PSYCHIC] = ITEM_PSYCHIUM_Z,
        [TYPE_ICE] = ITEM_ICIUM_Z,
        [TYPE_DRAGON] = ITEM_DRAGONIUM_Z,
        [TYPE_DARK] = ITEM_DARKINIUM_Z,
        [TYPE_FAIRY] = ITEM_FAIRIUM_Z,
    };

    if (type <= TYPE_NONE || type >= NUMBER_OF_MON_TYPES)
        return ITEM_NONE;
    return sTypeZCrystals[type];
}

static enum Item GetZCrystalForMon(struct Pokemon *mon)
{
    u8 i;
    for (i = 0; i < MAX_MON_MOVES; i++)
    {
        enum Move move = GetMonData(mon, MON_DATA_MOVE1 + i);
        enum Item crystal;
        if (move == MOVE_NONE)
            continue;
        if (GetMovePower(move) == 0)
            continue;
        crystal = GetTypeZCrystal(GetMoveType(move));
        if (crystal != ITEM_NONE)
            return crystal;
    }
    return GetTypeZCrystal(gSpeciesInfo[GetMonData(mon, MON_DATA_SPECIES)].types[0]);
}

// Give bosses access to whatever gimmicks the player enabled, when a viable mon exists.
static void ApplyBossPartyGimmicks(struct Pokemon *party, u8 partySize)
{
    u8 aceIndex = partySize - 1;
    u8 i;
    u8 usedSlots = 0; // bit per party index already assigned a gimmick item/role

    if (partySize == 0)
        return;

    if (gSaveBlock2Ptr->gimmickMega)
    {
        enum Species aceSpecies = GetMonData(&party[aceIndex], MON_DATA_SPECIES);
        enum Item megaStone = GetMegaStoneForSpecies(aceSpecies);

        if (megaStone != ITEM_NONE)
        {
            SetMonData(&party[aceIndex], MON_DATA_HELD_ITEM, &megaStone);
            usedSlots |= (1u << aceIndex);
        }
        else if (SpeciesCanMegaEvolve(aceSpecies))
        {
            // Wish mega / move mega — no stone override needed.
            usedSlots |= (1u << aceIndex);
        }
    }

    if (gSaveBlock2Ptr->gimmickTera && gBattleStruct != NULL)
    {
        for (i = 0; i < partySize; i++)
        {
            u8 slot = (aceIndex + i) % partySize;
            enum Species species;
            enum Type teraType;
            enum Item held;

            if (usedSlots & (1u << slot))
                continue;
            held = GetMonData(&party[slot], MON_DATA_HELD_ITEM);
            if (held != ITEM_NONE && GetItemHoldEffect(held) == HOLD_EFFECT_MEGA_STONE)
                continue;

            species = GetMonData(&party[slot], MON_DATA_SPECIES);
            teraType = gSpeciesInfo[species].types[0];
            if (teraType == TYPE_NONE)
                teraType = TYPE_NORMAL;
            SetMonData(&party[slot], MON_DATA_TERA_TYPE, &teraType);
            gBattleStruct->opponentMonCanTera |= (1u << slot);
            usedSlots |= (1u << slot);
            break;
        }
    }

    if (gSaveBlock2Ptr->gimmickDynamax && gBattleStruct != NULL)
    {
        for (i = 0; i < partySize; i++)
        {
            u8 slot = (aceIndex + i) % partySize;
            u32 dynamaxLevel = 10;
            enum Item held;

            if (usedSlots & (1u << slot))
                continue;
            held = GetMonData(&party[slot], MON_DATA_HELD_ITEM);
            if (held != ITEM_NONE && GetItemHoldEffect(held) == HOLD_EFFECT_MEGA_STONE)
                continue;

            SetMonData(&party[slot], MON_DATA_DYNAMAX_LEVEL, &dynamaxLevel);
            gBattleStruct->opponentMonCanDynamax |= (1u << slot);
            usedSlots |= (1u << slot);
            break;
        }
    }

    if (gSaveBlock2Ptr->gimmickZMoves)
    {
        for (i = 0; i < partySize; i++)
        {
            u8 slot = (aceIndex + i) % partySize;
            enum Item crystal;
            enum Item held;

            if (usedSlots & (1u << slot))
                continue;
            held = GetMonData(&party[slot], MON_DATA_HELD_ITEM);
            if (held != ITEM_NONE && GetItemHoldEffect(held) == HOLD_EFFECT_MEGA_STONE)
                continue;

            crystal = GetZCrystalForMon(&party[slot]);
            if (crystal == ITEM_NONE)
                continue;
            SetMonData(&party[slot], MON_DATA_HELD_ITEM, &crystal);
            usedSlots |= (1u << slot);
            break;
        }
    }
}

// SPECIES_NONE = keep family and run normal (d)evolve. Anything else replaces the mon.
static void ApplyBossStageOrEvolution(struct Pokemon *mon, const struct BossAceEntry *ace, bool8 isAce, u8 level)
{
    if (isAce && ace != NULL)
    {
        const struct BossAceBand *band = GetAceBand(ace, level);
        enum Species forced = band->forcedSpecies;
        u16 maxHP;

        if (forced != SPECIES_NONE)
        {
            if (forced != GetMonData(mon, MON_DATA_SPECIES))
            {
                SetMonData(mon, MON_DATA_SPECIES, &forced);
                SetMonData(mon, MON_DATA_NICKNAME, gSpeciesInfo[forced].speciesName);
                CalculateMonStats(mon);
                maxHP = GetMonData(mon, MON_DATA_MAX_HP);
                SetMonData(mon, MON_DATA_HP, &maxHP);
            }
            return;
        }
    }
    ApplyDynamicEvolution(mon, EVO_ZERO_LEVEL_BOSS);
}

// Classic and Average share the same tier bands. Custom uses Average.
static u8 RollFillerTier(u8 mode)
{
    u16 roll = GetBossRoll(mode, 1024);
    u8 ai = gSaveBlock2Ptr->diffAI;

    switch (ai)
    {
    case 1: // Rookie
        if (roll <= 255)
            return T_1;
        if (roll <= 766)
            return T_2;
        if (roll <= 980)
            return T_3;
        return T_4;
    case 2: // Novice
        if (roll <= 127)
            return T_1;
        if (roll <= 666)
            return T_2;
        if (roll <= 920)
            return T_3;
        return T_4;
    case 4: // Experienced
        if (roll <= 255)
            return T_2;
        if (roll <= 800)
            return T_3;
        return T_4;
    case 5: // Veteran
        if (roll <= 700)
            return T_3;
        return T_4;
    case 6: // Expert
        if (roll <= 511)
            return T_3;
        return T_4;
    case 0: // Classic
    case 3: // Average
    default:
        if (roll <= 511)
            return T_2;
        if (roll <= 900)
            return T_3;
        return T_4;
    }
}

// Collect families of one tier matching typeMask ∩ viableTypes.
static u8 CollectFillerFamilyIndices(u32 viableTypes, u32 typeMask, u8 tier, u16 *outIndices)
{
    u8 count = 0;
    u32 i;
    u32 need = viableTypes & typeMask;

    if (need == 0)
        need = viableTypes;

    for (i = 0; i < gWildFamilyCount && count < BOSS_FILLER_POOL_MAX; i++)
    {
        const struct WildFamilyInfo *family = &gWildFamilies[i];
        if (family->spawn == SPECIES_NONE || family->tier != tier)
            continue;
        if ((family->types & need) == 0)
            continue;
        if (!IsSpeciesAllowedByGenCap(family->spawn))
            continue;
        outIndices[count++] = i;
    }
    return count;
}

static u8 CollectFillerFamilyIndicesWithFallback(u32 viableTypes, u32 typeMask, u8 mode, u16 *outIndices)
{
    static const u8 sTierOrder[] = {T_4, T_3, T_2, T_1};
    u8 rolled = RollFillerTier(mode);
    u8 count = CollectFillerFamilyIndices(viableTypes, typeMask, rolled, outIndices);
    u8 i;

    if (count != 0)
        return count;

    for (i = 0; i < ARRAY_COUNT(sTierOrder); i++)
    {
        if (sTierOrder[i] == rolled)
            continue;
        count = CollectFillerFamilyIndices(viableTypes, typeMask, sTierOrder[i], outIndices);
        if (count != 0)
            return count;
    }
    return 0;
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
        return SPECIES_NONE;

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

// Prefer viable types that have been picked least so far (avoid 5× one type).
static u32 BuildUnderrepresentedTypeMask(u32 viableTypes, const u8 *typeCounts)
{
    u8 minCount = 255;
    u32 under = 0;
    u8 t;

    for (t = 0; t < NUMBER_OF_MON_TYPES; t++)
    {
        u32 bit = (1u << t);
        if ((viableTypes & bit) == 0)
            continue;
        if (typeCounts[t] < minCount)
            minCount = typeCounts[t];
    }

    for (t = 0; t < NUMBER_OF_MON_TYPES; t++)
    {
        u32 bit = (1u << t);
        if ((viableTypes & bit) == 0)
            continue;
        if (typeCounts[t] == minCount)
            under |= bit;
    }
    return under != 0 ? under : viableTypes;
}

static void CreditTypeTickets(u32 familyTypes, u32 viableTypes, u8 *typeCounts)
{
    u8 t;
    for (t = 0; t < NUMBER_OF_MON_TYPES; t++)
    {
        u32 bit = (1u << t);
        if ((viableTypes & bit) && (familyTypes & bit))
            typeCounts[t]++;
    }
}

static enum Species PickBalancedFiller(u32 viableTypes, u8 mode,
                                       const enum Species *used, u8 usedCount,
                                       u8 *typeCounts)
{
    u16 indices[BOSS_FILLER_POOL_MAX];
    u8 count;
    u32 prefer = BuildUnderrepresentedTypeMask(viableTypes, typeCounts);
    enum Species pick;
    const struct WildFamilyInfo *family;

    count = CollectFillerFamilyIndicesWithFallback(viableTypes, prefer, mode, indices);
    pick = PickWeightedFamilySpawn(indices, count, mode, used, usedCount);
    if (pick == SPECIES_NONE && prefer != viableTypes)
    {
        count = CollectFillerFamilyIndicesWithFallback(viableTypes, viableTypes, mode, indices);
        pick = PickWeightedFamilySpawn(indices, count, mode, used, usedCount);
    }
    if (pick == SPECIES_NONE)
        return SPECIES_NONE;

    family = GetWildFamilyBySpawn(pick);
    if (family != NULL)
        CreditTypeTickets(family->types, viableTypes, typeCounts);
    else
        CreditTypeTickets((1u << GetSpeciesType(pick, 0)), viableTypes, typeCounts);
    return pick;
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

static bool8 FamilyListHasEntries(const enum Species *list)
{
    return list != NULL && list[0] != SPECIES_NONE;
}

static enum Species PickListedFamily(const enum Species *list, u8 mode,
                                     const enum Species *used, u8 usedCount)
{
    enum Species choices[BOSS_FILLER_POOL_MAX];
    u8 count = 0;
    u8 i;
    u8 j;

    if (list == NULL)
        return SPECIES_NONE;

    for (i = 0; list[i] != SPECIES_NONE && count < BOSS_FILLER_POOL_MAX; i++)
    {
        bool8 taken = FALSE;

        if (!IsSpeciesAllowedByGenCap(list[i]))
            continue;
        for (j = 0; j < usedCount; j++)
        {
            if (used[j] == list[i])
            {
                taken = TRUE;
                break;
            }
        }
        if (!taken)
            choices[count++] = list[i];
    }

    if (count == 0)
        return SPECIES_NONE;
    return choices[GetBossRoll(mode, count)];
}

static bool8 AceFamilyIsLegal(const struct BossRosterPool *pool, u8 aceIndex)
{
    if (aceIndex >= BOSS_ACE_COUNT)
        return FALSE;
    if (pool->aces[aceIndex].family == SPECIES_NONE)
        return FALSE;
    return IsSpeciesAllowedByGenCap(pool->aces[aceIndex].family);
}

static void WriteFillerSlot(enum Species pick, u8 level, u8 slot,
                            enum Species *outSpecies, u8 *outLevels,
                            const struct BossAceEntry **outAceRefs, bool8 *outIsAce)
{
    outSpecies[slot] = pick;
    outLevels[slot] = level;
    outAceRefs[slot] = NULL;
    outIsAce[slot] = FALSE;
}

static void WriteAceSlot(const struct BossRosterPool *pool, u8 aceIndex, u8 slot, u8 aceLevel,
                         enum Species *outSpecies, u8 *outLevels,
                         const struct BossAceEntry **outAceRefs, bool8 *outIsAce)
{
    outSpecies[slot] = pool->aces[aceIndex].family;
    outLevels[slot] = aceLevel;
    outAceRefs[slot] = &pool->aces[aceIndex];
    outIsAce[slot] = TRUE;
}

// 0xFF means this fight has no encounter row, so the pool levels stay in use.
static u8 GetBossEncounterIndex(u8 leaderId, u16 trainerId)
{
    switch (leaderId)
    {
    case BOSS_ROSTER_ROXANNE:
        if (trainerId == TRAINER_ROXANNE_1)
            return 0;
        return 1;
    case BOSS_ROSTER_BRAWLY:
        if (trainerId == TRAINER_BRAWLY_1)
            return 0;
        return 1;
    case BOSS_ROSTER_WATTSON:
        if (trainerId == TRAINER_WATTSON_1)
            return 0;
        return 1;
    case BOSS_ROSTER_FLANNERY:
        if (trainerId == TRAINER_FLANNERY_1)
            return 0;
        return 1;
    case BOSS_ROSTER_NORMAN:
        if (trainerId == TRAINER_NORMAN_1)
            return 0;
        return 1;
    case BOSS_ROSTER_WINONA:
        if (trainerId == TRAINER_WINONA_1)
            return 0;
        return 1;
    case BOSS_ROSTER_TATE_AND_LIZA:
        if (trainerId == TRAINER_TATE_AND_LIZA_1)
            return 0;
        return 1;
    case BOSS_ROSTER_JUAN:
        if (trainerId == TRAINER_JUAN_1)
            return 0;
        return 1;
    case BOSS_ROSTER_SIDNEY:
    case BOSS_ROSTER_PHOEBE:
    case BOSS_ROSTER_GLACIA:
    case BOSS_ROSTER_DRAKE:
    case BOSS_ROSTER_WALLACE:
        return FlagGet(FLAG_SYS_GAME_CLEAR) ? 1 : 0;
    case BOSS_ROSTER_RIVAL:
        switch (trainerId)
        {
        case TRAINER_BRENDAN_ROUTE_103_TREECKO:
        case TRAINER_BRENDAN_ROUTE_103_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_103_MUDKIP:
        case TRAINER_MAY_ROUTE_103_TREECKO:
        case TRAINER_MAY_ROUTE_103_TORCHIC:
        case TRAINER_MAY_ROUTE_103_MUDKIP:
            return 0;
        case TRAINER_BRENDAN_RUSTBORO_TREECKO:
        case TRAINER_BRENDAN_RUSTBORO_TORCHIC:
        case TRAINER_BRENDAN_RUSTBORO_MUDKIP:
        case TRAINER_MAY_RUSTBORO_TREECKO:
        case TRAINER_MAY_RUSTBORO_TORCHIC:
        case TRAINER_MAY_RUSTBORO_MUDKIP:
            return 1;
        case TRAINER_BRENDAN_ROUTE_110_TREECKO:
        case TRAINER_BRENDAN_ROUTE_110_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_110_MUDKIP:
        case TRAINER_MAY_ROUTE_110_TREECKO:
        case TRAINER_MAY_ROUTE_110_TORCHIC:
        case TRAINER_MAY_ROUTE_110_MUDKIP:
            return 2;
        case TRAINER_BRENDAN_ROUTE_119_TREECKO:
        case TRAINER_BRENDAN_ROUTE_119_TORCHIC:
        case TRAINER_BRENDAN_ROUTE_119_MUDKIP:
        case TRAINER_MAY_ROUTE_119_TREECKO:
        case TRAINER_MAY_ROUTE_119_TORCHIC:
        case TRAINER_MAY_ROUTE_119_MUDKIP:
            return 3;
        case TRAINER_BRENDAN_LILYCOVE_TREECKO:
        case TRAINER_BRENDAN_LILYCOVE_TORCHIC:
        case TRAINER_BRENDAN_LILYCOVE_MUDKIP:
        case TRAINER_MAY_LILYCOVE_TREECKO:
        case TRAINER_MAY_LILYCOVE_TORCHIC:
        case TRAINER_MAY_LILYCOVE_MUDKIP:
            return 4;
        default:
            return 0xFF;
        }
    case BOSS_ROSTER_WALLY:
        if (trainerId == TRAINER_WALLY_MAUVILLE)
            return 0;
        if (trainerId == TRAINER_WALLY_VR_1)
            return 1;
        return 2;
    case BOSS_ROSTER_MAXIE:
        if (trainerId == TRAINER_MAXIE_MT_CHIMNEY)
            return 0;
        if (trainerId == TRAINER_MAXIE_MAGMA_HIDEOUT)
            return 1;
        return 2;
    case BOSS_ROSTER_SHELLY:
        if (trainerId == TRAINER_SHELLY_WEATHER_INSTITUTE)
            return 0;
        return 1;
    case BOSS_ROSTER_TABITHA:
        if (trainerId == TRAINER_TABITHA_MT_CHIMNEY)
            return 0;
        if (trainerId == TRAINER_TABITHA_MAGMA_HIDEOUT)
            return 1;
        return 2;
    case BOSS_ROSTER_GIOVANNI:
        if (trainerId == TRAINER_BOSS_GIOVANNI)
            return 0;
        if (trainerId == TRAINER_BOSS_GIOVANNI_2)
            return 1;
        return 2;
    case BOSS_ROSTER_LORELEI:
        return trainerId == TRAINER_ELITE_FOUR_LORELEI_2 ? 1 : 0;
    case BOSS_ROSTER_BRUNO_KANTO:
        return trainerId == TRAINER_ELITE_FOUR_BRUNO_2 ? 1 : 0;
    case BOSS_ROSTER_AGATHA:
        return trainerId == TRAINER_ELITE_FOUR_AGATHA_2 ? 1 : 0;
    case BOSS_ROSTER_LANCE_KANTO:
        return trainerId == TRAINER_ELITE_FOUR_LANCE_2 ? 1 : 0;
    case BOSS_ROSTER_RIVAL_KANTO:
    case BOSS_ROSTER_CHAMPION_KANTO:
        switch (trainerId)
        {
        case TRAINER_RIVAL_OAKS_LAB_SQUIRTLE:
        case TRAINER_RIVAL_OAKS_LAB_BULBASAUR:
        case TRAINER_RIVAL_OAKS_LAB_CHARMANDER:
            return 0;
        case TRAINER_RIVAL_ROUTE22_EARLY_SQUIRTLE:
        case TRAINER_RIVAL_ROUTE22_EARLY_BULBASAUR:
        case TRAINER_RIVAL_ROUTE22_EARLY_CHARMANDER:
            return 1;
        case TRAINER_RIVAL_CERULEAN_SQUIRTLE:
        case TRAINER_RIVAL_CERULEAN_BULBASAUR:
        case TRAINER_RIVAL_CERULEAN_CHARMANDER:
            return 2;
        case TRAINER_RIVAL_SS_ANNE_SQUIRTLE:
        case TRAINER_RIVAL_SS_ANNE_BULBASAUR:
        case TRAINER_RIVAL_SS_ANNE_CHARMANDER:
            return 3;
        case TRAINER_RIVAL_POKEMON_TOWER_SQUIRTLE:
        case TRAINER_RIVAL_POKEMON_TOWER_BULBASAUR:
        case TRAINER_RIVAL_POKEMON_TOWER_CHARMANDER:
            return 4;
        case TRAINER_RIVAL_SILPH_SQUIRTLE:
        case TRAINER_RIVAL_SILPH_BULBASAUR:
        case TRAINER_RIVAL_SILPH_CHARMANDER:
            return 5;
        case TRAINER_RIVAL_ROUTE22_LATE_SQUIRTLE:
        case TRAINER_RIVAL_ROUTE22_LATE_BULBASAUR:
        case TRAINER_RIVAL_ROUTE22_LATE_CHARMANDER:
            return 6;
        case TRAINER_CHAMPION_FIRST_SQUIRTLE:
        case TRAINER_CHAMPION_FIRST_BULBASAUR:
        case TRAINER_CHAMPION_FIRST_CHARMANDER:
            return 7;
        case TRAINER_CHAMPION_REMATCH_SQUIRTLE:
        case TRAINER_CHAMPION_REMATCH_BULBASAUR:
        case TRAINER_CHAMPION_REMATCH_CHARMANDER:
            return 8;
        default:
            return 0xFF;
        }
    default:
        return 0xFF;
    }
}

static void GetBossEncounterLevels(u8 leaderId, u16 trainerId, const struct BossRosterPool *pool,
                                   u8 *normalLevel, u8 *aceLevel)
{
    u8 index = GetBossEncounterIndex(leaderId, trainerId);

    *normalLevel = pool->normalLevel;
    *aceLevel = pool->aceLevel;
    if (pool->encounters != NULL && index < pool->encounterCount)
    {
        *normalLevel = pool->encounters[index].normalLevel;
        *aceLevel = pool->encounters[index].aceLevel;
    }
}

static bool8 DraftBossWorkingPool(u8 leaderId, u16 trainerId,
                                  enum Species *outSpecies, u8 *outLevels,
                                  const struct BossAceEntry **outAceRefs, bool8 *outIsAce)
{
    struct BossRosterInfo info;
    const struct BossRosterPool *pool;
    u8 mode = gSaveBlock2Ptr->diffBossRosters;
    enum Species used[BOSS_WORKING_SIZE];
    u8 usedCount = 0;
    u8 aceIndices[BOSS_ACE_COUNT];
    u8 aceCount;
    u8 acePick;
    u8 pairStarts[4];
    u8 pairCount = 0;
    u8 i;
    u8 normalLevel;
    u8 aceLevel;
    bool8 useFamilyList;

    sDraftKind = BOSS_DRAFT_NORMAL;
    sDraftCount = 0;

    if (mode == 0)
        return FALSE;
    if (!GetBossRosterInfo(leaderId, &info) || info.pool == NULL)
        return FALSE;

    pool = info.pool;
    aceCount = CollectLegalAceIndices(pool, aceIndices);
    if (aceCount == 0)
        return FALSE;
    GetBossEncounterLevels(leaderId, trainerId, pool, &normalLevel, &aceLevel);

    if (mode == 1)
    {
        u32 tId = (gSaveBlock2Ptr->playerTrainerId[0])
                | (gSaveBlock2Ptr->playerTrainerId[1] << 8)
                | (gSaveBlock2Ptr->playerTrainerId[2] << 16)
                | (gSaveBlock2Ptr->playerTrainerId[3] << 24);
        InitBossSeed(tId, leaderId, gSaveBlock3Ptr->bossResetCount);
    }

    useFamilyList = FamilyListHasEntries(pool->viableFamilies);

    {
        u8 typeCounts[NUMBER_OF_MON_TYPES] = {0};

        for (i = 0; i < BOSS_FILLER_COUNT; i++)
        {
            enum Species pick;

            if (useFamilyList)
                pick = PickListedFamily(pool->viableFamilies, mode, used, usedCount);
            else
                pick = SPECIES_NONE;
            if (pick == SPECIES_NONE)
                pick = PickBalancedFiller(pool->viableTypes, mode, used, usedCount, typeCounts);
            if (pick == SPECIES_NONE)
                return FALSE;
            WriteFillerSlot(pick, normalLevel, i, outSpecies, outLevels, outAceRefs, outIsAce);
            used[usedCount++] = pick;
        }
    }

    if (leaderId == BOSS_ROSTER_TATE_AND_LIZA)
    {
        for (i = 0; i < 4; i++)
        {
            u8 first = i * 2;
            if (AceFamilyIsLegal(pool, first) && AceFamilyIsLegal(pool, first + 1))
                pairStarts[pairCount++] = first;
        }

        if (pairCount != 0)
        {
            u8 pair = pairStarts[GetBossRoll(mode, pairCount)];
            WriteAceSlot(pool, pair, BOSS_ACE_SLOT_A, aceLevel, outSpecies, outLevels, outAceRefs, outIsAce);
            WriteAceSlot(pool, pair + 1, BOSS_ACE_SLOT_B, aceLevel, outSpecies, outLevels, outAceRefs, outIsAce);
            sDraftKind = BOSS_DRAFT_ACE_PAIR;
            sDraftCount = BOSS_WORKING_SIZE;
            return TRUE;
        }
    }

    if (info.lockStarterAce)
    {
        // Rival / champion: slots 0-2 are the three starters (type-advantage pick).
        acePick = RivalStarterAceSlot(trainerId);
        if (acePick >= BOSS_RIVAL_ACE_COUNT || !AceFamilyIsLegal(pool, acePick))
            acePick = aceIndices[0];
        WriteAceSlot(pool, acePick, BOSS_ACE_SLOT_A, aceLevel, outSpecies, outLevels, outAceRefs, outIsAce);
        sDraftKind = BOSS_DRAFT_SINGLE_ACE;
        sDraftCount = BOSS_ACE_SLOT_A + 1;
        return TRUE;
    }

    if (leaderId == BOSS_ROSTER_WALLY || aceCount < 2)
    {
        ShuffleIndices(aceIndices, aceCount, mode);
        WriteAceSlot(pool, aceIndices[0], BOSS_ACE_SLOT_A, aceLevel, outSpecies, outLevels, outAceRefs, outIsAce);
        sDraftKind = BOSS_DRAFT_SINGLE_ACE;
        sDraftCount = BOSS_ACE_SLOT_A + 1;
        return TRUE;
    }

    ShuffleIndices(aceIndices, aceCount, mode);
    WriteAceSlot(pool, aceIndices[0], BOSS_ACE_SLOT_A, aceLevel, outSpecies, outLevels, outAceRefs, outIsAce);
    WriteAceSlot(pool, aceIndices[1], BOSS_ACE_SLOT_B, aceLevel, outSpecies, outLevels, outAceRefs, outIsAce);
    sDraftKind = BOSS_DRAFT_NORMAL;
    sDraftCount = BOSS_WORKING_SIZE;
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
    case BOSS_ROSTER_CHAMPION_KANTO: rivalStarter.pool = &gRivalKantoBossPool; *info = rivalStarter; return TRUE;
    default: return FALSE;
    }
}


static inline u8 GetRandomAvailableMon(u8 availableMask, u8 mode) {
    u8 count = 0;
    u8 availableIndices[8];
    
    // Check which bits are still 1 (meaning the mon is available)
    for (u8 i = 0; i < 8; i++) {
        if ((availableMask >> i) & 1) {
            availableIndices[count] = i;
            count++;
        }
    }
    
    // Roll against the remaining available options using our custom RNG hook
    u16 roll = GetBossRoll(mode, count);
    return availableIndices[roll];
}

// External hook to Emerald's type effectiveness calculator
// (Check your expansion's exact function name, often found in battle_ai_switch_items.c or battle_util.c)
extern u8 TypeCalc(u16 move, u8 attackerSpecies, u8 defenderSpecies);

// - KKKK14 - Counterpick ---
static inline u8 GetBestBossMonCounter(struct Pokemon *playerMon, struct Pokemon *tempBossPool, u8 availableMask, u8 mode) {
    u8 bestIdx = 0xFF;
    uq4_12_t bestScore = UQ_4_12(0.0);
    u8 fallbackIdx = 0xFF;
    
    u16 playerSpecies = GetMonData(playerMon, MON_DATA_SPECIES);
    if (playerSpecies == SPECIES_NONE || GetMonData(playerMon, MON_DATA_IS_EGG)) {
        return GetRandomAvailableMon(availableMask, mode);
    }

    u8 playerType1 = GetSpeciesType(playerSpecies, 0);
    u8 playerType2 = GetSpeciesType(playerSpecies, 1);

    for (u8 i = 0; i < 8; i++) {
        if (!((availableMask >> i) & 1)) continue;

        if (fallbackIdx == 0xFF) fallbackIdx = i;

        uq4_12_t currentScore = UQ_4_12(0.0);

        // Check the Boss Mon's 4 moves against the player's types
        for (u8 m = 0; m < 4; m++) {
            u16 move = GetMonData(&tempBossPool[i], MON_DATA_MOVE1 + m);
            if (move != MOVE_NONE) {
                u8 moveType = gMovesInfo[move].type;

                // Multiply effectiveness across both defender types
                uq4_12_t mult1 = gTypeEffectivenessTable[moveType][playerType1];
                uq4_12_t mult2 = (playerType1 != playerType2) ? gTypeEffectivenessTable[moveType][playerType2] : UQ_4_12(1.0);
                
                uq4_12_t effectiveness = (mult1 * mult2) / UQ_4_12(1.0);

                if (effectiveness > currentScore) {
                    currentScore = effectiveness;
                }
            }
        }

        if (currentScore > bestScore) {
            bestScore = currentScore;
            bestIdx = i;
        }
    }

    if (bestIdx != 0xFF) {
        return bestIdx;
    }
    
    return fallbackIdx;
}


static bool8 IsRoute103Rival(u16 trainerId)
{
    switch (trainerId)
    {
    case TRAINER_BRENDAN_ROUTE_103_TREECKO:
    case TRAINER_BRENDAN_ROUTE_103_TORCHIC:
    case TRAINER_BRENDAN_ROUTE_103_MUDKIP:
    case TRAINER_MAY_ROUTE_103_TREECKO:
    case TRAINER_MAY_ROUTE_103_TORCHIC:
    case TRAINER_MAY_ROUTE_103_MUDKIP:
    case TRAINER_RIVAL_OAKS_LAB_SQUIRTLE:
    case TRAINER_RIVAL_OAKS_LAB_BULBASAUR:
    case TRAINER_RIVAL_OAKS_LAB_CHARMANDER:
        return TRUE;
    default:
        return FALSE;
    }
}

static void CapRoute103RivalLevels(struct Pokemon *pool, u8 poolSize)
{
    u8 playerAvg;
    u8 cap;
    u8 diffLevel = gSaveBlock2Ptr->diffLevel;
    u8 i;

    if (diffLevel == 0)
        return;

    playerAvg = GetPlayerEffectiveAverage();
    if (diffLevel >= 4) // Experienced, Veteran, Expert
        cap = playerAvg;
    else // Rookie, Novice, Average
        cap = (playerAvg > 1) ? playerAvg - 1 : 1;

    for (i = 0; i < poolSize; i++)
    {
        u8 level;
        u16 species;
        u32 newExp;
        u16 maxHP;

        if (GetMonData(&pool[i], MON_DATA_SPECIES) == SPECIES_NONE
         || GetMonData(&pool[i], MON_DATA_IS_EGG))
            continue;

        level = GetMonData(&pool[i], MON_DATA_LEVEL);
        if (level <= cap)
            continue;

        SetMonData(&pool[i], MON_DATA_LEVEL, &cap);
        species = GetMonData(&pool[i], MON_DATA_SPECIES);
        newExp = gExperienceTables[gSpeciesInfo[species].growthRate][cap];
        SetMonData(&pool[i], MON_DATA_EXP, &newExp);
        CalculateMonStats(&pool[i]);
        maxHP = GetMonData(&pool[i], MON_DATA_MAX_HP);
        SetMonData(&pool[i], MON_DATA_HP, &maxHP);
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
    u8 fillerMask = 0x3F;
    u8 reserved;
    u8 fillerSlots;

    if (!GetBossRosterInfo(leaderId, &info))
        return FALSE;
    if (!DraftBossWorkingPool(leaderId, trainerId, species, levels, aceRefs, isAce))
        return FALSE;

    for (i = 0; i < sDraftCount; i++)
    {
        u8 nature = NatureBoostingHighestLoweringLowest(species[i]);
        u32 personality = RollBossPersonalityForNature(nature);

        CreateMon(&tempBossPool[i], species[i], levels[i], personality, OTID_STRUCT_PLAYER_ID);
        ApplyBossAutoEVs(&tempBossPool[i]);
        ApplyBossIVs(&tempBossPool[i]);
        sWorkingAces[i] = aceRefs[i];
        sWorkingIsAce[i] = isAce[i];
    }

    ApplyDynamicBossScaling(tempBossPool, sDraftCount);
    if (IsRoute103Rival(trainerId))
        CapRoute103RivalLevels(tempBossPool, sDraftCount);

    for (i = 0; i < sDraftCount; i++)
    {
        u8 scaledLevel = GetMonData(&tempBossPool[i], MON_DATA_LEVEL);

        ApplyBossStageOrEvolution(&tempBossPool[i], aceRefs[i], isAce[i], scaledLevel);
        if (isAce[i] && aceRefs[i] != NULL)
            ApplyAceBandLoadout(&tempBossPool[i], aceRefs[i], scaledLevel);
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

    reserved = (sDraftKind == BOSS_DRAFT_ACE_PAIR && partySize >= 2) ? 2 : 1;
    if (reserved > partySize)
        reserved = partySize;
    fillerSlots = partySize - reserved;

    for (i = 0; i < fillerSlots; i++)
    {
        u8 selectedIdx;
        u16 aiRoll = GetBossRoll(mode, 1024);
        struct Pokemon *playerMon = &gParties[B_TRAINER_PLAYER][i];

        if (fillerMask == 0)
            break;
        if (aiRoll > threshold)
            selectedIdx = GetRandomAvailableMon(fillerMask, mode);
        else
            selectedIdx = GetBestBossMonCounter(playerMon, tempBossPool, fillerMask, mode);

        enemyParty[i] = tempBossPool[selectedIdx];
        fillerMask &= ~(1u << selectedIdx);
    }

    if (sDraftKind == BOSS_DRAFT_ACE_PAIR && reserved == 2)
    {
        enemyParty[partySize - 2] = tempBossPool[BOSS_ACE_SLOT_A];
        enemyParty[partySize - 1] = tempBossPool[BOSS_ACE_SLOT_B];
    }
    else if (sDraftKind == BOSS_DRAFT_NORMAL)
    {
        u8 aceMask = (1u << BOSS_ACE_SLOT_A) | (1u << BOSS_ACE_SLOT_B);
        struct Pokemon *playerMon = &gParties[B_TRAINER_PLAYER][partySize - 1];
        u8 selectedIdx = GetBestBossMonCounter(playerMon, tempBossPool, aceMask, mode);

        enemyParty[partySize - 1] = tempBossPool[selectedIdx];
    }
    else
    {
        enemyParty[partySize - 1] = tempBossPool[BOSS_ACE_SLOT_A];
    }

    for (i = partySize; i < PARTY_SIZE; i++)
        ZeroMonData(&enemyParty[i]);

    ApplyBossPartyGimmicks(enemyParty, partySize);
    return TRUE;
}

static EWRAM_DATA struct Pokemon sBossRosterFullParty[PARTY_SIZE] = {0};
static EWRAM_DATA u8 sBossRosterFullPartyCount = 0;
static EWRAM_DATA bool8 sBossRosterTrimArmed = FALSE;
static EWRAM_DATA bool8 sBossRosterPartyTrimmed = FALSE;

void Special_ArmBossRosterBattle(void)
{
    sBossRosterTrimArmed = TRUE;
}

// Called when the battle is actually starting. The chosen Pokémon stay in
// front. Everyone else is stored and removed so they cannot be sent out.
void TryTrimPlayerPartyForBossRoster(void)
{
    u8 keep;
    u8 i;

    if (!sBossRosterTrimArmed)
        return;

    sBossRosterTrimArmed = FALSE;
    keep = gSpecialVar_0x8005;
    if (keep == 0 || keep >= PARTY_SIZE)
        return;

    CalculatePlayerPartyCount();
    if (gPartiesCount[B_TRAINER_PLAYER] <= keep)
        return;

    for (i = 0; i < PARTY_SIZE; i++)
        CopyMon(&sBossRosterFullParty[i], &gParties[B_TRAINER_PLAYER][i], sizeof(struct Pokemon));

    sBossRosterFullPartyCount = gPartiesCount[B_TRAINER_PLAYER];

    for (i = keep; i < PARTY_SIZE; i++)
        ZeroMonData(&gParties[B_TRAINER_PLAYER][i]);

    CalculatePlayerPartyCount();
    sBossRosterPartyTrimmed = TRUE;
}

// True while the chosen battle team is the only party in play. The bench
// is restored at the end, so this has to be read before that restore.
bool8 BossRosterBattleLimitedTheParty(void)
{
    return sBossRosterPartyTrimmed;
}

// Puts the benched Pokémon back. The ones that fought keep their battle
// results: HP, status, experience, and any evolution.
void RestorePartyAfterBossRosterBattle(void)
{
    u8 fought;
    u8 i;

    sBossRosterTrimArmed = FALSE;
    if (!sBossRosterPartyTrimmed)
        return;

    fought = gPartiesCount[B_TRAINER_PLAYER];
    if (fought > PARTY_SIZE)
        fought = PARTY_SIZE;

    for (i = 0; i < fought; i++)
        CopyMon(&sBossRosterFullParty[i], &gParties[B_TRAINER_PLAYER][i], sizeof(struct Pokemon));

    for (i = 0; i < PARTY_SIZE; i++)
        CopyMon(&gParties[B_TRAINER_PLAYER][i], &sBossRosterFullParty[i], sizeof(struct Pokemon));

    gPartiesCount[B_TRAINER_PLAYER] = sBossRosterFullPartyCount;
    CalculatePlayerPartyCount();
    sBossRosterPartyTrimmed = FALSE;
}


#include "data/boss_rosters.h"
