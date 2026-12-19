#ifndef GUARD_BOSS_ROSTER_H
#define GUARD_BOSS_ROSTER_H

#include "global.h"
#include "pokemon.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/items.h"
#include "constants/wild_families.h"

u8 GetLeaderIdFromTrainerId(u16 trainerId);

  //================================================================//
 // - KKKK - Boss battles                                          //
//================================================================//
// Slim ace pools + runtime fillers from wild families or a species list.
// Bands: 1-15 / 16-27 / 28-40 / 41-100.
// Per band: moves, item, abilityNum (0/1/2), forcedSpecies (NONE = family + evo).

#define BOSS_ACE_COUNT 8
#define BOSS_RIVAL_ACE_COUNT 3
#define BOSS_ACE_BAND_COUNT 4

struct BossAceBand {
    u16 moves[4];
    u16 heldItem;
    u8 abilityNum;
    enum Species forcedSpecies; // SPECIES_NONE = defer to family + (d)evolve
};

struct BossAceEntry {
    enum Species family;
    struct BossAceBand bands[BOSS_ACE_BAND_COUNT];
};

struct BossEncounterLevel {
    u8 normalLevel;
    u8 aceLevel;
};

struct BossRosterPool {
    u8 normalLevel;    // fallback when this fight has no encounter row
    u8 aceLevel;
    const struct BossEncounterLevel *encounters; // NULL = always use the fallback levels
    u8 encounterCount;
    u32 viableTypes;   // F_* mask for filler scan when viableFamilies is NULL
    const enum Species *viableFamilies; // SPECIES_NONE-terminated filler list, or NULL
    struct BossAceEntry aces[BOSS_ACE_COUNT];
};

enum BossTypes {
    BOSS_TYPE_NORMAL,
    BOSS_TYPE_RIVAL,
    BOSS_TYPE_CHAMPION
};

enum BossCategory {
    BOSS_CATEGORY_LEADER,
    BOSS_CATEGORY_RIVAL,
};

enum BossRosterId {
    BOSS_ROSTER_ROXANNE = 0,
    BOSS_ROSTER_BRAWLY,
    BOSS_ROSTER_WATTSON,
    BOSS_ROSTER_FLANNERY,
    BOSS_ROSTER_NORMAN,
    BOSS_ROSTER_WINONA,
    BOSS_ROSTER_TATE_AND_LIZA,
    BOSS_ROSTER_JUAN,
    BOSS_ROSTER_SIDNEY,
    BOSS_ROSTER_PHOEBE,
    BOSS_ROSTER_GLACIA,
    BOSS_ROSTER_DRAKE,
    BOSS_ROSTER_WALLACE,
    BOSS_ROSTER_RIVAL,
    BOSS_ROSTER_WALLY,
    BOSS_ROSTER_ARCHIE,
    BOSS_ROSTER_MAXIE,
    BOSS_ROSTER_MATT,
    BOSS_ROSTER_SHELLY,
    BOSS_ROSTER_TABITHA,
    BOSS_ROSTER_STEVEN,
    BOSS_ROSTER_BROCK,
    BOSS_ROSTER_MISTY,
    BOSS_ROSTER_LT_SURGE,
    BOSS_ROSTER_ERIKA,
    BOSS_ROSTER_KOGA,
    BOSS_ROSTER_SABRINA,
    BOSS_ROSTER_BLAINE,
    BOSS_ROSTER_GIOVANNI,
    BOSS_ROSTER_LORELEI,
    BOSS_ROSTER_BRUNO_KANTO,
    BOSS_ROSTER_AGATHA,
    BOSS_ROSTER_LANCE_KANTO,
    BOSS_ROSTER_RIVAL_KANTO,
    BOSS_ROSTER_CHAMPION_KANTO,
    BOSS_ROSTER_COUNT,
};

#define EVO_ZERO_LEVEL_BOSS 25
#define EVO_ZERO_LEVEL_TRAINER 30
#define EVO_ZERO_LEVEL_WILD 35

extern const struct BossRosterPool gRoxanneBossPool;
extern const struct BossRosterPool gBrawlyBossPool;
extern const struct BossRosterPool gWattsonBossPool;
extern const struct BossRosterPool gFlanneryBossPool;
extern const struct BossRosterPool gNormanBossPool;
extern const struct BossRosterPool gWinonaBossPool;
extern const struct BossRosterPool gTateAndLizaBossPool;
extern const struct BossRosterPool gJuanBossPool;
extern const struct BossRosterPool gSidneyBossPool;
extern const struct BossRosterPool gPhoebeBossPool;
extern const struct BossRosterPool gGlaciaBossPool;
extern const struct BossRosterPool gDrakeBossPool;
extern const struct BossRosterPool gWallaceBossPool;
extern const struct BossRosterPool gRivalBossPool;
extern const struct BossRosterPool gWallyBossPool;
extern const struct BossRosterPool gArchieBossPool;
extern const struct BossRosterPool gMaxieBossPool;
extern const struct BossRosterPool gMattBossPool;
extern const struct BossRosterPool gShellyBossPool;
extern const struct BossRosterPool gTabithaBossPool;
extern const struct BossRosterPool gStevenBossPool;
extern const struct BossRosterPool gBrockBossPool;
extern const struct BossRosterPool gMistyBossPool;
extern const struct BossRosterPool gLtSurgeBossPool;
extern const struct BossRosterPool gErikaBossPool;
extern const struct BossRosterPool gKogaBossPool;
extern const struct BossRosterPool gSabrinaBossPool;
extern const struct BossRosterPool gBlaineBossPool;
extern const struct BossRosterPool gGiovanniBossPool;
extern const struct BossRosterPool gLoreleiBossPool;
extern const struct BossRosterPool gBrunoKantoBossPool;
extern const struct BossRosterPool gAgathaBossPool;
extern const struct BossRosterPool gLanceKantoBossPool;
extern const struct BossRosterPool gRivalKantoBossPool;

bool8 BuildDynamicBossParty(u8 leaderId, u8 bossType, u16 trainerId, struct Pokemon *enemyParty);
void ApplyDynamicEvolution(struct Pokemon *mon, u8 zeroEvoLevel);
void BossRoster_OnReset(void);
void Special_ArmBossRosterBattle(void);
void TryTrimPlayerPartyForBossRoster(void);
void RestorePartyAfterBossRosterBattle(void);
bool8 BossRosterBattleLimitedTheParty(void);

#endif // GUARD_BOSS_ROSTER_H
