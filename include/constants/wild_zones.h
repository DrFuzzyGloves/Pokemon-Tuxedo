#ifndef GUARD_CONSTANTS_WILD_ZONES_H
#define GUARD_CONSTANTS_WILD_ZONES_H

#include "constants/wild_families.h"

// One battle kind on a map. habitats and types are what a family must match.
// exclude drops a family that matched anyway.
// A missing pointer means this map does not have that kind of battle.
struct WildZoneExclude
{
    u16 habitats;
    u32 types;
};

struct WildZonePool
{
    u16 habitats;
    u32 types;
    struct WildZoneExclude exclude;
    u8 minLevel;
    u8 maxLevel;
    u8 encounterRate;
};

struct WildZoneInfo
{
    u16 map;
    const struct WildZonePool *land;
    const struct WildZonePool *water;
    const struct WildZonePool *fishing;
    const struct WildZonePool *rock;
};

#define ZONE(...) &(const struct WildZonePool){ __VA_ARGS__ }

// .exclude = EXCLUDE(habitats, types)
// The first group is habitats. The second is types. Use 0 for a group you skip.
// H_AIR and F_STEEL are the same bit, so they stay in separate groups.
#define EXCLUDE(habitats, types) { (habitats), (types) }

extern const struct WildZoneInfo gWildZones[];
extern const u32 gWildZoneCount;

#endif // GUARD_CONSTANTS_WILD_ZONES_H
