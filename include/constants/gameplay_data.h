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

// Experience > Grind. Free always-stocked train items in player-level and classic shops.
#define OPTIONS_GRIND_CLASSIC     0
#define OPTIONS_GRIND_CANDY       1
#define OPTIONS_GRIND_CANDY_EV    2
#define OPTIONS_GRIND_FREE_TRAIN  3

// Appearance > Shiny Odds. Scales CreateBoxMon shiny threshold (base SHINY_ODDS=8).
#define OPTIONS_SHINY_CLASSIC  0
#define OPTIONS_SHINY_8X       1 // 8x
#define OPTIONS_SHINY_32X      2 // 32x
#define OPTIONS_SHINY_128X     3 // 128x

// Gameplay > Experience > XP Share
#define OPTIONS_XP_SHARE_OFF      0
#define OPTIONS_XP_SHARE_ON       1
#define OPTIONS_XP_SHARE_WEIGHTED 2
#define OPTIONS_XP_SHARE_LOWEST   3

// Appearance > Overworld Wild
#define OPTIONS_OW_WILD_OFF  0
#define OPTIONS_OW_WILD_ON   1

#endif // GUARD_CONSTANTS_GAMEPLAY_DATA_H
