#ifndef GUARD_CONSTANTS_WILD_ENCOUNTER_H
#define GUARD_CONSTANTS_WILD_ENCOUNTER_H

#define LAND_WILD_COUNT     12
  //================================================================//
 // - SSSS - Wild tables                                            //
//================================================================//
#define WATER_WILD_COUNT    12  // - SSSS1 - Wild Tables - Original (5)
#define ROCK_WILD_COUNT     12  // - SSSS1 - Wild Tables - Original (5)
#define FISH_WILD_COUNT     12  // - SSSS1 - Wild Tables - Original (10)
#define HIDDEN_WILD_COUNT   3

#define NUM_ALTERING_CAVE_TABLES 9

#define WILD_CHECK_REPEL    (1 << 0)
#define WILD_CHECK_KEEN_EYE (1 << 1)

  //================================================================//
 // - OOOO - Wild Tables                                            //
//================================================================//
// - OOOO1 - Wild tables - Which table a wild battle uses.
// Stored across wildEncounter (low 2 bits) and wildEncounterHi.
// Values 0-3 match older saves. The menu order is the cycle below, not the numbers.
// A new game starts on Habitat.
// 0 Classic: src/data/wild_encounters.json, gWildMonHeadersClassic.
//   Water and rock are 5 slots. Fishing is 10, on the original rods.
// 1 Expanded: src/data/wild_encounters_expanded.json, gWildMonHeadersExpanded.
// 2 Habitat: zone roll, tiers 1-4. An empty tier set uses the expanded table.
// 3 Random: tiers 1-4, habitat tags ignored.
// 4 Habitat + Legend: habitat, tiers 1-6.
// 5 Habitat All: habitat, tiers 1-7.
// 6 Random + Legend: tiers 1-6, habitat tags ignored.
// 7 Random All: tiers 1-7, habitat tags ignored.
#define WILD_ENCOUNTER_CLASSIC         0
#define WILD_ENCOUNTER_EXPANDED        1
#define WILD_ENCOUNTER_HABITAT         2
#define WILD_ENCOUNTER_RANDOM          3
#define WILD_ENCOUNTER_HABITAT_LEGEND  4
#define WILD_ENCOUNTER_HABITAT_ALL     5
#define WILD_ENCOUNTER_RANDOM_LEGEND   6
#define WILD_ENCOUNTER_RANDOM_ALL      7
#define WILD_ENCOUNTER_COUNT           8

// - OOOO2 - Wild tables - Tier roll. The first roll is 0 through 1023.
// 0-475 T1, 476-825 T2, 826-975 T3, 976-1023 T4.
// Habitat and Random stop there. Legend and All roll again only when that
// first roll is T4. The second roll is also 0 through 1023.
// Legend: 0-750 T4, 751-950 T5, 951-1023 T6.
// All: 0-700 T4, 701-900 T5, 901-985 T6, 986-1023 T7.
#define WILD_TIER_1_END         475
#define WILD_TIER_2_END         825
#define WILD_TIER_3_END         975
#define WILD_LEGEND_T4_END      750
#define WILD_LEGEND_T5_END      950
#define WILD_ALL_T4_END         700
#define WILD_ALL_T5_END         900
#define WILD_ALL_T6_END         985

#define WILD_ZONE_NONE   0
#define WILD_ZONE_ROLLED 1
#define WILD_ZONE_EMPTY  2

#endif // GUARD_CONSTANTS_WILD_ENCOUNTER_H
