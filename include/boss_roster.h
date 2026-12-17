#ifndef GUARD_BOSS_ROSTER_H
#define GUARD_BOSS_ROSTER_H

#include "global.h"
#include "pokemon.h"

u8 GetLeaderIdFromTrainerId(u16 trainerId);

  //================================================================//
 // - KKKK - Boss battles                                          //
//================================================================//
// - KKKK1 - How many bosses and how big a draft can be stored (pool[16]: 12 fillers + 4 aces)
// - KKKK2 - Saved static roster (const BossRosterPool tables in boss_roster.c / boss_rosters_kanto.h)
// - KKKK3 - One Pokemon's packed data
struct BossMonEntry {
    u32 coreData;      // Packed: Species(11), Level(7), Nature(5), Ability(3), EV Slot 1(3), EV Slot 2(3)
    u16 heldItem;      // Given with the mid and high move sets. Low leaves the hand empty.
    u16 padding;
    u64 moveSetLow;    // 4 move ids, 16 bits each. Level range 1-20
    u64 moveSetMid;    // 4 move ids, 16 bits each. Level range 21-35
    u64 moveSetHigh;   // 4 move ids, 16 bits each. Level range 36+
};

// - KKKK4 - Gym draft versus rival draft, and the roster ids
enum BossTypes {
    BOSS_TYPE_NORMAL,
    BOSS_TYPE_RIVAL,
    BOSS_TYPE_CHAMPION
};

struct BossRosterPool {
    struct BossMonEntry pool[16]; // 12 fillers (0-11), 4 aces (12-15)
};

// - KKKK5 - Core packing macro ---
#define PACK_BOSS_CORE(species, level, nature, ability, ev1, ev2) \
    (((u32)(species) & 0x7FF) | \
    (((u32)(level) & 0x7F) << 11) | \
    (((u32)(nature) & 0x1F) << 18) | \
    (((u32)(ability) & 0x07) << 23) | \
    (((u32)(ev1) & 0x07) << 26) | \
    (((u32)(ev2) & 0x07) << 29))

// - KKKK6 - Move library. Four move ids, low move in the low bits.
#define PACK_BOSS_MOVES(m1, m2, m3, m4) \
    (((u64)(u16)(m1)) | \
    (((u64)(u16)(m2)) << 16) | \
    (((u64)(u16)(m3)) << 32) | \
    (((u64)(u16)(m4)) << 48))

// --- EXTERNS ---
// This tells the compiler "these exist somewhere in a .c file, trust me"
extern const struct BossMonEntry *sSelectedBossEntries[6];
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
extern const struct BossRosterPool gChampionKantoBossPool;

// Gym, Elite Four, and the Champion use the original draft.
// The rival, Wally, and the team bosses share the other one.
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
    // Kanto / FRLG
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
};

// - HHHH8 - Level Scaling - Stand-in levels for a listed 0
// A listed level of 0 is a condition or a trade, not a real level.
// Bosses use 25, other trainers 30, and wild Pokémon 35.
#define EVO_ZERO_LEVEL_BOSS 25
#define EVO_ZERO_LEVEL_TRAINER 30
#define EVO_ZERO_LEVEL_WILD 35

// Function prototypes
bool8 BuildDynamicBossParty(u8 leaderId, u8 bossType, u16 trainerId, struct Pokemon *enemyParty);
void ApplyDynamicEvolution(struct Pokemon *mon, u8 zeroEvoLevel);
void Special_ArmBossRosterBattle(void);
void TryTrimPlayerPartyForBossRoster(void);
void RestorePartyAfterBossRosterBattle(void);
bool8 BossRosterBattleLimitedTheParty(void);

#endif // GUARD_BOSS_ROSTER_H


