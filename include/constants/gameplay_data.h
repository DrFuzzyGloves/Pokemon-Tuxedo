#ifndef GUARD_CONSTANTS_GAMEPLAY_DATA_H
#define GUARD_CONSTANTS_GAMEPLAY_DATA_H

// Stored in SaveBlock3. Defaults are 0 until NewGameInitData sets modern values.
// Menu shows GEN1_TO_3 .. GEN1_TO_9; GEN1_TO_10 is reserved for later.

#define GEN1_TO_3   0
#define GEN1_TO_4   1
#define GEN1_TO_5   2
#define GEN1_TO_6   3
#define GEN1_TO_7   4
#define GEN1_TO_8   5
#define GEN1_TO_9   6
#define GEN1_TO_10  7

#define GEN1_TO_MENU_MAX  GEN1_TO_9

#define PHYS_SPEC_OFF  0
#define PHYS_SPEC_ON   1

#endif // GUARD_CONSTANTS_GAMEPLAY_DATA_H
