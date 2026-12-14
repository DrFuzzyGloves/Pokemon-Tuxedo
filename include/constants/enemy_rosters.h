#ifndef GUARD_CONSTANTS_ENEMY_ROSTERS_H
#define GUARD_CONSTANTS_ENEMY_ROSTERS_H

// - VVVV - Enemy Rosters (non-boss trainers)
// 0 Classic: stock trainer parties
// 1 Seeded: type+tier match, RNG seeded by trainer id
// 2 Dynamic: type+tier match, fresh Random() each battle
// 3 Random: any wild family on T1-T4
#define ENEMY_ROSTERS_CLASSIC  0
#define ENEMY_ROSTERS_SEEDED   1
#define ENEMY_ROSTERS_DYNAMIC  2
#define ENEMY_ROSTERS_RANDOM   3
#define ENEMY_ROSTERS_COUNT    4

#endif // GUARD_CONSTANTS_ENEMY_ROSTERS_H
