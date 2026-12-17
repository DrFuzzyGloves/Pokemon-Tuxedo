#include "global.h"
#include "pokemon.h"
#include "global.h"
#include "random.h"
#include "constants/species.h"
#include "constants/items.h"
#include "constants/moves.h"
#include "constants/abilities.h"
#include "battle_main.h"
#include "battle_setup.h"
#include "battle.h"
#include "constants/battle.h"
#include "data.h"                   // Grants access to gSpeciesInfo
#include "boss_roster.h"            // Access to data
#include "event_data.h"

extern u8 GetPlayerEffectiveAverage(void);
static inline u8 GetBestBossMonCounter(struct Pokemon *playerMon, struct Pokemon *tempBossPool, u8 availableMask, u8 mode);


// Define which stat is increased (1) and decreased (2), or none (0)
#define STAT_NONE 0
#define STAT_ATK  1
#define STAT_DEF  2
#define STAT_SPEED 3
#define STAT_SPATK 4
#define STAT_SPDEF 5

const struct BossMonEntry *sSelectedBossEntries[6];

// - KKKK21 - Boss level band
// - HHHH7 - Level Scaling - Boss band around the player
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
    u8 lowerPercents[7] = {0, 15, 15, 15, 15, 15, 15};
    u8 upperPercents[7] = {0, 15, 15, 15, 15, 15, 15};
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
u8 GetBestBossMoveIndex(u8 aiBattler, u8 targetBattler)
{
    // 1. Get the direct pointer to the Boss's active Pokemon
    struct Pokemon *aiMon = &gParties[B_TRAINER_OPPONENT_A][gBattlerPartyIndexes[aiBattler]];

    u8 bestMoveSlot = 0;
    uq4_12_t maxEffectiveness = 0;

    // Loop through the boss's 4 move slots (u8 i declared here)
    for (u8 i = 0; i < 4; i++)
    {
        u16 move = GetMonData(aiMon, MON_DATA_MOVE1 + i);
        
        if (move == MOVE_NONE)
            continue;
            
        // Modern expansion status move check
        if (gMovesInfo[move].category == DAMAGE_CATEGORY_STATUS)
            continue;

        // Declare ctx FIRST before setting its members
        struct DamageContext ctx = {0};
        ctx.battlerAtk = aiBattler;
        ctx.battlerDef = targetBattler;
        ctx.move = move;
        ctx.moveType = CheckDynamicMoveType(aiMon, move, aiBattler, MON_IN_BATTLE);
        ctx.updateFlags = FALSE;
        ctx.abilities[aiBattler] = GetBattlerAbility(aiBattler);
        ctx.abilities[targetBattler] = GetBattlerAbility(targetBattler);
        ctx.holdEffects[aiBattler] = GetBattlerHoldEffect(aiBattler);
        ctx.holdEffects[targetBattler] = GetBattlerHoldEffect(targetBattler);

        uq4_12_t effectiveness = CalcTypeEffectivenessMultiplier(&ctx);

        // Track the move with the highest type multiplier
        if (effectiveness > maxEffectiveness)
        {
            maxEffectiveness = effectiveness;
            bestMoveSlot = i;
        }
    }

    return bestMoveSlot;
}

// 2. FORWARD DECLARATIONS
// This warns the compiler that this function is coming up later, allowing DraftBossSubPool to use it.
struct BossRosterInfo {
    const struct BossRosterPool *pool;
    u8 category;
    u8 fillerCount;
    u8 aceCount;
    bool8 lockStarterAce;
};

static bool8 GetBossRosterInfo(u8 leaderId, struct BossRosterInfo *info);
static bool8 BossPoolHasAllSpecies(const struct BossRosterPool *pool);

// Maps Vanilla Trainer IDs to your Custom Boss IDs
// - KKKK13 - Which trainer uses which pool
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

// - KKKK7 - EV allocation ---
// Decodes the two 3-bit EV slots (each representing a 252 block or split) and applies the remainder rule.
static inline void ApplyBossEVs(struct Pokemon *mon, u32 coreData) {
    u8 ev1 = (coreData >> 26) & 0x07;
    u8 ev2 = (coreData >> 29) & 0x07;
    
    u16 evs[6] = {0, 0, 0, 0, 0, 0}; // HP, Atk, Def, SpAtk, SpDef, Spe

    // Helper lambda/logic to apply a 252 block or split based on a 3-bit value
    u8 slots[2] = {ev1, ev2};
    for (u8 i = 0; i < 2; i++) {
        u8 val = slots[i];
        if (val <= 5) {
            evs[val] += 252; // Single stat gets 252 (or accumulates if doubled, though rare)
        } else if (val == 6) {
            evs[1] += 126; // Offensive Split (Atk)
            evs[3] += 126; // Offensive Split (SpAtk)
        } else if (val == 7) {
            evs[2] += 126; // Defensive Split (Def)
            evs[4] += 126; // Defensive Split (SpDef)
        }
    }

    // Apply remainder rule for the 4 leftover points if total allocated < 508/511
    // "put 4 in hp unless hp has 252, then do speed unless it has 252, then do def"
    if (evs[0] < 252) {
        evs[0] += 4;
    } else if (evs[5] < 252) {
        evs[5] += 4;
    } else {
        evs[2] += 4; // Def fallback
    }

    SetMonData(mon, MON_DATA_HP_EV, &evs[0]);
    SetMonData(mon, MON_DATA_ATK_EV, &evs[1]);
    SetMonData(mon, MON_DATA_DEF_EV, &evs[2]);
    SetMonData(mon, MON_DATA_SPATK_EV, &evs[3]);
    SetMonData(mon, MON_DATA_SPDEF_EV, &evs[4]);
    SetMonData(mon, MON_DATA_SPEED_EV, &evs[5]);
}

// - KKKK8 - IV allocation ---
static inline void ApplyBossIVs(struct Pokemon *mon) {
    // Grab the difficulty level from saveblock2. 
    // (Adjust 'gSaveBlock2Ptr->diffLevel' to match your actual struct/variable name)
    u8 diffLevel = gSaveBlock2Ptr->diffLevel;
    
    // Safety check just in case the value gets corrupted or goes out of bounds
    if (diffLevel > 6) {
        diffLevel = 6;
    }

    // Formula: 1 + 5 * diffLevel
    u8 ivVal = 1 + (5 * diffLevel);

    SetMonData(mon, MON_DATA_HP_IV, &ivVal);
    SetMonData(mon, MON_DATA_ATK_IV, &ivVal);
    SetMonData(mon, MON_DATA_DEF_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPATK_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPDEF_IV, &ivVal);
    SetMonData(mon, MON_DATA_SPEED_IV, &ivVal);
}

// - KKKK9 - Nature and ability ---
// Personality is part of the encryption key. It has to be chosen before CreateMon.
// Changing it afterwards makes the checksum fail, and the Pokémon becomes a Bad Egg.
static inline u32 RollBossPersonality(u32 coreData)
{
    u8 targetNature = (coreData >> 18) & 0x1F;
    u32 personality;

    do {
        personality = (Random() << 16) | Random();
    } while ((personality % NUM_NATURES) != targetNature);

    return personality;
}

static inline void ApplyBossAbility(struct Pokemon *mon, u32 coreData)
{
    // 0 = Ability 1, 1 = Ability 2, 2 = Hidden Ability
    u8 abilitySlot = (coreData >> 23) & 0x07;
    SetMonData(mon, MON_DATA_ABILITY_NUM, &abilitySlot);
}

// - KKKK10 - Move allocation ---
// The low set is levels 1-20, mid is 21-35, and high is 36+.
// A held item is part of the same choice, and the low set leaves the hand empty.
static inline void ApplyBossMoves(struct Pokemon *mon, const struct BossMonEntry *entry, u8 level) {
    u64 packedMoves;
    u16 item;

    if (level <= 20) {
        packedMoves = entry->moveSetLow;
    } else if (level <= 35) {
        packedMoves = entry->moveSetMid;
    } else {
        packedMoves = entry->moveSetHigh;
    }

    // Each move is the move id itself, 16 bits, low move in the low bits.
    SetMonMoveSlot(mon, (u16)(packedMoves & 0xFFFF), 0);
    SetMonMoveSlot(mon, (u16)((packedMoves >> 16) & 0xFFFF), 1);
    SetMonMoveSlot(mon, (u16)((packedMoves >> 32) & 0xFFFF), 2);
    SetMonMoveSlot(mon, (u16)((packedMoves >> 48) & 0xFFFF), 3);

    // Low leaves the hand empty. Mid and high take the roster item.
    // This runs after evolution, so a failed evolve can still keep an Everstone on the low set.
    if (level > 20) {
        item = entry->heldItem;
        SetMonData(mon, MON_DATA_HELD_ITEM, &item);
    }
}

// - KKKK11 - Seeded roll ---
static u32 sBossSeed = 0;

// Initializes the seed based on Trainer ID and Leader ID
static inline void InitBossSeed(u32 trainerId, u8 leaderId) {
    // XORing the trainer ID with a shifted leader ID to ensure each gym is uniquely seeded per player
    sBossSeed = trainerId ^ (leaderId * 0x1A2B3C); 
}

// Rolls a number. If mode is 1 (Seeded), it uses the local LCG. If 2 (Dynamic), it uses Emerald's Random().
static inline u16 GetBossRoll(u8 mode, u16 max) {
    if (mode == 1) { // Seeded
        // Standard LCG algorithm (Linear Congruential Generator)
        sBossSeed = (sBossSeed * 1103515245) + 12345;
        return ((sBossSeed >> 16) & 0xFFFF) % max;
    } else { // Dynamic
        return Random() % max;
    }
}

// Same roll order the gym draft has always used, so seeded gyms do not change.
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

// Ace rows on the shared rival sheet: 0 Treecko, 1 Torchic, 2 Mudkip.
// The trainer id is named for the player's starter. The rival picked the
// one with the advantage: Torchic, Mudkip, then Treecko. Those are ace slots 1, 2, and 0.
//
// Kanto / FRLG: suffix names the rival's starter. Ace rows are
// 0 Bulbasaur, 1 Charmander, 2 Squirtle.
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

    // Kanto rival / champion — suffix is the rival's starter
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

// - KKKK12 - Draft, including the rival ace rule ---
// Leaders draft 6 fillers and 2 aces. The rival category drafts 5 fillers
// and 1 ace, so the working pool is always 6 and always contains that ace.
// Brendan and May lock that ace to the starter they chose, which beats the player's.
// Returns FALSE when the stock party should be used instead.
bool8 DraftBossSubPool(u8 leaderId, u16 trainerId, struct BossMonEntry *draftedPool) {
    struct BossRosterInfo info;
    const struct BossRosterPool *masterPool;
    u8 mode = gSaveBlock2Ptr->diffBossRosters;
    u8 i;

    if (mode == 0)
        return FALSE;

    if (!GetBossRosterInfo(leaderId, &info))
        return FALSE;

    masterPool = info.pool;

    // A blank template still has SPECIES_NONE in every slot. Keep the
    // stock team until every species line has been filled in.
    if (masterPool == NULL || !BossPoolHasAllSpecies(masterPool))
        return FALSE;

    if (mode == 1) {
        u32 tId = (gSaveBlock2Ptr->playerTrainerId[0]) |
                  (gSaveBlock2Ptr->playerTrainerId[1] << 8) |
                  (gSaveBlock2Ptr->playerTrainerId[2] << 16) |
                  (gSaveBlock2Ptr->playerTrainerId[3] << 24);
        InitBossSeed(tId, leaderId);
    }

    if (info.category == BOSS_CATEGORY_RIVAL)
    {
        u8 fillerIndices[15];
        u8 aceIndices[4];
        u8 takeFillers = 5;

        for (i = 0; i < info.fillerCount; i++)
            fillerIndices[i] = i;
        for (i = 0; i < info.aceCount; i++)
            aceIndices[i] = info.fillerCount + i;

        ShuffleIndices(fillerIndices, info.fillerCount, mode);

        for (i = 0; i < takeFillers; i++)
            draftedPool[i] = masterPool->pool[fillerIndices[i]];

        if (info.lockStarterAce)
        {
            u8 acePick = RivalStarterAceSlot(trainerId);
            if (acePick >= info.aceCount)
                acePick = 0;
            draftedPool[5] = masterPool->pool[info.fillerCount + acePick];
        }
        else
        {
            ShuffleIndices(aceIndices, info.aceCount, mode);
            draftedPool[5] = masterPool->pool[aceIndices[0]];
        }
        return TRUE;
    }

    {
        u8 fillerIndices[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
        u8 aceIndices[4] = {12, 13, 14, 15};

        ShuffleIndices(fillerIndices, 12, mode);
        ShuffleIndices(aceIndices, 4, mode);

        for (i = 0; i < 6; i++)
            draftedPool[i] = masterPool->pool[fillerIndices[i]];
        for (i = 0; i < 2; i++)
            draftedPool[6 + i] = masterPool->pool[aceIndices[i]];
    }

    return TRUE;
}

static bool8 BossPoolHasAllSpecies(const struct BossRosterPool *pool)
{
    u8 i;

    for (i = 0; i < 16; i++)
    {
        if ((pool->pool[i].coreData & 0x7FF) == SPECIES_NONE)
            return FALSE;
    }

    return TRUE;
}

// - KKKK13 - Which trainer uses which pool ---
// Leaders keep 12 fillers and 4 aces. Brendan and May keep 13 fillers and
// the three starter aces. Wally keeps 15 fillers and Ralts. Team bosses
// keep 12 fillers and 4 aces, and one of those aces is drafted.
static bool8 GetBossRosterInfo(u8 leaderId, struct BossRosterInfo *info)
{
    struct BossRosterInfo leader = {NULL, BOSS_CATEGORY_LEADER, 12, 4, FALSE};
    struct BossRosterInfo rivalOne = {NULL, BOSS_CATEGORY_RIVAL, 15, 1, FALSE};
    struct BossRosterInfo rivalStarter = {NULL, BOSS_CATEGORY_RIVAL, 13, 3, TRUE};
    struct BossRosterInfo team = {NULL, BOSS_CATEGORY_RIVAL, 12, 4, FALSE};

    switch (leaderId) {
        case BOSS_ROSTER_ROXANNE:        leader.pool = &gRoxanneBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_BRAWLY:         leader.pool = &gBrawlyBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_WATTSON:        leader.pool = &gWattsonBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_FLANNERY:       leader.pool = &gFlanneryBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_NORMAN:         leader.pool = &gNormanBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_WINONA:         leader.pool = &gWinonaBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_TATE_AND_LIZA:  leader.pool = &gTateAndLizaBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_JUAN:           leader.pool = &gJuanBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_SIDNEY:         leader.pool = &gSidneyBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_PHOEBE:         leader.pool = &gPhoebeBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_GLACIA:         leader.pool = &gGlaciaBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_DRAKE:          leader.pool = &gDrakeBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_WALLACE:        leader.pool = &gWallaceBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_RIVAL:          rivalStarter.pool = &gRivalBossPool; *info = rivalStarter; return TRUE;
        case BOSS_ROSTER_WALLY:          rivalOne.pool = &gWallyBossPool; *info = rivalOne; return TRUE;
        case BOSS_ROSTER_ARCHIE:         team.pool = &gArchieBossPool; *info = team; return TRUE;
        case BOSS_ROSTER_MAXIE:          team.pool = &gMaxieBossPool; *info = team; return TRUE;
        case BOSS_ROSTER_MATT:           team.pool = &gMattBossPool; *info = team; return TRUE;
        case BOSS_ROSTER_SHELLY:         team.pool = &gShellyBossPool; *info = team; return TRUE;
        case BOSS_ROSTER_TABITHA:        team.pool = &gTabithaBossPool; *info = team; return TRUE;
        case BOSS_ROSTER_STEVEN:         team.pool = &gStevenBossPool; *info = team; return TRUE;
        case BOSS_ROSTER_BROCK:          leader.pool = &gBrockBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_MISTY:          leader.pool = &gMistyBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_LT_SURGE:       leader.pool = &gLtSurgeBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_ERIKA:          leader.pool = &gErikaBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_KOGA:           leader.pool = &gKogaBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_SABRINA:        leader.pool = &gSabrinaBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_BLAINE:         leader.pool = &gBlaineBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_GIOVANNI:       team.pool = &gGiovanniBossPool; *info = team; return TRUE;
        case BOSS_ROSTER_LORELEI:        leader.pool = &gLoreleiBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_BRUNO_KANTO:    leader.pool = &gBrunoKantoBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_AGATHA:         leader.pool = &gAgathaBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_LANCE_KANTO:    leader.pool = &gLanceKantoBossPool; *info = leader; return TRUE;
        case BOSS_ROSTER_RIVAL_KANTO:    rivalStarter.pool = &gRivalKantoBossPool; *info = rivalStarter; return TRUE;
        case BOSS_ROSTER_CHAMPION_KANTO: rivalStarter.pool = &gChampionKantoBossPool; *info = rivalStarter; return TRUE;
        default: return FALSE;
    }
}

// Placeholder for your Level Scaling function (from your H module)
extern u8 GetScaledBossLevel(u8 baseLevel);

// Helper function to pick a random available Pokemon from the bitmask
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

// First rival on Route 103 / Oak's Lab: keep levels at or under the player's band.
// Experienced–Expert: player average. Rookie–Average: player average − 1.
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

// - KKKK15 - Party builder ---
bool8 BuildDynamicBossParty(u8 leaderId, u8 bossType, u16 trainerId, struct Pokemon *enemyParty) {
    struct BossRosterInfo info;
    struct BossMonEntry draftedPool[8];
    struct Pokemon tempBossPool[8];
    u8 mode = gSaveBlock2Ptr->diffBossRosters;
    u8 draftCount;
    u8 partySize;
    u8 i;
    u16 diffAI = gSaveBlock2Ptr->diffAI;
    u16 threshold = 250 + (75 * diffAI);

    if (!GetBossRosterInfo(leaderId, &info))
        return FALSE;

    if (!DraftBossSubPool(leaderId, trainerId, draftedPool))
        return FALSE;

    draftCount = (info.category == BOSS_CATEGORY_RIVAL) ? 6 : 8;

    for (i = 0; i < draftCount; i++) {
        u16 species = (draftedPool[i].coreData) & 0x7FF;
        u8 baseLevel = (draftedPool[i].coreData >> 11) & 0x7F;
        u32 personality = RollBossPersonality(draftedPool[i].coreData);

        CreateMon(&tempBossPool[i], species, baseLevel, personality, OTID_STRUCT_PLAYER_ID);
        ApplyBossAbility(&tempBossPool[i], draftedPool[i].coreData);
        ApplyBossEVs(&tempBossPool[i], draftedPool[i].coreData);
        ApplyBossIVs(&tempBossPool[i]);
    }

    ApplyDynamicBossScaling(tempBossPool, draftCount);
    if (IsRoute103Rival(trainerId))
        CapRoute103RivalLevels(tempBossPool, draftCount);

    for (i = 0; i < draftCount; i++) {
        u8 scaledLevel;

        ApplyDynamicEvolution(&tempBossPool[i], EVO_ZERO_LEVEL_BOSS);
        scaledLevel = GetMonData(&tempBossPool[i], MON_DATA_LEVEL);
        ApplyBossMoves(&tempBossPool[i], &draftedPool[i], scaledLevel);
        CalculateMonStats(&tempBossPool[i]);
    }

    if (info.category == BOSS_CATEGORY_RIVAL)
    {
        // The working pool is 6 and slot 5 is the ace. The sent team matches
        // however many Pokémon the player actually has. The last slot forces
        // the ace if the counterpick has not already chosen it.
        u8 availableMask = 0x3F;
        u8 aceSlot = 5;
        bool8 aceChosen = FALSE;

        partySize = CalculatePlayerPartyCount();
        if (partySize < 1)
            partySize = 1;
        if (partySize > 6)
            partySize = 6;

        for (i = 0; i < partySize; i++) {
            u8 selectedIdx;

            if (i == partySize - 1 && !aceChosen)
            {
                selectedIdx = aceSlot;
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

            if (selectedIdx == aceSlot)
                aceChosen = TRUE;

            enemyParty[i] = tempBossPool[selectedIdx];
            availableMask &= ~(1u << selectedIdx);
        }
    }
    else
    {
        u8 availableMask = 0xFF;

        partySize = CalculatePlayerPartyCount();
        if (gSpecialVar_0x8005 >= 1 && gSpecialVar_0x8005 < partySize)
            partySize = gSpecialVar_0x8005;
        if (bossType == BOSS_TYPE_CHAMPION)
            partySize = 6;
        else if (partySize > PARTY_SIZE)
            partySize = PARTY_SIZE;

        for (i = 0; i < partySize; i++) {
            u16 aiRoll = GetBossRoll(mode, 1024);
            struct Pokemon *playerMon = &gParties[B_TRAINER_PLAYER][i];
            u8 selectedIdx;

            if (aiRoll > threshold)
                selectedIdx = GetRandomAvailableMon(availableMask, mode);
            else
                selectedIdx = GetBestBossMonCounter(playerMon, tempBossPool, availableMask, mode);

            enemyParty[i] = tempBossPool[selectedIdx];
            availableMask &= ~(1u << selectedIdx);

            if (bossType != BOSS_TYPE_CHAMPION && selectedIdx >= 6)
                availableMask &= 0x3F;
        }
    }

    for (i = partySize; i < PARTY_SIZE; i++)
        ZeroMonData(&enemyParty[i]);

    return TRUE;
}

// The selection screen reorders the party, but the battle still uses every
// Pokémon in it. These hold the benched Pokémon until the battle is over.
// - KKKK16 - Player party trim
static EWRAM_DATA struct Pokemon sBossRosterFullParty[PARTY_SIZE] = {0};
static EWRAM_DATA u8 sBossRosterFullPartyCount = 0;
static EWRAM_DATA bool8 sBossRosterTrimArmed = FALSE;
static EWRAM_DATA bool8 sBossRosterPartyTrimmed = FALSE;

// Called from the script once the player has confirmed a team.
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

  //=====================//
 // Reference Table     //
//=====================// 
/*
    HARDY      // 0    +Atk   / -Atk   (Neutral)
    LONELY     // 1    +Atk   / -Def
    BRAVE      // 2    +Atk   / -Speed
    ADAMANT    // 3    +Atk   / -SpAtk
    NAUGHTY    // 4    +Atk   / -SpDef
    
    BOLD       // 5    +Def   / -Atk
    DOCILE     // 6    +Def   / -Def   (Neutral)
    RELAXED    // 7    +Def   / -Speed
    IMPISH     // 8    +Def   / -SpAtk
    LAX        // 9    +Def   / -SpDef

    TIMID      // 10   +Speed / -Atk
    HASTY      // 11   +Speed / -Def
    SERIOUS    // 12   +Speed / -Speed (Neutral)
    JOLLY      // 13   +Speed / -SpAtk
    NAIVE      // 14   +Speed / -SpDef

    MODEST     // 15   +SpAtk / -Atk
    MILD       // 16   +SpAtk / -Def
    QUIET      // 17   +SpAtk / -Speed
    BASHFUL    // 18   +SpAtk / -SpAtk (Neutral)
    RASH       // 19   +SpAtk / -SpDef

    CALM       // 20   +SpDef / -Atk
    GENTLE     // 21   +SpDef / -Def
    SASSY      // 22   +SpDef / -Speed
    CAREFUL    // 23   +SpDef / -SpAtk
    QUIRKY     // 24   +SpDef / -SpDef (Neutral)

    evs: 
    HP------0
    Atk-----1
    Def-----2
    SpAtk---3
    SpDef---4
    Spe-----5
    OSplit--6
    DSplit--7

    moves: PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_DEFENSE_CURL, MOVE_ROCK_THROW, MOVE_ROCK_TOMB)
    item:  .heldItem = ITEM_ORAN_BERRY
           Given only with the mid and high sets (level 21+). Low leaves the hand empty.
           ITEM_NONE until a real item is filled in.
*/

  // ======================================================//
 // - KKKK23 - Boss Battles - GYM LEADER: ROXANNE          //
// ======================================================//
const struct BossRosterPool gRoxanneBossPool = {
    .pool = {
        // Sheet lineup. Levels stay 12 for the standard pool and 15 for the aces.
        // Move bands are the engine's: level <= 20, <= 35, otherwise the high set.
        // 1. Roggenrola -> Boldore (Lv 25) -> Gigalith (Lv 36+ trade stand-in). Sturdy is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROGGENROLA,
                12, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_CUSTAP_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_ROCK_THROW, MOVE_SANDSTORM, MOVE_STEALTH_ROCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_BLAST, MOVE_BULLDOZE, MOVE_IRON_DEFENSE, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_EXPLOSION, MOVE_STEALTH_ROCK)
        },
        // 2. Rhyhorn -> Rhydon (Lv 42) -> Rhyperior. Solid Rock is Rhyperior slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RHYHORN,
                12, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HORN_ATTACK, MOVE_ROCK_THROW, MOVE_STOMP, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_BLAST, MOVE_DRILL_RUN, MOVE_MEGAHORN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_MEGAHORN, MOVE_ICE_PUNCH)
        },
        // 3. Omanyte -> Omastar (Lv 40). Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_OMANYTE,
                12, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_ROLLOUT, MOVE_BITE, MOVE_ANCIENT_POWER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ANCIENT_POWER, MOVE_ICE_BEAM, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_EARTH_POWER, MOVE_SHELL_SMASH)
        },
        // 4. Kabuto -> Kabutops (Lv 40). Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KABUTO,
                12, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_AQUA_JET, MOVE_ROCK_THROW, MOVE_MUD_SHOT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ROCK_SLIDE, MOVE_LEECH_LIFE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_STONE_EDGE, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE)
        },
        // 5. Cranidos -> Rampardos (Lv 30). Mold Breaker is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CRANIDOS,
                12, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HEADBUTT, MOVE_ROCK_TOMB, MOVE_LEER, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_ZEN_HEADBUTT, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_FIRE_PUNCH)
        },
        // 6. Anorith -> Armaldo (Lv 40). Swift Swim is hidden slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ANORITH,
                12, // Level
                3, // Nature
                2, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_BUG_BITE, MOVE_ROCK_TOMB, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_X_SCISSOR, MOVE_AQUA_JET, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_X_SCISSOR, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE)
        },
        // 7. Cranidos -> Rampardos (Lv 30). Sheer Force is hidden slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CRANIDOS,
                12, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HEADBUTT, MOVE_PURSUIT, MOVE_ROCK_TOMB, MOVE_ZEN_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_ZEN_HEADBUTT, MOVE_CRUNCH, MOVE_BULLDOZE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_FIRE_PUNCH, MOVE_DRAGON_DANCE)
        },
        // 8. Roggenrola -> Boldore (Lv 25) -> Gigalith. Sand Stream is Gigalith slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROGGENROLA,
                12, // Level
                23, // Nature
                1, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_ROCK_BLAST, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_BULLDOZE, MOVE_STEALTH_ROCK, MOVE_EXPLOSION),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK)
        },
        // 9. Binacle -> Barbaracle (Lv 39). Tough Claws is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BINACLE,
                12, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_WATER_GUN, MOVE_FURY_SWIPES, MOVE_ROCK_TOMB),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_RAZOR_SHELL, MOVE_ROCK_SLIDE, MOVE_CROSS_CHOP, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_STONE_EDGE, MOVE_CROSS_CHOP, MOVE_SHELL_SMASH)
        },
        // 10. Rockruff (Own Tempo) -> Lycanroc Dusk (Lv 25). Tough Claws is Dusk slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROCKRUFF_OWN_TEMPO,
                12, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ACCELEROCK, MOVE_ROCK_TOMB, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ACCELEROCK, MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_ACCELEROCK, MOVE_CLOSE_COMBAT, MOVE_SWORDS_DANCE)
        },
        // 11. Rolycoly -> Carkol (Lv 18) -> Coalossal (Lv 34). Steam Engine is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROLYCOLY,
                12, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SMOKESCREEN, MOVE_RAPID_SPIN, MOVE_SMACK_DOWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAME_CHARGE, MOVE_ROCK_BLAST, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_POWER_GEM, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK)
        },
        // 12. Nacli -> Naclstack (Lv 24) -> Garganacl (Lv 38). Purifying Salt is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NACLI,
                12, // Level
                23, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_ROCK_THROW, MOVE_MUD_SLAP, MOVE_RECOVER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SALT_CURE, MOVE_BODY_PRESS, MOVE_RECOVER, MOVE_IRON_DEFENSE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SALT_CURE, MOVE_BODY_PRESS, MOVE_RECOVER, MOVE_PROTECT)
        },
        // 13. Nosepass (ace) -> Probopass. Sturdy is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NOSEPASS,
                15, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_HARDEN, MOVE_ROCK_THROW, MOVE_ROCK_TOMB),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POWER_GEM, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POWER_GEM, MOVE_FLASH_CANNON, MOVE_EARTH_POWER, MOVE_VOLT_SWITCH)
        },
        // 14. Aerodactyl (ace, no evolution). Rock Head is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_AERODACTYL,
                15, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WING_ATTACK, MOVE_ROCK_THROW, MOVE_SCARY_FACE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_AERIAL_ACE, MOVE_CRUNCH, MOVE_EARTHQUAKE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 15. Larvitar (ace) -> Pupitar (Lv 30) -> Tyranitar (Lv 55). Sand Stream is Tyranitar slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LARVITAR,
                15, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_SMOOTH_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ROCK_THROW, MOVE_SCREECH, MOVE_CHIP_AWAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 16. Glimmet (ace) -> Glimmora (Lv 35). Toxic Debris is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GLIMMET,
                15, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ROCK_THROW, MOVE_ACID_SPRAY, MOVE_ANCIENT_POWER, MOVE_SPIKES),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POWER_GEM, MOVE_SLUDGE_WAVE, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POWER_GEM, MOVE_SLUDGE_WAVE, MOVE_ENERGY_BALL, MOVE_STEALTH_ROCK)
        }
    }
};

  // ======================================================//
 // - KKKK24 - Boss Battles - GYM LEADER: BRAWLY           //
// ======================================================//
const struct BossRosterPool gBrawlyBossPool = {
    .pool = {
        // Sheet lineup. Stock party is Machop 16, Meditite 16, Makuhita 19.
        // Fillers use 16. Aces use 19. Move bands are <= 20, <= 35, else high.
        // 1. Machop -> Machoke (Lv 28). No Guard is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MACHOP,
                16, // Level
                3, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_KARATE_CHOP, MOVE_LOW_SWEEP, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LOW_SWEEP, MOVE_ROCK_TOMB, MOVE_KNOCK_OFF, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DYNAMIC_PUNCH, MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_BULLET_PUNCH)
        },
        // 2. Timburr -> Gurdurr (Lv 25) -> Conkeldurr. Guts is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TIMBURR,
                16, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_MACH_PUNCH, MOVE_ROCK_TOMB, MOVE_BULK_UP, MOVE_KNOCK_OFF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_BULK_UP, MOVE_MACH_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_ICE_PUNCH, MOVE_MACH_PUNCH)
        },
        // 3. Mankey -> Primeape (Lv 28). Defiant is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MANKEY,
                16, // Level
                3, // Nature
                2, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LOW_KICK, MOVE_FURY_SWIPES, MOVE_PURSUIT, MOVE_KARATE_CHOP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LOW_SWEEP, MOVE_U_TURN, MOVE_ASSURANCE, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_RAGE_FIST, MOVE_DRAIN_PUNCH, MOVE_BULK_UP)
        },
        // 4. Passimian. Receiver is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PASSIMIAN,
                16, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ROCK_SMASH, MOVE_TACKLE, MOVE_LEER, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_ROCK_SLIDE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_GUNK_SHOT)
        },
        // 5. Croagunk -> Toxicroak (Lv 37). Dry Skin is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CROAGUNK,
                16, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_MUD_SLAP, MOVE_POISON_STING, MOVE_REVENGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BRICK_BREAK, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_GUNK_SHOT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 6. Timburr -> Gurdurr (Lv 25). Guts is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TIMBURR,
                16, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_LOW_KICK, MOVE_ROCK_THROW, MOVE_MACH_PUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_ROCK_SLIDE, MOVE_MACH_PUNCH, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_FACADE, MOVE_MACH_PUNCH)
        },
        // 7. Scraggy -> Scrafty (Lv 39). Moxie is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SCRAGGY,
                16, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LOW_KICK, MOVE_BITE, MOVE_FAKE_OUT, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BRICK_BREAK, MOVE_CRUNCH, MOVE_DRAGON_DANCE, MOVE_DRAIN_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_IRON_HEAD, MOVE_DRAGON_DANCE)
        },
        // 8. Mienfoo -> Mienshao (Lv 50). Regenerator is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MIENFOO,
                16, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_FAKE_OUT, MOVE_FORCE_PALM, MOVE_SWIFT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_FAKE_OUT)
        },
        // 9. Sawk. Sturdy is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SAWK,
                16, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_KARATE_CHOP, MOVE_ROCK_TOMB, MOVE_BULK_UP, MOVE_LOW_SWEEP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_POISON_JAB, MOVE_ROCK_SLIDE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE, MOVE_POISON_JAB)
        },
        // 10. Hawlucha. Unburden is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HAWLUCHA,
                16, // Level
                3, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_WING_ATTACK, MOVE_KARATE_CHOP, MOVE_ENCORE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AERIAL_ACE, MOVE_BRICK_BREAK, MOVE_ROOST, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_ACROBATICS, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE)
        },
        // 11. Clobbopus -> Grapploct. Technician is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CLOBBOPUS,
                16, // Level
                3, // Nature
                2, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ROCK_SMASH, MOVE_FEINT, MOVE_BIND, MOVE_BRICK_BREAK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CIRCLE_THROW, MOVE_BRUTAL_SWING, MOVE_ICE_PUNCH, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_SUCKER_PUNCH)
        },
        // 12. Flamigo. Scrappy is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FLAMIGO,
                16, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_DOUBLE_KICK, MOVE_QUICK_ATTACK, MOVE_WING_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LOW_KICK, MOVE_AERIAL_ACE, MOVE_U_TURN, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_THROAT_CHOP)
        },
        // 13. Makuhita (ace) -> Hariyama (Lv 24). Thick Fat is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAKUHITA,
                19, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ARM_THRUST, MOVE_FAKE_OUT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FORCE_PALM, MOVE_KNOCK_OFF, MOVE_ROCK_TOMB, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE, MOVE_BULLET_PUNCH)
        },
        // 14. Heracross (ace). Moxie is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HERACROSS,
                19, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_HORN_ATTACK, MOVE_AERIAL_ACE, MOVE_BRICK_BREAK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BRICK_BREAK, MOVE_PIN_MISSILE, MOVE_AERIAL_ACE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_MEGAHORN, MOVE_KNOCK_OFF, MOVE_ROCK_SLIDE)
        },
        // 15. Lucario (sheet listed Riolu). Inner Focus is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LUCARIO,
                19, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_FORCE_PALM, MOVE_VACUUM_WAVE, MOVE_COUNTER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AURA_SPHERE, MOVE_VACUUM_WAVE, MOVE_FLASH_CANNON, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AURA_SPHERE, MOVE_FLASH_CANNON, MOVE_DARK_PULSE, MOVE_NASTY_PLOT)
        },
        // 16. Gallade (ace, dawn-stone fork). Sharpness is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GALLADE,
                19, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_SHADOW_SNEAK, MOVE_FURY_CUTTER, MOVE_AERIAL_ACE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHO_CUT, MOVE_SACRED_SWORD, MOVE_NIGHT_SLASH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SACRED_SWORD, MOVE_PSYCHO_CUT, MOVE_LEAF_BLADE, MOVE_SWORDS_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK25 - Boss Battles - GYM LEADER: WATTSON          //
// ======================================================//
const struct BossRosterPool gWattsonBossPool = {
    .pool = {
        // Sheet lineup. Stock party is Voltorb 20, Electrike 20, Magneton 22, Manectric 24.
        // Fillers use 21, the nearest level to that 20.7 average. Aces use 24.
        // Move bands are <= 20, <= 35, else high.
        // 1. Voltorb -> Electrode (Lv 30). Aftermath is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VOLTORB,
                21, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CHARGE, MOVE_SPARK, MOVE_ROLLOUT, MOVE_SONIC_BOOM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHOCK_WAVE, MOVE_VOLT_SWITCH, MOVE_FOUL_PLAY, MOVE_SELF_DESTRUCT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_FOUL_PLAY, MOVE_TAUNT)
        },
        // 2. Magnemite -> Magneton (Lv 30). Magnet Pull is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGNEMITE,
                21, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_AIR_BALLOON,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_SUPERSONIC, MOVE_MIRROR_SHOT, MOVE_THUNDER_WAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHOCK_WAVE, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_BODY_PRESS)
        },
        // 3. Pikachu (sheet listed Pichu). Lightning Rod is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PIKACHU,
                21, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_CHARM, MOVE_FAKE_OUT, MOVE_NASTY_PLOT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_GRASS_KNOT, MOVE_ENCORE, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SURF, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT)
        },
        // 4. Mareep -> Flaaffy (Lv 15) -> Ampharos (Lv 30). Static is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREEP,
                21, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_THUNDER_SHOCK, MOVE_THUNDER_WAVE, MOVE_COTTON_SPORE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHOCK_WAVE, MOVE_POWER_GEM, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_DRAGON_PULSE, MOVE_POWER_GEM, MOVE_VOLT_SWITCH)
        },
        // 5. Mareep -> Flaaffy (Lv 15) -> Ampharos (Lv 30). Static is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREEP,
                21, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_COTTON_SPORE, MOVE_THUNDER_WAVE, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_POWER_GEM, MOVE_THUNDER_WAVE, MOVE_SIGNAL_BEAM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_VOLT_SWITCH, MOVE_POWER_GEM)
        },
        // 6. Shinx -> Luxio (Lv 15) -> Luxray (Lv 30). Intimidate is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHINX,
                21, // Level
                3, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_BITE, MOVE_SPARK, MOVE_BABY_DOLL_EYES),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SPARK, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_TRAILBLAZE)
        },
        // 7. Blitzle -> Zebstrika (Lv 27). Sap Sipper is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BLITZLE,
                21, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_SHOCK_WAVE, MOVE_FLAME_CHARGE, MOVE_THUNDER_WAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SPARK, MOVE_FLAME_CHARGE, MOVE_STOMP, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_FLARE_BLITZ, MOVE_HIGH_HORSEPOWER, MOVE_VOLT_SWITCH)
        },
        // 8. Tynamo -> Eelektrik (Lv 39). Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TYNAMO,
                21, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_THUNDER_WAVE, MOVE_SPARK, MOVE_CHARGE_BEAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DISCHARGE, MOVE_CRUNCH, MOVE_ACID_SPRAY, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLAMETHROWER, MOVE_GIGA_DRAIN, MOVE_U_TURN)
        },
        // 9. Helioptile -> Heliolisk (sun stone). Dry Skin is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HELIOPTILE,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_QUICK_ATTACK, MOVE_MUD_SLAP, MOVE_PARABOLIC_CHARGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PARABOLIC_CHARGE, MOVE_VOLT_SWITCH, MOVE_BULLDOZE, MOVE_GLARE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_HYPER_VOICE, MOVE_SURF, MOVE_VOLT_SWITCH)
        },
        // 10. Toxtricity Amped (sheet listed Toxel). Punk Rock is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TOXTRICITY_AMPED,
                21, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ACID, MOVE_NUZZLE, MOVE_BELCH, MOVE_TEARFUL_LOOK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_OVERDRIVE, MOVE_SLUDGE_BOMB, MOVE_VOLT_SWITCH, MOVE_BOOMBURST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OVERDRIVE, MOVE_SLUDGE_BOMB, MOVE_BOOMBURST, MOVE_SHIFT_GEAR)
        },
        // 11. Yamper -> Boltund (Lv 25). Strong Jaw is Boltund slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_YAMPER,
                21, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_NUZZLE, MOVE_BITE, MOVE_SPARK, MOVE_CRUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDER_FANG, MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDER_FANG, MOVE_CRUNCH, MOVE_FIRE_FANG, MOVE_PSYCHIC_FANGS)
        },
        // 12. Tadbulb -> Bellibolt (thunder stone). Electromorphosis is Bellibolt slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TADBULB,
                21, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_WATER_GUN, MOVE_MUD_SLAP, MOVE_CHARGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PARABOLIC_CHARGE, MOVE_MUDDY_WATER, MOVE_SLACK_OFF, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_MUDDY_WATER, MOVE_SLACK_OFF, MOVE_VOLT_SWITCH)
        },
        // 13. Blitzle -> Zebstrika (Lv 27). Lightning Rod is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BLITZLE,
                24, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_SHOCK_WAVE, MOVE_FLAME_CHARGE, MOVE_THUNDER_WAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_FLAME_CHARGE, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_FLARE_BLITZ, MOVE_VOLT_SWITCH, MOVE_HIGH_HORSEPOWER)
        },
        // 14. Jolteon (ace, thunder-stone fork). Volt Absorb is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_JOLTEON,
                24, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_THUNDER_SHOCK, MOVE_DOUBLE_KICK, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHOCK_WAVE, MOVE_SHADOW_BALL, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SHADOW_BALL, MOVE_ALLURING_VOICE, MOVE_VOLT_SWITCH)
        },
        // 15. Electivire (sheet listed Elekid). Motor Drive is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ELECTIVIRE,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_THUNDER_PUNCH, MOVE_LOW_KICK, MOVE_SWIFT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDER_PUNCH, MOVE_ICE_PUNCH, MOVE_FIRE_PUNCH, MOVE_BRICK_BREAK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_ICE_PUNCH, MOVE_EARTHQUAKE, MOVE_CROSS_CHOP)
        },
        // 16. Rotom (ace). Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROTOM,
                24, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_THUNDER_SHOCK, MOVE_CONFUSE_RAY, MOVE_CHARGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHOCK_WAVE, MOVE_HEX, MOVE_WILL_O_WISP, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_VOLT_SWITCH)
        }
    }
};

  // ======================================================//
 // - KKKK26 - Boss Battles - GYM LEADER: FLANNERY         //
// ======================================================//
const struct BossRosterPool gFlanneryBossPool = {
    .pool = {
        // Stock party: Numel 24, Slugma 24, Camerupt 26, Torkoal 29.
        // Fillers use 25. Aces use 29. Move bands are <= 20, <= 35, else high.
        // 1. NUMEL. Solid Rock is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NUMEL,
                25, // Level
                17, // Nature
                1, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_MAGNITUDE, MOVE_FLAME_BURST, MOVE_YAWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_LAVA_PLUME, MOVE_YAWN, MOVE_ROCK_SLIDE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_FIRE_BLAST, MOVE_ROCK_SLIDE, MOVE_YAWN)
        },
        // 2. Torkoal. Drought is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TORKOAL,
                25, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ERUPTION, MOVE_SOLAR_BEAM, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK)
        },
        // 3. VULPIX. Drought is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VULPIX,
                25, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_QUICK_ATTACK, MOVE_CONFUSE_RAY, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_SCORCHING_SANDS, MOVE_WILL_O_WISP, MOVE_ENERGY_BALL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_SOLAR_BEAM, MOVE_SCORCHING_SANDS, MOVE_NASTY_PLOT)
        },
        // 4. GROWLITHE. Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GROWLITHE,
                25, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_FLAME_WHEEL, MOVE_ROAR),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAME_WHEEL, MOVE_CRUNCH, MOVE_EXTREME_SPEED, MOVE_CLOSE_COMBAT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT)
        },
        // 5. FLAREON. Guts is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FLAREON,
                25, // Level
                3, // Nature
                2, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_TOXIC_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_QUICK_ATTACK, MOVE_BITE, MOVE_FLAME_CHARGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAME_CHARGE, MOVE_FACADE, MOVE_BITE, MOVE_SUPERPOWER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_FACADE, MOVE_SUPERPOWER, MOVE_QUICK_ATTACK)
        },
        // 6. DARUMAKA. Sheer Force is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DARUMAKA,
                25, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_FIRE_FANG, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRE_PUNCH, MOVE_ROCK_SLIDE, MOVE_ZEN_HEADBUTT, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_U_TURN)
        },
        // 7. LITWICK. Flash Fire is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LITWICK,
                25, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_ASTONISH, MOVE_SMOG, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HEX, MOVE_FLAME_BURST, MOVE_WILL_O_WISP, MOVE_ENERGY_BALL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_SHADOW_BALL, MOVE_ENERGY_BALL, MOVE_TRICK)
        },
        // 8. FLETCHLING. Gale Wings is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FLETCHLING,
                25, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_QUICK_ATTACK, MOVE_FLAME_CHARGE, MOVE_AGILITY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ACROBATICS, MOVE_FLAME_CHARGE, MOVE_ROOST, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_FLARE_BLITZ, MOVE_ROOST, MOVE_SWORDS_DANCE)
        },
        // 9. LITLEO. Unnerve is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LITLEO,
                25, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_TACKLE, MOVE_NOBLE_ROAR, MOVE_WORK_UP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_HYPER_VOICE, MOVE_DARK_PULSE, MOVE_WILL_O_WISP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_HYPER_VOICE, MOVE_DARK_PULSE, MOVE_SOLAR_BEAM)
        },
        // 10. Sizzlipede -> Centiskorch (Lv 28). Flash Fire is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SIZZLIPEDE,
                25, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BUG_BITE, MOVE_SMOKESCREEN, MOVE_COIL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRE_LASH, MOVE_LEECH_LIFE, MOVE_COIL, MOVE_KNOCK_OFF),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_LASH, MOVE_LEECH_LIFE, MOVE_POWER_WHIP, MOVE_COIL)
        },
        // 11. ROLYCOLY. Steam Engine is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROLYCOLY,
                25, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SMOKESCREEN, MOVE_RAPID_SPIN, MOVE_SMACK_DOWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAME_CHARGE, MOVE_ROCK_BLAST, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_POWER_GEM, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK)
        },
        // 12. ARMAROUGE. Flash Fire is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ARMAROUGE,
                25, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_CONFUSION, MOVE_CLEAR_SMOG, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYSHOCK, MOVE_MYSTICAL_FIRE, MOVE_AURA_SPHERE, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ARMOR_CANNON, MOVE_PSYCHIC, MOVE_ENERGY_BALL, MOVE_CALM_MIND)
        },
        // 13. TORKOAL ace. Drought is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TORKOAL,
                29, // Level
                5, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_RAPID_SPIN, MOVE_CLEAR_SMOG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAVA_PLUME, MOVE_BODY_PRESS, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OVERHEAT, MOVE_BODY_PRESS, MOVE_SOLAR_BEAM, MOVE_STEALTH_ROCK)
        },
        // 14. CHARMANDER ace. Solar Power is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CHARMANDER,
                29, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_EMBER, MOVE_DRAGON_BREATH, MOVE_METAL_CLAW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_AIR_SLASH, MOVE_SOLAR_BEAM, MOVE_FOCUS_BLAST)
        },
        // 15. HOUNDOUR ace. Flash Fire is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HOUNDOUR,
                29, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_SMOG, MOVE_HOWL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_DARK_PULSE, MOVE_SLUDGE_BOMB, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_DARK_PULSE, MOVE_SOLAR_BEAM, MOVE_NASTY_PLOT)
        },
        // 16. LARVESTA ace. Flame Body is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LARVESTA,
                29, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_STRING_SHOT, MOVE_STRUGGLE_BUG, MOVE_FLAME_CHARGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIERY_DANCE, MOVE_BUG_BUZZ, MOVE_GIGA_DRAIN, MOVE_QUIVER_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIERY_DANCE, MOVE_BUG_BUZZ, MOVE_GIGA_DRAIN, MOVE_QUIVER_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK27 - Boss Battles - GYM LEADER: NORMAN           //
// ======================================================//
const struct BossRosterPool gNormanBossPool = {
    .pool = {
        // Stock party: Spinda 27, Vigoroth 27, Linoone 29, Slaking 31.
        // Fillers use 28. Aces use 31. Move bands are <= 20, <= 35, else high.
        // 1. LICKITUNG. Oblivious is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LICKITUNG,
                28, // Level
                23, // Nature
                1, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LICK, MOVE_STOMP, MOVE_DEFENSE_CURL, MOVE_ROLLOUT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_TOXIC, MOVE_WISH, MOVE_KNOCK_OFF),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WISH, MOVE_BELLY_DRUM, MOVE_BODY_SLAM, MOVE_EARTHQUAKE)
        },
        // 2. Zangoose. Toxic Boost is slot 2 preferred but slot 0 Immunity used if HA unset; ability 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZANGOOSE,
                28, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_TOXIC_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_SCRATCH, MOVE_HONE_CLAWS, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FACADE, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_QUICK_ATTACK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FACADE, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_QUICK_ATTACK)
        },
        // 3. Fletchling -> Fletchinder (Lv 17) -> Talonflame (Lv 35). Gale Wings is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FLETCHLING,
                28, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_QUICK_ATTACK, MOVE_EMBER, MOVE_ROOST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ACROBATICS, MOVE_FLARE_BLITZ, MOVE_U_TURN, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_FLARE_BLITZ, MOVE_U_TURN, MOVE_SWORDS_DANCE)
        },
        // 4. WHISMUR. Scrappy is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WHISMUR,
                28, // Level
                15, // Nature
                2, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_ECHOED_VOICE, MOVE_ASTONISH, MOVE_UPROAR),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HYPER_VOICE, MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_ICE_BEAM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BOOMBURST, MOVE_FLAMETHROWER, MOVE_SURF, MOVE_FOCUS_BLAST)
        },
        // 5. STARLY. Reckless is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_STARLY,
                28, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_WING_ATTACK, MOVE_DOUBLE_TEAM, MOVE_ENDEAVOR),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AERIAL_ACE, MOVE_TAKE_DOWN, MOVE_CLOSE_COMBAT, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_DOUBLE_EDGE, MOVE_CLOSE_COMBAT, MOVE_U_TURN)
        },
        // 6. BUNEARY. Limber is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BUNEARY,
                28, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_QUICK_ATTACK, MOVE_FAKE_OUT, MOVE_JUMP_KICK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_RETURN, MOVE_DRAIN_PUNCH, MOVE_ICE_PUNCH, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_RETURN, MOVE_HIGH_JUMP_KICK, MOVE_TRIPLE_AXEL, MOVE_U_TURN)
        },
        // 7. MINCCINO. Skill Link is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MINCCINO,
                28, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_SWIFT, MOVE_TAIL_SLAP, MOVE_ENCORE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_TAIL_SLAP, MOVE_ROCK_BLAST, MOVE_BULLET_SEED, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_TAIL_SLAP, MOVE_ROCK_BLAST, MOVE_BULLET_SEED, MOVE_TRIPLE_AXEL)
        },
        // 8. Mudbray -> Mudsdale (Lv 30). Own Tempo is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MUDBRAY,
                28, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_MUD_SLAP, MOVE_DOUBLE_KICK, MOVE_ROCK_TOMB, MOVE_BULK_UP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HIGH_HORSEPOWER, MOVE_CLOSE_COMBAT, MOVE_HEAVY_SLAM, MOVE_ROCK_SLIDE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_CLOSE_COMBAT, MOVE_HEAVY_SLAM, MOVE_STONE_EDGE)
        },
        // 9. TANDEMAUS. Technician is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TANDEMAUS,
                28, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_BULLET_SEED, MOVE_ECHOED_VOICE, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POPULATION_BOMB, MOVE_BITE, MOVE_TIDY_UP, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POPULATION_BOMB, MOVE_BITE, MOVE_LOW_KICK, MOVE_TIDY_UP)
        },
        // 10. STUFFUL. Fluffy is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_STUFFUL,
                28, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_BRUTAL_SWING, MOVE_PAYBACK, MOVE_FORCE_PALM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_BODY_SLAM, MOVE_ICE_PUNCH, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DOUBLE_EDGE, MOVE_DRAIN_PUNCH, MOVE_DARKEST_LARIAT, MOVE_BULK_UP)
        },
        // 11. MILTANK. Thick Fat is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MILTANK,
                28, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_STOMP, MOVE_MILK_DRINK, MOVE_DEFENSE_CURL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_MILK_DRINK, MOVE_HEAL_BELL, MOVE_ROCK_SLIDE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_MILK_DRINK, MOVE_STEALTH_ROCK)
        },
        // 12. PORYGON. Adaptability is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PORYGON,
                28, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_EVIOLITE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_PSYBEAM, MOVE_AGILITY, MOVE_RECOVER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_TRI_ATTACK, MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_TRI_ATTACK, MOVE_SHADOW_BALL, MOVE_ICE_BEAM, MOVE_NASTY_PLOT)
        },
        // 13. SLAKOTH ace. Truant is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLAKOTH,
                31, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_YAWN, MOVE_ENCORE, MOVE_SLACK_OFF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FACADE, MOVE_SHADOW_CLAW, MOVE_BRICK_BREAK, MOVE_YAWN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGA_IMPACT, MOVE_EARTHQUAKE, MOVE_PLAY_ROUGH, MOVE_SUCKER_PUNCH)
        },
        // 14. SNORLAX (sheet listed Munchlax) ace. Thick Fat is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SNORLAX,
                31, // Level
                23, // Nature
                1, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_BITE, MOVE_HEADBUTT, MOVE_YAWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_CRUNCH, MOVE_REST, MOVE_CURSE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_CURSE)
        },
        // 15. TEDDIURSA ace. Guts is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TEDDIURSA,
                31, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_FLAME_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_LICK, MOVE_FURY_SWIPES, MOVE_FAKE_TEARS),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SLASH, MOVE_PLAY_ROUGH, MOVE_BRICK_BREAK, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FACADE, MOVE_HEADLONG_RUSH, MOVE_CRUNCH, MOVE_SWORDS_DANCE)
        },
        // 16. KANGASKHAN ace. Scrappy is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KANGASKHAN,
                31, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_FAKE_OUT, MOVE_BITE, MOVE_COMET_PUNCH, MOVE_DIZZY_PUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FAKE_OUT, MOVE_RETURN, MOVE_CRUNCH, MOVE_DRAIN_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DOUBLE_EDGE, MOVE_EARTHQUAKE, MOVE_SUCKER_PUNCH, MOVE_POWER_UP_PUNCH)
        }
    }
};

  // ======================================================//
 // - KKKK28 - Boss Battles - GYM LEADER: WINONA           //
// ======================================================//
const struct BossRosterPool gWinonaBossPool = {
    .pool = {
        // Stock party: Swablu 29, Tropius 29, Pelipper 30, Skarmory 31, Altaria 33.
        // Fillers use 30. Aces use 33. Move bands are <= 20, <= 35, else high.
        // 1. TROPIUS. Harvest is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TROPIUS,
                30, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_RAZOR_LEAF, MOVE_GUST, MOVE_GROWTH, MOVE_LEECH_SEED),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_GIGA_DRAIN, MOVE_LEECH_SEED, MOVE_SYNTHESIS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_ENERGY_BALL, MOVE_LEECH_SEED, MOVE_SUBSTITUTE)
        },
        // 2. Wattrel -> Kilowattrel (Lv 25). Wind Power is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WATTREL,
                30, // Level
                15, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_THUNDER_SHOCK, MOVE_GROWL, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_THUNDERBOLT, MOVE_WEATHER_BALL, MOVE_ROOST)
        },
        // 3. SKARMORY. Sturdy is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SKARMORY,
                30, // Level
                8, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_STEEL_WING, MOVE_SAND_ATTACK, MOVE_FURY_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_STEEL_WING, MOVE_AERIAL_ACE, MOVE_SPIKES, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_BODY_PRESS, MOVE_SPIKES, MOVE_ROOST)
        },
        // 4. ZUBAT. Infiltrator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZUBAT,
                30, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WING_ATTACK, MOVE_ASTONISH, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_CONFUSE_RAY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_TAUNT)
        },
        // 5. GLIGAR. Poison Heal is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GLIGAR,
                30, // Level
                8, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_EVIOLITE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_QUICK_ATTACK, MOVE_KNOCK_OFF, MOVE_ACROBATICS),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_ACROBATICS, MOVE_DIG, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_TOXIC, MOVE_KNOCK_OFF, MOVE_PROTECT)
        },
        // 6. MURKROW. Moxie is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MURKROW,
                30, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_PURSUIT, MOVE_ASTONISH, MOVE_WING_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_NIGHT_SLASH, MOVE_DRILL_PECK, MOVE_SUCKER_PUNCH, MOVE_TAILWIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_SUCKER_PUNCH, MOVE_SUPERPOWER, MOVE_ROOST)
        },
        // 7. TOGETIC (sheet listed Togepi). Serene Grace is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TOGETIC,
                30, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_FAIRY_WIND, MOVE_CHARM, MOVE_ENCORE, MOVE_ANCIENT_POWER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_DAZZLING_GLEAM, MOVE_AURA_SPHERE, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_DAZZLING_GLEAM, MOVE_FLAMETHROWER, MOVE_NASTY_PLOT)
        },
        // 8. WATTREL. Competitive is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WATTREL,
                30, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_THUNDER_SHOCK, MOVE_QUICK_ATTACK, MOVE_PLUCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_WEATHER_BALL)
        },
        // 9. ROOKIDEE. Mirror Armor is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROOKIDEE,
                30, // Level
                8, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_HONE_CLAWS, MOVE_PLUCK, MOVE_TAUNT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRILL_PECK, MOVE_STEEL_WING, MOVE_BODY_PRESS, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_BODY_PRESS, MOVE_IRON_DEFENSE, MOVE_ROOST)
        },
        // 10. FLETCHLING. Gale Wings is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FLETCHLING,
                30, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_QUICK_ATTACK, MOVE_FLAME_CHARGE, MOVE_AGILITY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ACROBATICS, MOVE_FLAME_CHARGE, MOVE_ROOST, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_FLARE_BLITZ, MOVE_ROOST, MOVE_SWORDS_DANCE)
        },
        // 11. HAWLUCHA. Unburden is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HAWLUCHA,
                30, // Level
                3, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WING_ATTACK, MOVE_KARATE_CHOP, MOVE_ENCORE, MOVE_AERIAL_ACE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ACROBATICS, MOVE_BRICK_BREAK, MOVE_ROOST, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_ACROBATICS, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE)
        },
        // 12. ORICORIO_BAILE (sheet listed Oricorio). Dancer is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ORICORIO_BAILE,
                30, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_AIR_CUTTER, MOVE_HELPING_HAND, MOVE_TEETER_DANCE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_REVELATION_DANCE, MOVE_ROOST, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_REVELATION_DANCE, MOVE_ROOST, MOVE_QUIVER_DANCE)
        },
        // 13. SWABLU ace. Natural Cure is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SWABLU,
                33, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_ASTONISH, MOVE_DRAGON_BREATH, MOVE_SAFEGUARD),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_PULSE, MOVE_AERIAL_ACE, MOVE_COTTON_GUARD, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAGON_PULSE, MOVE_FLAMETHROWER, MOVE_ROOST, MOVE_DRAGON_DANCE)
        },
        // 14. AERODACTYL ace. Rock Head is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_AERODACTYL,
                33, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WING_ATTACK, MOVE_ROCK_THROW, MOVE_SCARY_FACE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_AERIAL_ACE, MOVE_CRUNCH, MOVE_EARTHQUAKE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 15. ARCHEOPS. Defeatist is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ARCHEOPS,
                33, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_HEAVY_DUTY_BOOTS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PLUCK, MOVE_ROCK_TOMB, MOVE_BULLDOZE, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_DUAL_WINGBEAT, MOVE_U_TURN, MOVE_CRUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_DUAL_WINGBEAT, MOVE_U_TURN)
        },
        // 16. DRATINI ace. Multiscale is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DRATINI,
                33, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WRAP, MOVE_THUNDER_WAVE, MOVE_DRAGON_RAGE, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_CLAW, MOVE_AQUA_TAIL, MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EXTREME_SPEED, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK29 - Boss Battles - GYM LEADERS: TATE AND LIZA  //
// ======================================================//
const struct BossRosterPool gTateAndLizaBossPool = {
    .pool = {
        // Stock party: Claydol 41, Xatu 41, Lunatone 42, Solrock 42.
        // Fillers use 41. Aces use 42. Move bands are <= 20, <= 35, else high.
        // 1. BALTOY. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BALTOY,
                41, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_RAPID_SPIN, MOVE_MUD_SLAP, MOVE_ROCK_TOMB),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYBEAM, MOVE_EARTH_POWER, MOVE_LIGHT_SCREEN, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_PSYCHIC, MOVE_STEALTH_ROCK, MOVE_EXPLOSION)
        },
        // 2. Sigilyph. Wonder Skin is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SIGILYPH,
                41, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PSYBEAM, MOVE_AIR_CUTTER, MOVE_HYPNOSIS, MOVE_ROOST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_AIR_SLASH, MOVE_HEAT_WAVE, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_AIR_SLASH, MOVE_HEAT_WAVE, MOVE_ENERGY_BALL)
        },
        // 3. ABRA. Magic Guard is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABRA,
                41, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_PSYBEAM, MOVE_SHOCK_WAVE, MOVE_ENCORE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_DAZZLING_GLEAM, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_FOCUS_BLAST, MOVE_SHADOW_BALL, MOVE_NASTY_PLOT)
        },
        // 4. SLOWBRO. Regenerator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLOWBRO,
                41, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_WATER_GUN, MOVE_YAWN, MOVE_SLACK_OFF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_ICE_BEAM, MOVE_SLACK_OFF)
        },
        // 5. ESPEON. Magic Bounce is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ESPEON,
                41, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_QUICK_ATTACK, MOVE_SWIFT, MOVE_BABY_DOLL_EYES),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_DAZZLING_GLEAM, MOVE_MORNING_SUN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_DAZZLING_GLEAM, MOVE_CALM_MIND)
        },
        // 6. BRONZOR. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BRONZOR,
                41, // Level
                22, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_GYRO_BALL, MOVE_HYPNOSIS, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYSHOCK, MOVE_GYRO_BALL, MOVE_STEALTH_ROCK, MOVE_HYPNOSIS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GYRO_BALL, MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK, MOVE_PROTECT)
        },
        // 7. Abra -> Kadabra (Lv 16) -> Alakazam. Magic Guard is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABRA,
                41, // Level
                15, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_HIDDEN_POWER, MOVE_TELEPORT, MOVE_SHADOW_BALL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_ENERGY_BALL, MOVE_DAZZLING_GLEAM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_DAZZLING_GLEAM)
        },
        // 8. Indeedee. Inner Focus is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_INDEEDEE,
                41, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_STORED_POWER, MOVE_DISARMING_VOICE, MOVE_ENCORE, MOVE_PROTECT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_SHADOW_BALL, MOVE_TRICK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_SHADOW_BALL, MOVE_TRICK)
        },
        // 9. INDEEDEE_F (sheet listed Indeedee). Psychic Surge is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_INDEEDEE_F,
                41, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_HELPING_HAND, MOVE_FOLLOW_ME),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EXPANDING_FORCE, MOVE_DAZZLING_GLEAM, MOVE_FOLLOW_ME, MOVE_PROTECT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EXPANDING_FORCE, MOVE_DAZZLING_GLEAM, MOVE_FOLLOW_ME, MOVE_TRICK_ROOM)
        },
        // 10. HATENNA. Magic Bounce is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HATENNA,
                41, // Level
                17, // Nature
                2, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_PSYBEAM, MOVE_HEALING_WISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE, MOVE_TRICK_ROOM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE, MOVE_TRICK_ROOM)
        },
        // 11. Munna -> Musharna. Forewarn is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MUNNA,
                41, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PSYBEAM, MOVE_MOONLIGHT, MOVE_HYPNOSIS, MOVE_CALM_MIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_MOONLIGHT, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_ENERGY_BALL, MOVE_MOONLIGHT)
        },
        // 12. GIRAFARIG. Armor Tail is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GIRAFARIG,
                41, // Level
                15, // Nature
                1, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_STOMP, MOVE_TWIN_BEAM, MOVE_AGILITY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_TWIN_BEAM, MOVE_HYPER_VOICE, MOVE_SHADOW_BALL, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_HYPER_VOICE, MOVE_DAZZLING_GLEAM, MOVE_TRICK_ROOM)
        },
        // 13. LUNATONE ace. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LUNATONE,
                42, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_ROCK_THROW, MOVE_HYPNOSIS, MOVE_LIGHT_SCREEN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_POWER_GEM, MOVE_HYPNOSIS, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_EARTH_POWER, MOVE_CALM_MIND)
        },
        // 14. SOLROCK ace. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SOLROCK,
                42, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_ROCK_THROW, MOVE_FIRE_SPIN, MOVE_SUNNY_DAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ZEN_HEADBUTT, MOVE_ROCK_SLIDE, MOVE_FLARE_BLITZ, MOVE_MORNING_SUN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ZEN_HEADBUTT, MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_FLARE_BLITZ)
        },
        // 15. GARDEVOIR ace. Trace is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GARDEVOIR,
                42, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_HYPNOSIS, MOVE_TELEPORT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_MYSTICAL_FIRE, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_THUNDERBOLT, MOVE_CALM_MIND)
        },
        // 16. BELDUM ace. Clear Body is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BELDUM,
                42, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TAKE_DOWN, MOVE_ZEN_HEADBUTT, MOVE_BULLET_PUNCH, MOVE_MAGNET_RISE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_METEOR_MASH, MOVE_ZEN_HEADBUTT, MOVE_BULLET_PUNCH, MOVE_AGILITY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_METEOR_MASH, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_BULLET_PUNCH)
        }
    }
};

  // ======================================================//
 // - KKKK30 - Boss Battles - GYM LEADER: JUAN             //
// ======================================================//
const struct BossRosterPool gJuanBossPool = {
    .pool = {
        // Stock party: Luvdisc 41, Whiscash 41, Sealeo 43, Crawdaunt 43, Kingdra 46.
        // Fillers use 42. Aces use 46. Move bands are <= 20, <= 35, else high.
        // 1. GYARADOS. Moxie is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GYARADOS,
                42, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_HEAVY_DUTY_BOOTS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_TAUNT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAGON_DANCE, MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG)
        },
        // 2. BARBOACH. Oblivious is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BARBOACH,
                42, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_MUD_SLAP, MOVE_MAGNITUDE, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ZEN_HEADBUTT, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_DRAGON_DANCE)
        },
        // 3. SPHEAL. Thick Fat is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPHEAL,
                42, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_WATER_GUN, MOVE_ENCORE, MOVE_BODY_SLAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_BODY_SLAM, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_ENCORE, MOVE_TOXIC)
        },
        // 4. CORPHISH. Adaptability is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CORPHISH,
                42, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_VISE_GRIP, MOVE_KNOCK_OFF, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET)
        },
        // 5. POLITOED. Drizzle is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_POLITOED,
                42, // Level
                20, // Nature
                2, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_DAMP_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_HYPNOSIS, MOVE_WATER_PULSE, MOVE_MUD_SHOT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_HYPNOSIS, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_ENCORE, MOVE_TOXIC)
        },
        // 6. SLOWKING. Regenerator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLOWKING,
                42, // Level
                20, // Nature
                2, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_CONFUSION, MOVE_YAWN, MOVE_SLACK_OFF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_FUTURE_SIGHT, MOVE_FLAMETHROWER, MOVE_SLACK_OFF)
        },
        // 7. Quaxly -> Quaxwell (Lv 16) -> Quaquaval (Lv 36). Torrent is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_QUAXLY,
                42, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_LOW_SWEEP, MOVE_GROWL, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AQUA_STEP, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET, MOVE_ICE_SPINNER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WAVE_CRASH, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET, MOVE_ICE_SPINNER)
        },
        // 8. SHELLOS_WEST (sheet listed Shellos). Storm Drain is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHELLOS_WEST,
                42, // Level
                5, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_PULSE, MOVE_MUD_SLAP, MOVE_RECOVER, MOVE_CLEAR_SMOG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_EARTH_POWER, MOVE_RECOVER, MOVE_CLEAR_SMOG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_EARTH_POWER, MOVE_ICE_BEAM, MOVE_RECOVER)
        },
        // 9. FRILLISH. Water Absorb is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FRILLISH,
                42, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_NIGHT_SHADE, MOVE_RECOVER, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_HEX, MOVE_WILL_O_WISP, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_RECOVER)
        },
        // 10. MAREANIE. Regenerator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREANIE,
                42, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_BITE, MOVE_TOXIC_SPIKES, MOVE_RECOVER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_BANEFUL_BUNKER, MOVE_TOXIC, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_HAZE, MOVE_TOXIC, MOVE_RECOVER)
        },
        // 11. ARROKUDA. Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ARROKUDA,
                42, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_AQUA_JET, MOVE_BITE, MOVE_FURY_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_CLOSE_COMBAT, MOVE_FLIP_TURN, MOVE_PSYCHIC_FANGS)
        },
        // 12. Buizel -> Floatzel (Lv 26). Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BUIZEL,
                42, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_AQUA_JET, MOVE_QUICK_ATTACK, MOVE_PURSUIT, MOVE_GROWL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ICE_SPINNER, MOVE_AQUA_JET, MOVE_BRICK_BREAK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WAVE_CRASH, MOVE_ICE_SPINNER, MOVE_AQUA_JET, MOVE_CLOSE_COMBAT)
        },
        // 13. HORSEA ace. Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HORSEA,
                46, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SCOPE_LENS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_SMOKESCREEN, MOVE_DRAGON_BREATH, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_DRAGON_PULSE, MOVE_ICE_BEAM, MOVE_RAIN_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_ICE_BEAM, MOVE_FLASH_CANNON)
        },
        // 14. STARYU ace. Analytic is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_STARYU,
                46, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_RAPID_SPIN, MOVE_PSYBEAM, MOVE_RECOVER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_PSYCHIC, MOVE_THUNDERBOLT, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_RAPID_SPIN)
        },
        // 15. LAPRAS ace. Water Absorb is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LAPRAS,
                46, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_ICE_SHARD, MOVE_CONFUSE_RAY, MOVE_BODY_SLAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_FREEZE_DRY, MOVE_THUNDERBOLT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_FREEZE_DRY, MOVE_THUNDERBOLT, MOVE_ICE_SHARD)
        },
        // 16. Clamperl -> Huntail/Gorebyss. Shell Armor is slot 0. Deep Sea Tooth favors Huntail path.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CLAMPERL,
                46, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_DEEP_SEA_TOOTH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_CLAMP, MOVE_IRON_DEFENSE, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_SHELL_SMASH, MOVE_HIDDEN_POWER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_SHELL_SMASH, MOVE_SUBSTITUTE)
        }
    }
};

  // ======================================================//
 // - KKKK31 - Boss Battles - ELITE FOUR: SIDNEY           //
// ======================================================//
const struct BossRosterPool gSidneyBossPool = {
    .pool = {
        // Stock party: Mightyena 46, Shiftry 48, Cacturne 46, Crawdaunt 48, Absol 49.
        // Fillers use 47. Aces use 49. Move bands are <= 20, <= 35, else high.
        // 1. SPIRITOMB. Infiltrator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPIRITOMB,
                47, // Level
                8, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_NIGHT_SHADE, MOVE_SHADOW_SNEAK, MOVE_PAYBACK, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HEX, MOVE_SUCKER_PUNCH, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POLTERGEIST, MOVE_SHADOW_SNEAK, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT)
        },
        // 2. Skiddo -> Gogoat (Lv 32). Sap Sipper is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SKIDDO,
                47, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_VINE_WHIP, MOVE_TACKLE, MOVE_GROWTH, MOVE_LEECH_SEED),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HORN_LEECH, MOVE_BULK_UP, MOVE_ROCK_SLIDE, MOVE_MILK_DRINK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HORN_LEECH, MOVE_EARTHQUAKE, MOVE_BULK_UP, MOVE_MILK_DRINK)
        },
        // 3. Maractus. Storm Drain is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MARACTUS,
                47, // Level
                15, // Nature
                2, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_PIN_MISSILE, MOVE_SAND_ATTACK, MOVE_GROWTH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SPIKES, MOVE_SYNTHESIS, MOVE_SUCKER_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ENERGY_BALL, MOVE_SPIKES, MOVE_SYNTHESIS, MOVE_KNOCK_OFF)
        },
        // 4. CORPHISH. Adaptability is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CORPHISH,
                47, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_VISE_GRIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET)
        },
        // 5. UMBREON. Synchronize is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_UMBREON,
                47, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_QUICK_ATTACK, MOVE_CONFUSE_RAY, MOVE_MOONLIGHT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FOUL_PLAY, MOVE_WISH, MOVE_PROTECT, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FOUL_PLAY, MOVE_WISH, MOVE_PROTECT, MOVE_TOXIC)
        },
        // 6. SNEASEL. Pressure is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SNEASEL,
                47, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_QUICK_ATTACK, MOVE_ICE_SHARD, MOVE_FEINT_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_ICICLE_CRASH, MOVE_LOW_KICK, MOVE_ICE_SHARD),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_TRIPLE_AXEL, MOVE_KNOCK_OFF, MOVE_LOW_KICK, MOVE_ICE_SHARD)
        },
        // 7. SANDILE. Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SANDILE,
                47, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_SAND_TOMB, MOVE_ASSURANCE, MOVE_SWAGGER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_STONE_EDGE)
        },
        // 8. PAWNIARD. Supreme Overlord is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PAWNIARD,
                47, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_BLACK_GLASSES,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_FURY_CUTTER, MOVE_METAL_CLAW, MOVE_FEINT_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_IRON_HEAD, MOVE_NIGHT_SLASH, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_KOWTOW_CLEAVE, MOVE_IRON_HEAD, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 9. VULLABY. Overcoat is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VULLABY,
                47, // Level
                8, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_HEAVY_DUTY_BOOTS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_GUST, MOVE_FURY_ATTACK, MOVE_PLUCK, MOVE_KNOCK_OFF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FOUL_PLAY, MOVE_ROOST, MOVE_DEFOG, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FOUL_PLAY, MOVE_BRAVE_BIRD, MOVE_ROOST, MOVE_U_TURN)
        },
        // 10. Zorua -> Zoroark (Lv 30). Illusion is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZORUA,
                47, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SNARL, MOVE_PURSUIT, MOVE_U_TURN, MOVE_EXTRASENSORY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_U_TURN, MOVE_EXTRASENSORY, MOVE_KNOCK_OFF),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_NIGHT_DAZE, MOVE_U_TURN, MOVE_SLUDGE_BOMB, MOVE_EXTRASENSORY)
        },
        // 11. IMPIDIMP. Prankster is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_IMPIDIMP,
                47, // Level
                23, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_FAKE_OUT, MOVE_BITE, MOVE_FLATTER, MOVE_THUNDER_WAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SPIRIT_BREAK, MOVE_FOUL_PLAY, MOVE_REFLECT, MOVE_LIGHT_SCREEN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SPIRIT_BREAK, MOVE_PARTING_SHOT, MOVE_THUNDER_WAVE, MOVE_REFLECT)
        },
        // 12. MASCHIFF. Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MASCHIFF,
                47, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_BITE, MOVE_ROAR, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_FIRE_FANG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_OUTRAGE, MOVE_PSYCHIC_FANGS)
        },
        // 13. ABSOL ace. Super Luck is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABSOL,
                49, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_BITE, MOVE_PURSUIT, MOVE_SLASH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_NIGHT_SLASH, MOVE_PSYCHO_CUT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 14. ZORUA ace. Illusion is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZORUA,
                49, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_PURSUIT, MOVE_FOUL_PLAY, MOVE_FAKE_TEARS),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_FLAMETHROWER, MOVE_U_TURN, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_FOCUS_BLAST, MOVE_FLAMETHROWER, MOVE_U_TURN)
        },
        // 15. DEINO ace. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DEINO,
                49, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_DRAGON_RAGE, MOVE_FOCUS_ENERGY, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_DRAGON_PULSE, MOVE_EARTH_POWER, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRACO_METEOR, MOVE_DARK_PULSE, MOVE_FLASH_CANNON, MOVE_U_TURN)
        },
        // 16. LARVITAR ace. Sand Stream is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LARVITAR,
                49, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_SMOOTH_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ROCK_THROW, MOVE_SCREECH, MOVE_CHIP_AWAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK32 - Boss Battles - ELITE FOUR: PHOEBE           //
// ======================================================//
const struct BossRosterPool gPhoebeBossPool = {
    .pool = {
        // Stock party: Dusclops 48, Banette 49, Sableye 50, Banette 49, Dusclops 51.
        // Fillers use 49. Aces use 51. Move bands are <= 20, <= 35, else high.
        // 1. SHUPPET. Frisk is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHUPPET,
                49, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_SHADOW_SNEAK, MOVE_WILL_O_WISP, MOVE_SUCKER_PUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_CLAW, MOVE_KNOCK_OFF, MOVE_WILL_O_WISP, MOVE_SUCKER_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POLTERGEIST, MOVE_KNOCK_OFF, MOVE_GUNK_SHOT, MOVE_SHADOW_SNEAK)
        },
        // 2. Honedge -> Doublade (Lv 35) -> Aegislash. No Guard is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HONEDGE,
                49, // Level
                17, // Nature
                0, // Ability
                1, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SHADOW_SNEAK, MOVE_METAL_SOUND, MOVE_FURY_CUTTER, MOVE_SWORDS_DANCE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_CLAW, MOVE_IRON_HEAD, MOVE_SACRED_SWORD, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_SNEAK, MOVE_IRON_HEAD, MOVE_CLOSE_COMBAT, MOVE_SWORDS_DANCE)
        },
        // 3. MISDREAVUS. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MISDREAVUS,
                49, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PSYWAVE, MOVE_ASTONISH, MOVE_CONFUSE_RAY, MOVE_HEX),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_POWER_GEM, MOVE_MYSTICAL_FIRE, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_MYSTICAL_FIRE, MOVE_DAZZLING_GLEAM, MOVE_NASTY_PLOT)
        },
        // 4. SHEDINJA. Wonder Guard is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHEDINJA,
                49, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_FURY_CUTTER, MOVE_SHADOW_SNEAK, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_SNEAK, MOVE_X_SCISSOR, MOVE_WILL_O_WISP, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POLTERGEIST, MOVE_SHADOW_SNEAK, MOVE_X_SCISSOR, MOVE_SWORDS_DANCE)
        },
        // 5. DRIFLOON. Unburden is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DRIFLOON,
                49, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_HEAVY_DUTY_BOOTS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_GUST, MOVE_HEX, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_AIR_SLASH, MOVE_WILL_O_WISP, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_AIR_SLASH, MOVE_THUNDERBOLT, MOVE_CALM_MIND)
        },
        // 6. LITWICK. Flash Fire is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LITWICK,
                49, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_ASTONISH, MOVE_SMOG, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLAME_BURST, MOVE_ENERGY_BALL, MOVE_WILL_O_WISP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_SHADOW_BALL, MOVE_ENERGY_BALL, MOVE_TRICK)
        },
        // 7. YAMASK. Mummy is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_YAMASK,
                49, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_PROTECT, MOVE_HEX, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_BODY_PRESS, MOVE_WILL_O_WISP, MOVE_IRON_DEFENSE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_BODY_PRESS, MOVE_WILL_O_WISP, MOVE_IRON_DEFENSE)
        },
        // 8. HONEDGE. Stance Change is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HONEDGE,
                49, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SHADOW_SNEAK, MOVE_AERIAL_ACE, MOVE_SWORDS_DANCE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLASH_CANNON, MOVE_SHADOW_SNEAK, MOVE_KINGS_SHIELD),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLASH_CANNON, MOVE_CLOSE_COMBAT, MOVE_KINGS_SHIELD)
        },
        // 9. PHANTUMP. Harvest is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PHANTUMP,
                49, // Level
                23, // Nature
                2, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_BRANCH_POKE, MOVE_LEECH_SEED, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HORN_LEECH, MOVE_POLTERGEIST, MOVE_WILL_O_WISP, MOVE_LEECH_SEED),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HORN_LEECH, MOVE_POLTERGEIST, MOVE_DRAIN_PUNCH, MOVE_WILL_O_WISP)
        },
        // 10. SANDYGAST. Water Compaction is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SANDYGAST,
                49, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_SAND_TOMB, MOVE_MEGA_DRAIN, MOVE_SHORE_UP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SHADOW_BALL, MOVE_SHORE_UP, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SHADOW_BALL, MOVE_SHORE_UP, MOVE_STEALTH_ROCK)
        },
        // 11. BASCULEGION. Adaptability is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BASCULEGION,
                49, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_AQUA_JET, MOVE_CHILLING_WATER, MOVE_BITE, MOVE_AGILITY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_PHANTOM_FORCE, MOVE_FLIP_TURN, MOVE_CRUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WAVE_CRASH, MOVE_LAST_RESPECTS, MOVE_FLIP_TURN, MOVE_ICE_FANG)
        },
        // 12. GREAVARD. Fluffy is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GREAVARD,
                49, // Level
                8, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_LICK, MOVE_BITE, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAST_RESPECTS, MOVE_BODY_PRESS, MOVE_PLAY_ROUGH, MOVE_ROAR),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LAST_RESPECTS, MOVE_BODY_PRESS, MOVE_PLAY_ROUGH, MOVE_WILL_O_WISP)
        },
        // 13. DUSKULL ace. Pressure is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DUSKULL,
                51, // Level
                7, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_NIGHT_SHADE, MOVE_SHADOW_SNEAK, MOVE_WILL_O_WISP, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POLTERGEIST, MOVE_ICE_PUNCH, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POLTERGEIST, MOVE_EARTHQUAKE, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT)
        },
        // 14. GASTLY ace. Cursed Body is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GASTLY,
                51, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LICK, MOVE_HYPNOSIS, MOVE_NIGHT_SHADE, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_THUNDERBOLT, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_SLUDGE_WAVE, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT)
        },
        // 15. MIMIKYU_DISGUISED (sheet listed Mimikyu) ace. Disguise is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MIMIKYU_DISGUISED,
                51, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_SHADOW_SNEAK, MOVE_ASTONISH, MOVE_BABY_DOLL_EYES),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE)
        },
        // 16. CERULEDGE ace. Flash Fire is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CERULEDGE,
                51, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SHADOW_SNEAK, MOVE_ASTONISH, MOVE_FLAME_CHARGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BITTER_BLADE, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BITTER_BLADE, MOVE_POLTERGEIST, MOVE_CLOSE_COMBAT, MOVE_SWORDS_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK33 - Boss Battles - ELITE FOUR: GLACIA           //
// ======================================================//
const struct BossRosterPool gGlaciaBossPool = {
    .pool = {
        // Stock party: Sealeo 50, Glalie 50, Sealeo 52, Glalie 52, Walrein 53.
        // Fillers use 51. Aces use 53. Move bands are <= 20, <= 35, else high.
        // 1. SNORUNT. Moody is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SNORUNT,
                51, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_BITE, MOVE_ICY_WIND, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FREEZE_DRY, MOVE_CRUNCH, MOVE_ICE_SHARD, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FREEZE_DRY, MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_EXPLOSION)
        },
        // 2. FROSLASS. Cursed Body is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FROSLASS,
                51, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_ASTONISH, MOVE_DRAINING_KISS, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_DESTINY_BOND)
        },
        // 3. Spheal -> Sealeo (Lv 32) -> Walrein (Lv 44). Thick Fat is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPHEAL,
                51, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_WATER_GUN, MOVE_DEFENSE_CURL, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_REST, MOVE_SLEEP_TALK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_TOXIC, MOVE_PROTECT)
        },
        // 4. SHELLDER. Skill Link is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHELLDER,
                51, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_WATER_GUN, MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_LIQUIDATION, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_LIQUIDATION, MOVE_SHELL_SMASH)
        },
        // 5. Alolan Vulpix -> Ninetales. Snow Warning is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VULPIX_ALOLA,
                51, // Level
                15, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIGHT_CLAY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_CONFUSE_RAY, MOVE_BABY_DOLL_EYES, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AURORA_VEIL, MOVE_MOONBLAST, MOVE_FREEZE_DRY, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AURORA_VEIL, MOVE_MOONBLAST, MOVE_FREEZE_DRY, MOVE_DISABLE)
        },
        // 6. SNEASEL. Pressure is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SNEASEL,
                51, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_ICE_SHARD, MOVE_FEINT_ATTACK, MOVE_SLASH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_KNOCK_OFF, MOVE_LOW_KICK, MOVE_ICE_SHARD),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_TRIPLE_AXEL, MOVE_KNOCK_OFF, MOVE_LOW_KICK, MOVE_ICE_SHARD)
        },
        // 7. Cetoddle -> Cetitan. Thick Fat is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CETODDLE,
                51, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_HEAVY_DUTY_BOOTS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_TACKLE, MOVE_REST, MOVE_ICE_SHARD),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_BELLY_DRUM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_SUPERPOWER)
        },
        // 8. VANILLITE. Snow Warning is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VANILLITE,
                51, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_ICY_WIND, MOVE_ACID_ARMOR, MOVE_AVALANCHE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FREEZE_DRY, MOVE_BLIZZARD, MOVE_FLASH_CANNON, MOVE_AURORA_VEIL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BLIZZARD, MOVE_FREEZE_DRY, MOVE_FLASH_CANNON, MOVE_AURORA_VEIL)
        },
        // 9. CUBCHOO. Slush Rush is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CUBCHOO,
                51, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_FURY_SWIPES, MOVE_PLAY_NICE, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_BRICK_BREAK, MOVE_PLAY_ROUGH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_CLOSE_COMBAT, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE)
        },
        // 10. Bergmite -> Avalugg (Lv 37). Own Tempo is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BERGMITE,
                51, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ICY_WIND, MOVE_BITE, MOVE_HARDEN, MOVE_CURSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AVALANCHE, MOVE_RECOVER, MOVE_RAPID_SPIN, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_MOUNTAIN_GALE, MOVE_BODY_PRESS, MOVE_RECOVER, MOVE_RAPID_SPIN)
        },
        // 11. BERGMITE. Sturdy is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BERGMITE,
                51, // Level
                8, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_POWDER_SNOW, MOVE_RAPID_SPIN, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AVALANCHE, MOVE_BODY_PRESS, MOVE_RAPID_SPIN, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AVALANCHE, MOVE_BODY_PRESS, MOVE_RAPID_SPIN, MOVE_RECOVER)
        },
        // 12. Alolan Vulpix -> Ninetales. Snow Warning is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VULPIX_ALOLA,
                51, // Level
                15, // Nature
                2, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIGHT_CLAY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_BABY_DOLL_EYES, MOVE_TAIL_WHIP, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AURORA_VEIL, MOVE_MOONBLAST, MOVE_FREEZE_DRY, MOVE_HEAL_BELL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AURORA_VEIL, MOVE_MOONBLAST, MOVE_FREEZE_DRY, MOVE_ENCORE)
        },
        // 13. SPHEAL ace. Thick Fat is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPHEAL,
                53, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_WATER_GUN, MOVE_ENCORE, MOVE_BODY_SLAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_BODY_SLAM, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_EARTH_POWER, MOVE_ENCORE)
        },
        // 14. LAPRAS ace. Water Absorb is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LAPRAS,
                53, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_ICE_SHARD, MOVE_CONFUSE_RAY, MOVE_BODY_SLAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_FREEZE_DRY, MOVE_THUNDERBOLT, MOVE_ICE_BEAM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_FREEZE_DRY, MOVE_THUNDERBOLT, MOVE_ICE_SHARD)
        },
        // 15. SWINUB ace. Thick Fat is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SWINUB,
                53, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_MUD_SLAP, MOVE_ICE_SHARD, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_ICE_SHARD),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_ICE_SHARD)
        },
        // 16. FRIGIBAX ace. Thermal Exchange is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FRIGIBAX,
                53, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LOADED_DICE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_DRAGON_TAIL, MOVE_BITE, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_DRAGON_CLAW, MOVE_ICE_SHARD, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GLAIVE_RUSH, MOVE_ICICLE_CRASH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK34 - Boss Battles - ELITE FOUR: DRAKE            //
// ======================================================//
const struct BossRosterPool gDrakeBossPool = {
    .pool = {
        // Stock party: Shelgon 52, Altaria 54, Kingdra 53, Flygon 53, Salamence 55.
        // Fillers use 53. Aces use 55. Move bands are <= 20, <= 35, else high.
        // 1. SWABLU. Natural Cure is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SWABLU,
                53, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_ASTONISH, MOVE_DRAGON_BREATH, MOVE_SAFEGUARD),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_PULSE, MOVE_AERIAL_ACE, MOVE_COTTON_GUARD, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAGON_PULSE, MOVE_FLAMETHROWER, MOVE_ROOST, MOVE_DRAGON_DANCE)
        },
        // 2. HORSEA. Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HORSEA,
                53, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SCOPE_LENS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_SMOKESCREEN, MOVE_DRAGON_BREATH, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_DRAGON_PULSE, MOVE_ICE_BEAM, MOVE_RAIN_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_ICE_BEAM, MOVE_FLASH_CANNON)
        },
        // 3. TRAPINCH. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TRAPINCH,
                53, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_SAND_TOMB, MOVE_BULLDOZE, MOVE_CRUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_ROCK_SLIDE, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_DRAGON_DANCE)
        },
        // 4. Mareanie -> Toxapex (Lv 38). Merciless is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREANIE,
                53, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_HAZE, MOVE_STOCKPILE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_RECOVER, MOVE_HAZE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_SLUDGE_BOMB, MOVE_RECOVER, MOVE_TOXIC_SPIKES)
        },
        // 5. TYRUNT. Rock Head is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TYRUNT,
                53, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ROCK_THROW, MOVE_DRAGON_TAIL, MOVE_STOMP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_DRAGON_CLAW, MOVE_CRUNCH, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HEAD_SMASH, MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 6. NOIBAT. Infiltrator is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NOIBAT,
                53, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_GUST, MOVE_BITE, MOVE_AIR_CUTTER, MOVE_DRAGON_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_PULSE, MOVE_AIR_SLASH, MOVE_FLAMETHROWER, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRACO_METEOR, MOVE_HURRICANE, MOVE_FLAMETHROWER, MOVE_U_TURN)
        },
        // 7. TURTONATOR. Shell Armor is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TURTONATOR,
                53, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_DRAGON_TAIL, MOVE_IRON_DEFENSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_DRAGON_PULSE, MOVE_BODY_PRESS, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_DRACO_METEOR, MOVE_BODY_PRESS, MOVE_SHELL_SMASH)
        },
        // 8. DRAMPA. Berserk is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DRAMPA,
                53, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ECHOED_VOICE, MOVE_TWISTER, MOVE_DRAGON_BREATH, MOVE_GLARE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HYPER_VOICE, MOVE_DRAGON_PULSE, MOVE_FLAMETHROWER, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYPER_VOICE, MOVE_DRACO_METEOR, MOVE_FIRE_BLAST, MOVE_THUNDERBOLT)
        },
        // 9. HYDRAPPLE. Regenerator is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HYDRAPPLE,
                53, // Level
                15, // Nature
                1, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_BULLET_SEED, MOVE_DRAGON_BREATH, MOVE_RECOVER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_DRAGON_PULSE, MOVE_EARTH_POWER, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FICKLE_BEAM, MOVE_GIGA_DRAIN, MOVE_EARTH_POWER, MOVE_NASTY_PLOT)
        },
        // 10. CYCLIZAR. Regenerator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CYCLIZAR,
                53, // Level
                13, // Nature
                2, // Ability
                0, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_RAPID_SPIN, MOVE_BREAKING_SWIPE, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_CLAW, MOVE_RAPID_SPIN, MOVE_U_TURN, MOVE_SHED_TAIL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAGON_CLAW, MOVE_KNOCK_OFF, MOVE_RAPID_SPIN, MOVE_SHED_TAIL)
        },
        // 11. DRACOVISH. Strong Jaw is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DRACOVISH,
                53, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_ICE_FANG, MOVE_BULLDOZE, MOVE_BRUTAL_SWING),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_PSYCHIC_FANGS, MOVE_BITE, MOVE_ICE_FANG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FISHIOUS_REND, MOVE_PSYCHIC_FANGS, MOVE_CRUNCH, MOVE_EARTHQUAKE)
        },
        // 12. BAGON. Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BAGON,
                55, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_EMBER, MOVE_HEADBUTT, MOVE_DRAGON_BREATH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_CLAW, MOVE_DUAL_WINGBEAT, MOVE_CRUNCH, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 13. DURALUDON ace. Stamina is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DURALUDON,
                53, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_METAL_CLAW, MOVE_BREAKING_SWIPE, MOVE_FLASH_CANNON, MOVE_DRAGON_CLAW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLASH_CANNON, MOVE_DRAGON_PULSE, MOVE_THUNDERBOLT, MOVE_BODY_PRESS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ELECTRO_SHOT, MOVE_FLASH_CANNON, MOVE_DRACO_METEOR, MOVE_BODY_PRESS)
        },
        // 14. DRATINI ace. Multiscale is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DRATINI,
                55, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WRAP, MOVE_THUNDER_WAVE, MOVE_DRAGON_RAGE, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_CLAW, MOVE_AQUA_TAIL, MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EXTREME_SPEED, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 15. GIBLE ace. Rough Skin is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GIBLE,
                55, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_TOMB, MOVE_DRAGON_RAGE, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_SCALE_SHOT, MOVE_SWORDS_DANCE)
        },
        // 16. DREEPY ace. Infiltrator is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DREEPY,
                55, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_QUICK_ATTACK, MOVE_BITE, MOVE_INFESTATION),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_PULSE, MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRACO_METEOR, MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_U_TURN)
        }
    }
};

  // ======================================================//
 // - KKKK35 - Boss Battles - CHAMPION: WALLACE            //
// ======================================================//
const struct BossRosterPool gWallaceBossPool = {
    .pool = {
        // Stock party: Wailord 57, Tentacruel 55, Ludicolo 56, Whiscash 56, Gyarados 56, Milotic 58.
        // Fillers use 56. Aces use 58. Move bands are <= 20, <= 35, else high.
        // 1. WAILMER. Water Veil is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WAILMER,
                56, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_ROLLOUT, MOVE_ASTONISH, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_BODY_SLAM, MOVE_REST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATER_SPOUT, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_SELF_DESTRUCT)
        },
        // 2. TENTACOOL. Liquid Ooze is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TENTACOOL,
                56, // Level
                10, // Nature
                1, // Ability
                0, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_ACID, MOVE_RAPID_SPIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_RAPID_SPIN, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_RAPID_SPIN)
        },
        // 3. Buizel -> Floatzel (Lv 26). Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BUIZEL,
                56, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_QUICK_ATTACK, MOVE_GROWL, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_FOCUS_BLAST, MOVE_AQUA_JET),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_FOCUS_BLAST, MOVE_AQUA_JET)
        },
        // 4. BARBOACH. Oblivious is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BARBOACH,
                56, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_MUD_SLAP, MOVE_MAGNITUDE, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ZEN_HEADBUTT, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_DRAGON_DANCE)
        },
        // 5. VAPOREON. Water Absorb is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VAPOREON,
                56, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_QUICK_ATTACK, MOVE_BITE, MOVE_WISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_WISH, MOVE_PROTECT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_WISH, MOVE_PROTECT)
        },
        // 6. SQUIRTLE. Torrent is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SQUIRTLE,
                56, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_BITE, MOVE_RAPID_SPIN, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_DARK_PULSE, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_AURA_SPHERE, MOVE_SHELL_SMASH)
        },
        // 7. MUDKIP. Torrent is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MUDKIP,
                56, // Level
                7, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_MUD_SLAP, MOVE_ROCK_THROW, MOVE_TAKE_DOWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_BEAM, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_FLIP_TURN, MOVE_ICE_BEAM, MOVE_STEALTH_ROCK)
        },
        // 8. PIPLUP. Competitive is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PIPLUP,
                56, // Level
                20, // Nature
                2, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_PECK, MOVE_METAL_CLAW, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_FLASH_CANNON, MOVE_ICE_BEAM, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_FLASH_CANNON, MOVE_ICE_BEAM, MOVE_STEALTH_ROCK)
        },
        // 9. FROAKIE. Protean is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FROAKIE,
                56, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_QUICK_ATTACK, MOVE_LICK, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_DARK_PULSE, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_DARK_PULSE, MOVE_U_TURN)
        },
        // 10. POPPLIO. Liquid Voice is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_POPPLIO,
                56, // Level
                15, // Nature
                2, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_DISARMING_VOICE, MOVE_AQUA_JET, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SPARKLING_ARIA, MOVE_MOONBLAST, MOVE_ICE_BEAM, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYPER_VOICE, MOVE_MOONBLAST, MOVE_PSYCHIC_NOISE, MOVE_CALM_MIND)
        },
        // 11. DONDOZO. Unaware is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DONDOZO,
                56, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_TACKLE, MOVE_BODY_SLAM, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_BODY_PRESS, MOVE_CURSE, MOVE_REST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_EARTHQUAKE, MOVE_CURSE, MOVE_REST)
        },
        // 12. QUAXLY. Moxie is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_QUAXLY,
                56, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_WATER_GUN, MOVE_WING_ATTACK, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AQUA_STEP, MOVE_CLOSE_COMBAT, MOVE_BRAVE_BIRD, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AQUA_STEP, MOVE_CLOSE_COMBAT, MOVE_ICE_SPINNER, MOVE_SWORDS_DANCE)
        },
        // 13. FEEBAS ace. Marvel Scale is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FEEBAS,
                58, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_FLAIL, MOVE_WATER_PULSE, MOVE_DRAGON_BREATH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_DRAGON_TAIL)
        },
        // 14. MAGIKARP ace. Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGIKARP,
                58, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_FLAIL, MOVE_BITE, MOVE_WATERFALL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG, MOVE_DRAGON_DANCE)
        },
        // 15. HORSEA ace. Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HORSEA,
                58, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SCOPE_LENS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_SMOKESCREEN, MOVE_DRAGON_BREATH, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_DRAGON_PULSE, MOVE_ICE_BEAM, MOVE_RAIN_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_ICE_BEAM, MOVE_FLASH_CANNON)
        },
        // 16. Clamperl -> Huntail/Gorebyss. Shell Armor is slot 0. Deep Sea Tooth favors Huntail path.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CLAMPERL,
                58, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_DEEP_SEA_TOOTH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_CLAMP, MOVE_IRON_DEFENSE, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_SHELL_SMASH, MOVE_HIDDEN_POWER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_SHELL_SMASH, MOVE_SUBSTITUTE)
        }
    }
};

// These stay empty until their sheets are filled. An empty pool keeps the stock team.
#define BOSS_BLANK_ENTRY \
    { \
        .coreData = PACK_BOSS_CORE(SPECIES_NONE, 0, 0, 0, 0, 0), \
        .heldItem = ITEM_NONE, \
        .moveSetLow = PACK_BOSS_MOVES(MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE), \
        .moveSetMid = PACK_BOSS_MOVES(MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE), \
        .moveSetHigh = PACK_BOSS_MOVES(MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE), \
    }

#define BOSS_BLANK_POOL(name) \
    const struct BossRosterPool name = { \
        .pool = { \
            BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, \
            BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, \
            BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, \
            BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, BOSS_BLANK_ENTRY, \
        }, \
    }

     // ======================================================//
    // - KKKK36 - Boss Battles - Rival Brendan and May
   // Brendan and May share this pool. Fillers are level 18 and the three
  // starter aces are level 20, from the first full stock party on Route 110.
 // Slots 14-16 are Treecko, Torchic, then Mudkip. The drafted ace is the rival's starter.
// ======================================================//
const struct BossRosterPool gRivalBossPool = {
    .pool = {
        // 1. Wattrel -> Kilowattrel (Lv 25). Wind Power is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WATTREL,
                18, // Level
                15, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_THUNDER_SHOCK, MOVE_GROWL, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_THUNDERBOLT, MOVE_WEATHER_BALL, MOVE_ROOST)
        },
        // 2. Torkoal. Drought is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TORKOAL,
                18, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ERUPTION, MOVE_SOLAR_BEAM, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK)
        },
        // 3. Buizel -> Floatzel (Lv 26). Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BUIZEL,
                18, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_QUICK_ATTACK, MOVE_GROWL, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_FOCUS_BLAST, MOVE_AQUA_JET),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_FOCUS_BLAST, MOVE_AQUA_JET)
        },
        // 4. TROPIUS. Harvest is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TROPIUS,
                18, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_RAZOR_LEAF, MOVE_GUST, MOVE_GROWTH, MOVE_LEECH_SEED),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_GIGA_DRAIN, MOVE_LEECH_SEED, MOVE_SYNTHESIS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_ENERGY_BALL, MOVE_LEECH_SEED, MOVE_SUBSTITUTE)
        },
        // 5. Fletchling -> Fletchinder (Lv 17) -> Talonflame (Lv 35). Gale Wings is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FLETCHLING,
                18, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_QUICK_ATTACK, MOVE_EMBER, MOVE_ROOST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ACROBATICS, MOVE_FLARE_BLITZ, MOVE_U_TURN, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_FLARE_BLITZ, MOVE_U_TURN, MOVE_SWORDS_DANCE)
        },
        // 6. PICHU. PICHU stored as PIKACHU: Lightning Rod is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PIKACHU,
                18, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_FAKE_OUT, MOVE_CHARM, MOVE_NASTY_PLOT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_GRASS_KNOT, MOVE_FAKE_OUT, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SURF, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT)
        },
        // 7. Passimian. Receiver is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PASSIMIAN,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ROCK_SMASH, MOVE_TACKLE, MOVE_LEER, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_ROCK_SLIDE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_GUNK_SHOT)
        },
        // 8. WAILMER. Water Veil is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WAILMER,
                18, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_ROLLOUT, MOVE_ASTONISH, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_BODY_SLAM, MOVE_REST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATER_SPOUT, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_SELF_DESTRUCT)
        },
        // 9. Maschiff -> Mabosstiff (Lv 30). Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MASCHIFF,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_LEER, MOVE_HOWL, MOVE_FIRE_FANG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_FIRE_FANG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_ICE_FANG)
        },
        // 10. VULPIX. Drought is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VULPIX,
                18, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_QUICK_ATTACK, MOVE_CONFUSE_RAY, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_SCORCHING_SANDS, MOVE_ENERGY_BALL, MOVE_WILL_O_WISP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_SOLAR_BEAM, MOVE_SCORCHING_SANDS, MOVE_NASTY_PLOT)
        },
        // 11. SNORUNT. Moody is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SNORUNT,
                18, // Level
                10, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_BITE, MOVE_ICY_WIND, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FREEZE_DRY, MOVE_CRUNCH, MOVE_ICE_SHARD, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FREEZE_DRY, MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_EXPLOSION)
        },
        // 12. ABSOL. Super Luck is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABSOL,
                18, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_BITE, MOVE_PURSUIT, MOVE_SLASH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_NIGHT_SLASH, MOVE_PSYCHO_CUT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 13. BAGON. BAGON stays BAGON: Intimidate is slot 0 on SALAMENCE.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BAGON,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_EMBER, MOVE_HEADBUTT, MOVE_DRAGON_BREATH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_CLAW, MOVE_DUAL_WINGBEAT, MOVE_CRUNCH, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 14. TREECKO. Overgrow is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TREECKO,
                20, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_LEAFAGE, MOVE_QUICK_ATTACK, MOVE_MEGA_DRAIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LEAF_BLADE, MOVE_DRAGON_PULSE, MOVE_FOCUS_BLAST, MOVE_GIGA_DRAIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LEAF_STORM, MOVE_DRAGON_PULSE, MOVE_FOCUS_BLAST, MOVE_GIGA_DRAIN)
        },
        // 15. TORCHIC. Speed Boost is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TORCHIC,
                20, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_EMBER, MOVE_QUICK_ATTACK, MOVE_DOUBLE_KICK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BLAZE_KICK, MOVE_BRICK_BREAK, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE)
        },
        // 16. MUDKIP. Torrent is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MUDKIP,
                20, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_MUD_SLAP, MOVE_ROCK_THROW, MOVE_TAKE_DOWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_STEALTH_ROCK)
        }
    }
};
    // ======================================================//
   // - KKKK37 - Boss Battles - Wally
  // Fillers are level 43 and the Ralts ace is level 45, from Wally's
 // first full party on Victory Road. Mauville is Ralts on its own.
// ======================================================//
const struct BossRosterPool gWallyBossPool = {
    .pool = {
        // 1. SWABLU. Natural Cure is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SWABLU,
                43, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_ASTONISH, MOVE_DRAGON_BREATH, MOVE_SAFEGUARD),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAGON_CLAW, MOVE_AERIAL_ACE, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 2. Buneary -> Lopunny. Cute Charm is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BUNEARY,
                43, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_QUICK_ATTACK, MOVE_BABY_DOLL_EYES, MOVE_DRAINING_KISS),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_RETURN, MOVE_HIGH_JUMP_KICK, MOVE_SUCKER_PUNCH, MOVE_HEALING_WISH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_RETURN, MOVE_HIGH_JUMP_KICK, MOVE_SUCKER_PUNCH, MOVE_FAKE_OUT)
        },
        // 3. Bulbasaur -> Ivysaur (Lv 16) -> Venusaur (Lv 32). Overgrow is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BULBASAUR,
                43, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_VINE_WHIP, MOVE_ACID, MOVE_LEECH_SEED, MOVE_SLEEP_POWDER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SYNTHESIS, MOVE_SLEEP_POWDER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_EARTH_POWER, MOVE_SYNTHESIS)
        },
        // 4. MAGNEMITE. Sturdy is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGNEMITE,
                43, // Level
                15, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_AIR_BALLOON,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_SUPERSONIC, MOVE_MIRROR_SHOT, MOVE_THUNDER_WAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHOCK_WAVE, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_TRI_ATTACK)
        },
        // 5. TOGEPI. TOGEPI stored as TOGETIC: Serene Grace is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TOGETIC,
                43, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_FAIRY_WIND, MOVE_CHARM, MOVE_ENCORE, MOVE_ANCIENT_POWER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_DAZZLING_GLEAM, MOVE_AURA_SPHERE, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AIR_SLASH, MOVE_DAZZLING_GLEAM, MOVE_FLAMETHROWER, MOVE_NASTY_PLOT)
        },
        // 6. Quaxly -> Quaxwell (Lv 16) -> Quaquaval (Lv 36). Torrent is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_QUAXLY,
                43, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_LOW_SWEEP, MOVE_GROWL, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AQUA_STEP, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET, MOVE_ICE_SPINNER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WAVE_CRASH, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET, MOVE_ICE_SPINNER)
        },
        // 7. FLETCHLING. Gale Wings is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FLETCHLING,
                43, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_QUICK_ATTACK, MOVE_FLAME_CHARGE, MOVE_AGILITY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ACROBATICS, MOVE_FLAME_CHARGE, MOVE_ROOST, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_FLARE_BLITZ, MOVE_ROOST, MOVE_SWORDS_DANCE)
        },
        // 8. SYLVEON. Pixilate is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SYLVEON,
                43, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_QUICK_ATTACK, MOVE_DISARMING_VOICE, MOVE_BABY_DOLL_EYES),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HYPER_VOICE, MOVE_MYSTICAL_FIRE, MOVE_WISH, MOVE_PROTECT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYPER_VOICE, MOVE_PSYSHOCK, MOVE_CALM_MIND, MOVE_WISH)
        },
        // 9. Spritzee -> Aromatisse. Healer is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPRITZEE,
                43, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_FAIRY_WIND, MOVE_SWEET_SCENT, MOVE_WISH, MOVE_PROTECT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_MOONBLAST, MOVE_WISH, MOVE_PROTECT, MOVE_AROMATHERAPY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_MOONBLAST, MOVE_CALM_MIND, MOVE_WISH, MOVE_PROTECT)
        },
        // 10. BOUNSWEET. BOUNSWEET stays BOUNSWEET: Queenly Majesty is slot 1 on TSAREENA.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BOUNSWEET,
                43, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SPLASH, MOVE_RAZOR_LEAF, MOVE_RAPID_SPIN, MOVE_PLAY_NICE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_TROP_KICK, MOVE_HIGH_JUMP_KICK, MOVE_RAPID_SPIN, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POWER_WHIP, MOVE_HIGH_JUMP_KICK, MOVE_TRIPLE_AXEL, MOVE_U_TURN)
        },
        // 11. Alolan Vulpix -> Ninetales. Snow Warning is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VULPIX_ALOLA,
                43, // Level
                15, // Nature
                2, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIGHT_CLAY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_BABY_DOLL_EYES, MOVE_TAIL_WHIP, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_AURORA_VEIL, MOVE_MOONBLAST, MOVE_FREEZE_DRY, MOVE_HEAL_BELL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_AURORA_VEIL, MOVE_MOONBLAST, MOVE_FREEZE_DRY, MOVE_ENCORE)
        },
        // 12. TINKATINK. Mold Breaker is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TINKATINK,
                43, // Level
                23, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_FAIRY_WIND, MOVE_ASTONISH, MOVE_METAL_CLAW, MOVE_FAKE_OUT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGATON_HAMMER, MOVE_PLAY_ROUGH, MOVE_KNOCK_OFF, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGATON_HAMMER, MOVE_PLAY_ROUGH, MOVE_KNOCK_OFF, MOVE_STEALTH_ROCK)
        },
        // 13. RIOLU. RIOLU stored as LUCARIO: Inner Focus is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LUCARIO,
                43, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_FORCE_PALM, MOVE_BULLET_PUNCH, MOVE_COUNTER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_BULLET_PUNCH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_EXTREME_SPEED, MOVE_SWORDS_DANCE)
        },
        // 14. GIBLE. Rough Skin is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GIBLE,
                43, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_TOMB, MOVE_DRAGON_RAGE, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_SCALE_SHOT, MOVE_SWORDS_DANCE)
        },
        // 15. MIMIKYU. Stored as MIMIKYU_DISGUISED. Disguise is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MIMIKYU_DISGUISED,
                43, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_SHADOW_SNEAK, MOVE_ASTONISH, MOVE_BABY_DOLL_EYES),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE)
        },
        // 16. GARDEVOIR. Stored as RALTS. Trace is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RALTS,
                45, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_HYPNOSIS, MOVE_TELEPORT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_MYSTICAL_FIRE, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_THUNDERBOLT, MOVE_CALM_MIND)
        }
    }
};
  // ======================================================//
 // - KKKK38 - Boss Battles - Archie                      //
// ======================================================//
const struct BossRosterPool gArchieBossPool = {
    .pool = {
        // 1. Maschiff -> Mabosstiff (Lv 30). Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MASCHIFF,
                41, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_LEER, MOVE_HOWL, MOVE_FIRE_FANG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_FIRE_FANG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_ICE_FANG)
        },
        // 2. ZUBAT. Inner Focus is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZUBAT,
                41, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WING_ATTACK, MOVE_CONFUSE_RAY, MOVE_ASTONISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_CONFUSE_RAY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_TAUNT)
        },
        // 3. TENTACOOL. Liquid Ooze is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TENTACOOL,
                41, // Level
                10, // Nature
                1, // Ability
                0, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_ACID, MOVE_RAPID_SPIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_RAPID_SPIN, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_RAPID_SPIN)
        },
        // 4. CORPHISH. Adaptability is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CORPHISH,
                41, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_VISE_GRIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET)
        },
        // 5. POLITOED. Drizzle is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_POLITOED,
                41, // Level
                20, // Nature
                2, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_DAMP_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_HYPNOSIS, MOVE_WATER_PULSE, MOVE_MUD_SHOT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_HYPNOSIS, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_ENCORE, MOVE_TOXIC)
        },
        // 6. Wattrel -> Kilowattrel (Lv 25). Wind Power is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WATTREL,
                41, // Level
                15, // Nature
                2, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_THUNDER_SHOCK, MOVE_GROWL, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_THUNDERBOLT, MOVE_WEATHER_BALL, MOVE_ROOST)
        },
        // 7. WAILMER. Water Veil is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WAILMER,
                41, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_ROLLOUT, MOVE_ASTONISH, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_BODY_SLAM, MOVE_REST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATER_SPOUT, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_SELF_DESTRUCT)
        },
        // 8. SPHEAL. Thick Fat is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPHEAL,
                41, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_WATER_GUN, MOVE_ENCORE, MOVE_BODY_SLAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_BODY_SLAM, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_ENCORE, MOVE_TOXIC)
        },
        // 9. TIRTOUGA. Solid Rock is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TIRTOUGA,
                41, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_ROLLOUT, MOVE_BITE, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_ROCK_SLIDE, MOVE_AQUA_JET, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_SHELL_SMASH)
        },
        // 10. BINACLE. Tough Claws is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BINACLE,
                41, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_WATER_GUN, MOVE_FURY_SWIPES, MOVE_ROCK_TOMB),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_RAZOR_SHELL, MOVE_ROCK_SLIDE, MOVE_CROSS_CHOP, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_STONE_EDGE, MOVE_CROSS_CHOP, MOVE_SHELL_SMASH)
        },
        // 11. DHELMISE. Steelworker is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DHELMISE,
                41, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_ABSORB, MOVE_RAPID_SPIN, MOVE_ANCHOR_SHOT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ANCHOR_SHOT, MOVE_POWER_WHIP, MOVE_POLTERGEIST, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ANCHOR_SHOT, MOVE_POWER_WHIP, MOVE_POLTERGEIST, MOVE_EARTHQUAKE)
        },
        // 12. DONDOZO. Unaware is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DONDOZO,
                41, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_TACKLE, MOVE_BODY_SLAM, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_BODY_PRESS, MOVE_CURSE, MOVE_REST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_EARTHQUAKE, MOVE_CURSE, MOVE_REST)
        },
        // 13. Hisuian Qwilfish -> Overqwil. Poison Point is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_QWILFISH_HISUI,
                43, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_BITE, MOVE_SPIKES, MOVE_WATER_GUN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_AQUA_JET, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_AQUA_JET, MOVE_SWORDS_DANCE)
        },
        // 14. MAGIKARP. Stored as GYARADOS. Moxie is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GYARADOS,
                43, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_FLAIL, MOVE_BITE, MOVE_WATERFALL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG, MOVE_DRAGON_DANCE)
        },
        // 15. Mareanie -> Toxapex (Lv 38). Merciless is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREANIE,
                43, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_HAZE, MOVE_STOCKPILE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_RECOVER, MOVE_HAZE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_SLUDGE_BOMB, MOVE_RECOVER, MOVE_TOXIC_SPIKES)
        },
        // 16. Clamperl -> Huntail/Gorebyss. Shell Armor is slot 0. Deep Sea Tooth favors Huntail path.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CLAMPERL,
                43, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_DEEP_SEA_TOOTH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_CLAMP, MOVE_IRON_DEFENSE, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_SHELL_SMASH, MOVE_HIDDEN_POWER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_SHELL_SMASH, MOVE_SUBSTITUTE)
        }
    }
};

  // ======================================================//
 // - KKKK39 - Boss Battles - Maxie                       //
// ======================================================//
const struct BossRosterPool gMaxieBossPool = {
    .pool = {
        // 1. Maschiff -> Mabosstiff (Lv 30). Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MASCHIFF,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_LEER, MOVE_HOWL, MOVE_FIRE_FANG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_FIRE_FANG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_ICE_FANG)
        },
        // 2. ZUBAT. Inner Focus is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZUBAT,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WING_ATTACK, MOVE_CONFUSE_RAY, MOVE_ASTONISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_CONFUSE_RAY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_TAUNT)
        },
        // 3. Torkoal. Drought is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TORKOAL,
                24, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ERUPTION, MOVE_SOLAR_BEAM, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK)
        },
        // 4. HOUNDOUR. Flash Fire is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HOUNDOUR,
                24, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_SMOG, MOVE_HOWL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_DARK_PULSE, MOVE_SLUDGE_BOMB, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_DARK_PULSE, MOVE_SOLAR_BEAM, MOVE_NASTY_PLOT)
        },
        // 5. RHYHORN. RHYHORN stays RHYHORN: Solid Rock is slot 1 on RHYPERIOR.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RHYHORN,
                24, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HORN_ATTACK, MOVE_ROCK_THROW, MOVE_STOMP, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_BLAST, MOVE_DRILL_RUN, MOVE_MEGAHORN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_MEGAHORN, MOVE_ICE_PUNCH)
        },
        // 6. TORKOAL. Drought is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TORKOAL,
                24, // Level
                5, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_RAPID_SPIN, MOVE_CLEAR_SMOG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAVA_PLUME, MOVE_BODY_PRESS, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OVERHEAT, MOVE_BODY_PRESS, MOVE_SOLAR_BEAM, MOVE_STEALTH_ROCK)
        },
        // 7. TRAPINCH. TRAPINCH stays TRAPINCH: Levitate is slot 0 on VIBRAVA.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TRAPINCH,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_SAND_TOMB, MOVE_BULLDOZE, MOVE_CRUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_ROCK_SLIDE, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_DRAGON_DANCE)
        },
        // 8. HIPPOPOTAS. Sand Stream is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HIPPOPOTAS,
                24, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_SMOOTH_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_BITE, MOVE_SAND_TOMB, MOVE_YAWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_SLACK_OFF, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_SLACK_OFF, MOVE_STEALTH_ROCK)
        },
        // 9. DRILBUR. Sand Rush is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DRILBUR,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_MUD_SLAP, MOVE_RAPID_SPIN, MOVE_METAL_CLAW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE)
        },
        // 10. Sizzlipede -> Centiskorch (Lv 28). Flash Fire is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SIZZLIPEDE,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BUG_BITE, MOVE_SMOKESCREEN, MOVE_COIL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRE_LASH, MOVE_LEECH_LIFE, MOVE_COIL, MOVE_KNOCK_OFF),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_LASH, MOVE_LEECH_LIFE, MOVE_POWER_WHIP, MOVE_COIL)
        },
        // 11. ROLYCOLY. Steam Engine is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROLYCOLY,
                24, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SMOKESCREEN, MOVE_RAPID_SPIN, MOVE_SMACK_DOWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAME_CHARGE, MOVE_ROCK_BLAST, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_POWER_GEM, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK)
        },
        // 12. ARMAROUGE. Flash Fire is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ARMAROUGE,
                24, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_CONFUSION, MOVE_CLEAR_SMOG, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYSHOCK, MOVE_MYSTICAL_FIRE, MOVE_AURA_SPHERE, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ARMOR_CANNON, MOVE_PSYCHIC, MOVE_ENERGY_BALL, MOVE_CALM_MIND)
        },
        // 13. NUMEL. NUMEL stays NUMEL: Solid Rock is slot 1 on CAMERUPT.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NUMEL,
                25, // Level
                17, // Nature
                1, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_MAGNITUDE, MOVE_FLAME_BURST, MOVE_YAWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_LAVA_PLUME, MOVE_ROCK_SLIDE, MOVE_YAWN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_FIRE_BLAST, MOVE_ROCK_SLIDE, MOVE_ERUPTION)
        },
        // 14. MAGBY. MAGBY stored as MAGMAR: Flame Body is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGMAR,
                25, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_FLAME_BURST, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_THUNDERBOLT, MOVE_PSYCHIC, MOVE_FOCUS_BLAST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_SCORCHING_SANDS, MOVE_FOCUS_BLAST)
        },
        // 15. LARVESTA. Flame Body is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LARVESTA,
                25, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_STRING_SHOT, MOVE_STRUGGLE_BUG, MOVE_FLAME_CHARGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIERY_DANCE, MOVE_BUG_BUZZ, MOVE_GIGA_DRAIN, MOVE_QUIVER_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIERY_DANCE, MOVE_BUG_BUZZ, MOVE_GIGA_DRAIN, MOVE_QUIVER_DANCE)
        },
        // 16. GIBLE. Rough Skin is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GIBLE,
                25, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_TOMB, MOVE_DRAGON_RAGE, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK40 - Boss Battles - Admin Matt                  //
// ======================================================//
const struct BossRosterPool gMattBossPool = {
    .pool = {
        // 1. Maschiff -> Mabosstiff (Lv 30). Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MASCHIFF,
                34, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_LEER, MOVE_HOWL, MOVE_FIRE_FANG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_FIRE_FANG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_ICE_FANG)
        },
        // 2. ZUBAT. Infiltrator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZUBAT,
                34, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WING_ATTACK, MOVE_CONFUSE_RAY, MOVE_ASTONISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_CONFUSE_RAY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_TAUNT)
        },
        // 3. TENTACOOL. Clear Body is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TENTACOOL,
                34, // Level
                10, // Nature
                0, // Ability
                0, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_ACID, MOVE_RAPID_SPIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_RAPID_SPIN, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_RAPID_SPIN)
        },
        // 4. KRABBY. Sheer Force is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KRABBY,
                34, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_VISE_GRIP, MOVE_METAL_CLAW, MOVE_MUD_SHOT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_ROCK_SLIDE, MOVE_AGILITY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_KNOCK_OFF, MOVE_ROCK_SLIDE, MOVE_AGILITY)
        },
        // 5. POLIWRATH. Water Absorb is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_POLIWRATH,
                34, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_HYPNOSIS, MOVE_WATER_GUN, MOVE_DOUBLE_SLAP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_DRAIN_PUNCH, MOVE_ICE_PUNCH, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_CLOSE_COMBAT, MOVE_ICE_PUNCH, MOVE_BULK_UP)
        },
        // 6. BARBOACH. Oblivious is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BARBOACH,
                34, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_MUD_SLAP, MOVE_MAGNITUDE, MOVE_REST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ZEN_HEADBUTT, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_DRAGON_DANCE)
        },
        // 7. CROAGUNK. Dry Skin is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CROAGUNK,
                34, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_MUD_SLAP, MOVE_POISON_STING, MOVE_REVENGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BRICK_BREAK, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_GUNK_SHOT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 8. BASCULIN. Stored as BASCULIN_RED_STRIPED. Adaptability is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BASCULIN_RED_STRIPED,
                34, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_WATER_GUN, MOVE_AQUA_JET, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WAVE_CRASH, MOVE_CRUNCH, MOVE_AQUA_JET, MOVE_PSYCHIC_FANGS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WAVE_CRASH, MOVE_LAST_RESPECTS, MOVE_FLIP_TURN, MOVE_AQUA_JET)
        },
        // 9. CLAUNCHER. Mega Launcher is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CLAUNCHER,
                34, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_VISE_GRIP, MOVE_WATER_PULSE, MOVE_AURA_SPHERE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATER_PULSE, MOVE_DARK_PULSE, MOVE_AURA_SPHERE, MOVE_ICE_BEAM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATER_PULSE, MOVE_DARK_PULSE, MOVE_AURA_SPHERE, MOVE_DRAGON_PULSE)
        },
        // 10. MAREANIE. Regenerator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREANIE,
                34, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_BITE, MOVE_TOXIC_SPIKES, MOVE_RECOVER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_BANEFUL_BUNKER, MOVE_TOXIC, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_HAZE, MOVE_TOXIC, MOVE_RECOVER)
        },
        // 11. WIMPOD. WIMPOD stays WIMPOD: Emergency Exit is slot 0 on GOLISOPOD.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WIMPOD,
                34, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_STRUGGLE_BUG, MOVE_SAND_ATTACK, MOVE_FIRST_IMPRESSION, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRST_IMPRESSION, MOVE_LIQUIDATION, MOVE_LEECH_LIFE, MOVE_AQUA_JET),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRST_IMPRESSION, MOVE_LIQUIDATION, MOVE_CLOSE_COMBAT, MOVE_SUCKER_PUNCH)
        },
        // 12. ARROKUDA. Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ARROKUDA,
                34, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_AQUA_JET, MOVE_BITE, MOVE_FURY_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_CLOSE_COMBAT, MOVE_FLIP_TURN, MOVE_PSYCHIC_FANGS)
        },
        // 13. Hisuian Qwilfish -> Overqwil. Poison Point is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_QWILFISH_HISUI,
                34, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_BITE, MOVE_SPIKES, MOVE_WATER_GUN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_AQUA_JET, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_AQUA_JET, MOVE_SWORDS_DANCE)
        },
        // 14. CORPHISH. Adaptability is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CORPHISH,
                34, // Level
                3, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_VISE_GRIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET)
        },
        // 15. TOTODILE. Sheer Force is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TOTODILE,
                34, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_WATER_GUN, MOVE_BITE, MOVE_ICE_FANG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_ICE_PUNCH, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_ICE_PUNCH, MOVE_DRAGON_DANCE)
        },
        // 16. QWILFISH. Stored as QWILFISH_HISUI. Intimidate is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_QWILFISH_HISUI,
                34, // Level
                8, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_TACKLE, MOVE_BARB_BARRAGE, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_LIQUIDATION, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_TOXIC_SPIKES, MOVE_DESTINY_BOND)
        }
    }
};

  // ======================================================//
 // - KKKK41 - Boss Battles - Admin Shelly                //
// ======================================================//
const struct BossRosterPool gShellyBossPool = {
    .pool = {
        // 1. Maschiff -> Mabosstiff (Lv 30). Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MASCHIFF,
                28, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_LEER, MOVE_HOWL, MOVE_FIRE_FANG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_FIRE_FANG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_ICE_FANG)
        },
        // 2. ZUBAT. Infiltrator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZUBAT,
                28, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WING_ATTACK, MOVE_CONFUSE_RAY, MOVE_ASTONISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_CONFUSE_RAY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_TAUNT)
        },
        // 3. Wimpod -> Golisopod. Wimp Out is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WIMPOD,
                28, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_STRUGGLE_BUG, MOVE_SAND_ATTACK, MOVE_AQUA_JET, MOVE_BUG_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRST_IMPRESSION, MOVE_LIQUIDATION, MOVE_AQUA_JET, MOVE_KNOCK_OFF),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRST_IMPRESSION, MOVE_LIQUIDATION, MOVE_AQUA_JET, MOVE_CLOSE_COMBAT)
        },
        // 4. Mareep -> Flaaffy (Lv 15) -> Ampharos (Lv 30). Static is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREEP,
                28, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_COTTON_SPORE, MOVE_THUNDER_WAVE, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_POWER_GEM, MOVE_THUNDER_WAVE, MOVE_SIGNAL_BEAM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_VOLT_SWITCH, MOVE_POWER_GEM)
        },
        // 5. Tympole -> Palpitoad (Lv 25) -> Seismitoad (Lv 36). Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TYMPOLE,
                28, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_GROWL, MOVE_MUD_SHOT, MOVE_SUPERSONIC),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_FOCUS_BLAST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_STEALTH_ROCK)
        },
        // 6. SHELLOS. Stored as SHELLOS_WEST. Storm Drain is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHELLOS_WEST,
                28, // Level
                5, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_PULSE, MOVE_MUD_SLAP, MOVE_RECOVER, MOVE_CLEAR_SMOG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_EARTH_POWER, MOVE_RECOVER, MOVE_CLEAR_SMOG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_EARTH_POWER, MOVE_ICE_BEAM, MOVE_RECOVER)
        },
        // 7. FRILLISH. Cursed Body is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FRILLISH,
                28, // Level
                20, // Nature
                1, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_NIGHT_SHADE, MOVE_RECOVER, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_HEX, MOVE_WILL_O_WISP, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_RECOVER)
        },
        // 8. SLOWKING. Regenerator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLOWKING,
                28, // Level
                20, // Nature
                2, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_CONFUSION, MOVE_YAWN, MOVE_SLACK_OFF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_FUTURE_SIGHT, MOVE_FLAMETHROWER, MOVE_SLACK_OFF)
        },
        // 9. VAPOREON. Water Absorb is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VAPOREON,
                28, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_QUICK_ATTACK, MOVE_BITE, MOVE_WISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_WISH, MOVE_PROTECT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_WISH, MOVE_PROTECT)
        },
        // 10. Mareanie -> Toxapex (Lv 38). Merciless is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREANIE,
                28, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_HAZE, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_RECOVER, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_SLUDGE_BOMB, MOVE_RECOVER, MOVE_HAZE)
        },
        // 11. PYUKUMUKU. Unaware is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PYUKUMUKU,
                28, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BATON_PASS, MOVE_HARDEN, MOVE_COUNTER, MOVE_TOXIC),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_TOXIC, MOVE_RECOVER, MOVE_SOAK, MOVE_MIRROR_COAT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_TOXIC, MOVE_RECOVER, MOVE_SOAK, MOVE_BLOCK)
        },
        // 12. Buizel -> Floatzel (Lv 26). Swift Swim is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BUIZEL,
                28, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_AQUA_JET, MOVE_QUICK_ATTACK, MOVE_PURSUIT, MOVE_GROWL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ICE_SPINNER, MOVE_AQUA_JET, MOVE_BRICK_BREAK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WAVE_CRASH, MOVE_ICE_SPINNER, MOVE_AQUA_JET, MOVE_CLOSE_COMBAT)
        },
        // 13. Hisuian Qwilfish -> Overqwil. Poison Point is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_QWILFISH_HISUI,
                28, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_BITE, MOVE_SPIKES, MOVE_WATER_GUN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_AQUA_JET, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_AQUA_JET, MOVE_SWORDS_DANCE)
        },
        // 14. Staryu -> Starmie. Natural Cure is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_STARYU,
                28, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_RAPID_SPIN, MOVE_PSYWAVE, MOVE_HARDEN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_RECOVER)
        },
        // 15. STARYU. Natural Cure is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_STARYU,
                28, // Level
                10, // Nature
                1, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_RAPID_SPIN, MOVE_PSYBEAM, MOVE_RECOVER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_PSYCHIC, MOVE_THUNDERBOLT, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_RAPID_SPIN)
        },
        // 16. PIPLUP. Competitive is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PIPLUP,
                28, // Level
                20, // Nature
                2, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_PECK, MOVE_METAL_CLAW, MOVE_WATER_PULSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_FLASH_CANNON, MOVE_ICE_BEAM, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SURF, MOVE_FLASH_CANNON, MOVE_ICE_BEAM, MOVE_STEALTH_ROCK)
        }
    }
};

  // ======================================================//
 // - KKKK42 - Boss Battles - Tabitha                     //
// ======================================================//
const struct BossRosterPool gTabithaBossPool = {
    .pool = {
        // 1. Maschiff -> Mabosstiff (Lv 30). Intimidate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MASCHIFF,
                20, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_LEER, MOVE_HOWL, MOVE_FIRE_FANG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_FIRE_FANG),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_PSYCHIC_FANGS, MOVE_ICE_FANG)
        },
        // 2. ZUBAT. Infiltrator is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZUBAT,
                20, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_WING_ATTACK, MOVE_CONFUSE_RAY, MOVE_ASTONISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CROSS_POISON, MOVE_ACROBATICS, MOVE_U_TURN, MOVE_CONFUSE_RAY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_CROSS_POISON, MOVE_U_TURN, MOVE_TAUNT)
        },
        // 3. GRIMER. Stored as GRIMER_ALOLA. Poison Touch is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GRIMER_ALOLA,
                20, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_GAS, MOVE_BITE, MOVE_ACID_SPRAY, MOVE_KNOCK_OFF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POISON_JAB, MOVE_KNOCK_OFF, MOVE_SHADOW_SNEAK, MOVE_MINIMIZE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_KNOCK_OFF, MOVE_FIRE_PUNCH, MOVE_SHADOW_SNEAK)
        },
        // 4. KOFFING. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KOFFING,
                20, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_GAS, MOVE_TACKLE, MOVE_SMOG, MOVE_CLEAR_SMOG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT)
        },
        // 5. Torkoal. Drought is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TORKOAL,
                20, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ERUPTION, MOVE_SOLAR_BEAM, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK)
        },
        // 6. PHANPY. PHANPY stays PHANPY: Sturdy is slot 0 on DONPHAN.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PHANPY,
                20, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_DEFENSE_CURL, MOVE_ROLLOUT, MOVE_RAPID_SPIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_KNOCK_OFF, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_KNOCK_OFF, MOVE_STEALTH_ROCK)
        },
        // 7. Roggenrola -> Boldore (Lv 25) -> Gigalith (Lv 36+ trade stand-in). Sturdy is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROGGENROLA,
                20, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_CUSTAP_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_ROCK_THROW, MOVE_SANDSTORM, MOVE_STEALTH_ROCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_BLAST, MOVE_BULLDOZE, MOVE_IRON_DEFENSE, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_EXPLOSION, MOVE_STEALTH_ROCK)
        },
        // 8. SANDILE. Moxie is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SANDILE,
                20, // Level
                13, // Nature
                1, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_SAND_TOMB, MOVE_ASSURANCE, MOVE_SWAGGER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_STONE_EDGE)
        },
        // 9. DARUMAKA. DARUMAKA stays DARUMAKA: Sheer Force is slot 0 on DARMANITAN_STANDARD.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DARUMAKA,
                20, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_FIRE_FANG, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRE_PUNCH, MOVE_ROCK_SLIDE, MOVE_ZEN_HEADBUTT, MOVE_U_TURN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_U_TURN)
        },
        // 10. LITWICK. Flash Fire is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LITWICK,
                20, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_ASTONISH, MOVE_SMOG, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HEX, MOVE_FLAME_BURST, MOVE_WILL_O_WISP, MOVE_ENERGY_BALL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_SHADOW_BALL, MOVE_ENERGY_BALL, MOVE_TRICK)
        },
        // 11. MUDBRAY. Stamina is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MUDBRAY,
                20, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_MUD_SLAP, MOVE_ROCK_SMASH, MOVE_DOUBLE_KICK, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HIGH_HORSEPOWER, MOVE_HEAVY_SLAM, MOVE_ROCK_SLIDE, MOVE_BODY_PRESS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM, MOVE_CLOSE_COMBAT, MOVE_STEALTH_ROCK)
        },
        // 12. CAPSAKID. Chlorophyll is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CAPSAKID,
                20, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEAFAGE, MOVE_BITE, MOVE_GROWTH, MOVE_RAZOR_LEAF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_ENERGY_BALL, MOVE_STOMPING_TANTRUM, MOVE_WILL_O_WISP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OVERHEAT, MOVE_SOLAR_BEAM, MOVE_CRUNCH, MOVE_STOMPING_TANTRUM)
        },
        // 13. NUMEL. NUMEL stays NUMEL: Solid Rock is slot 1 on CAMERUPT.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NUMEL,
                22, // Level
                17, // Nature
                1, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_MAGNITUDE, MOVE_FLAME_BURST, MOVE_YAWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_LAVA_PLUME, MOVE_ROCK_SLIDE, MOVE_YAWN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_FIRE_BLAST, MOVE_ROCK_SLIDE, MOVE_EXPLOSION)
        },
        // 14. GROWLITHE. Stored as GROWLITHE_HISUI. Rock Head is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GROWLITHE_HISUI,
                22, // Level
                13, // Nature
                2, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_ROCK_THROW, MOVE_FLAME_WHEEL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_ROCK_SLIDE, MOVE_EXTREME_SPEED, MOVE_CRUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_HEAD_SMASH, MOVE_EXTREME_SPEED, MOVE_CLOSE_COMBAT)
        },
        // 15. TURTONATOR. Shell Armor is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TURTONATOR,
                22, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_SITRUS_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_DRAGON_TAIL, MOVE_IRON_DEFENSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_DRAGON_PULSE, MOVE_BODY_PRESS, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_DRACO_METEOR, MOVE_BODY_PRESS, MOVE_SHELL_SMASH)
        },
        // 16. GREAVARD. Fluffy is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GREAVARD,
                22, // Level
                8, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_LICK, MOVE_BITE, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAST_RESPECTS, MOVE_BODY_PRESS, MOVE_PLAY_ROUGH, MOVE_ROAR),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LAST_RESPECTS, MOVE_BODY_PRESS, MOVE_PLAY_ROUGH, MOVE_WILL_O_WISP)
        }
    }
};

  // ======================================================//
 // - KKKK43 - Boss Battles - Steven                      //
// ======================================================//
const struct BossRosterPool gStevenBossPool = {
    .pool = {
        // 1. SKARMORY. Sturdy is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SKARMORY,
                76, // Level
                8, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PECK, MOVE_STEEL_WING, MOVE_SAND_ATTACK, MOVE_FURY_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_STEEL_WING, MOVE_AERIAL_ACE, MOVE_SPIKES, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_BODY_PRESS, MOVE_SPIKES, MOVE_ROOST)
        },
        // 2. BALTOY. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BALTOY,
                76, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_RAPID_SPIN, MOVE_MUD_SLAP, MOVE_ROCK_TOMB),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYBEAM, MOVE_EARTH_POWER, MOVE_LIGHT_SCREEN, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_PSYCHIC, MOVE_STEALTH_ROCK, MOVE_EXPLOSION)
        },
        // 3. Cranidos -> Rampardos (Lv 30). Mold Breaker is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CRANIDOS,
                76, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HEADBUTT, MOVE_ROCK_TOMB, MOVE_LEER, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_ZEN_HEADBUTT, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_FIRE_PUNCH)
        },
        // 4. ANORITH. Swift Swim is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ANORITH,
                76, // Level
                3, // Nature
                2, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_BUG_BITE, MOVE_ROCK_TOMB, MOVE_AQUA_JET),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_X_SCISSOR, MOVE_AQUA_JET, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_X_SCISSOR, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE)
        },
        // 5. MAGNEMITE. Magnet Pull is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGNEMITE,
                76, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_AIR_BALLOON,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_SUPERSONIC, MOVE_MIRROR_SHOT, MOVE_THUNDER_WAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHOCK_WAVE, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_BODY_PRESS)
        },
        // 6. DURALUDON. DURALUDON stays DURALUDON: Stamina is slot 0 on ARCHALUDON.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ARCHALUDON,
                78, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_METAL_CLAW, MOVE_BREAKING_SWIPE, MOVE_FLASH_CANNON, MOVE_DRAGON_CLAW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLASH_CANNON, MOVE_DRAGON_PULSE, MOVE_THUNDERBOLT, MOVE_BODY_PRESS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ELECTRO_SHOT, MOVE_FLASH_CANNON, MOVE_DRACO_METEOR, MOVE_BODY_PRESS)
        },
        // 7. BRONZOR. Levitate is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BRONZOR,
                76, // Level
                22, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_GYRO_BALL, MOVE_HYPNOSIS, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYSHOCK, MOVE_GYRO_BALL, MOVE_STEALTH_ROCK, MOVE_HYPNOSIS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GYRO_BALL, MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK, MOVE_PROTECT)
        },
        // 8. SHIELDON. Sturdy is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHIELDON,
                76, // Level
                23, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_METAL_SOUND, MOVE_ROCK_TOMB, MOVE_IRON_DEFENSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HEAVY_SLAM, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK, MOVE_TOXIC)
        },
        // 9. FERROSEED. Iron Barbs is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FERROSEED,
                76, // Level
                7, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_GYRO_BALL, MOVE_RAZOR_LEAF, MOVE_LEECH_SEED),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POWER_WHIP, MOVE_GYRO_BALL, MOVE_LEECH_SEED, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POWER_WHIP, MOVE_GYRO_BALL, MOVE_LEECH_SEED, MOVE_KNOCK_OFF)
        },
        // 10. HONEDGE. HONEDGE stays HONEDGE: Stance Change is slot 0 on AEGISLASH_SHIELD.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HONEDGE,
                76, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SHADOW_SNEAK, MOVE_AERIAL_ACE, MOVE_SWORDS_DANCE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLASH_CANNON, MOVE_SHADOW_SNEAK, MOVE_KINGS_SHIELD),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLASH_CANNON, MOVE_CLOSE_COMBAT, MOVE_KINGS_SHIELD)
        },
        // 11. CARBINK. Sturdy is slot 2.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CARBINK,
                76, // Level
                5, // Nature
                2, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_ROCK_THROW, MOVE_MOONBLAST, MOVE_REFLECT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_MOONBLAST, MOVE_POWER_GEM, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_MOONBLAST, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK, MOVE_TRICK_ROOM)
        },
        // 12. TINKATINK. Mold Breaker is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TINKATINK,
                76, // Level
                23, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_FAIRY_WIND, MOVE_ASTONISH, MOVE_METAL_CLAW, MOVE_FAKE_OUT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGATON_HAMMER, MOVE_PLAY_ROUGH, MOVE_KNOCK_OFF, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGATON_HAMMER, MOVE_PLAY_ROUGH, MOVE_KNOCK_OFF, MOVE_STEALTH_ROCK)
        },
        // 13. BELDUM. Clear Body is slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BELDUM,
                78, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_METAGROSSITE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TAKE_DOWN, MOVE_ZEN_HEADBUTT, MOVE_BULLET_PUNCH, MOVE_MAGNET_RISE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_METEOR_MASH, MOVE_ZEN_HEADBUTT, MOVE_BULLET_PUNCH, MOVE_AGILITY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_METEOR_MASH, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_BULLET_PUNCH)
        },
        // 14. ARON. Rock Head is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ARON,
                78, // Level
                8, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_AGGRONITE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_METAL_CLAW, MOVE_ROCK_TOMB, MOVE_IRON_DEFENSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HEAVY_SLAM, MOVE_HEAD_SMASH, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HEAVY_SLAM, MOVE_HEAD_SMASH, MOVE_EARTHQUAKE, MOVE_BODY_PRESS)
        },
        // 15. LARVITAR. LARVITAR stays LARVITAR: Sand Stream is slot 0 on TYRANITAR.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LARVITAR,
                78, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_TYRANITARITE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ROCK_THROW, MOVE_SCREECH, MOVE_CHIP_AWAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 6. SCIZOR. Technician is slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SCIZOR,
                76, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_SCIZORITE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_FURY_CUTTER, MOVE_BULLET_PUNCH, MOVE_WING_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BULLET_PUNCH, MOVE_BUG_BITE, MOVE_AERIAL_ACE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BULLET_PUNCH, MOVE_U_TURN, MOVE_CLOSE_COMBAT, MOVE_SWORDS_DANCE)
        },
    }
};

#undef BOSS_BLANK_ENTRY
#undef BOSS_BLANK_POOL

#include "data/boss_rosters_kanto.h"
