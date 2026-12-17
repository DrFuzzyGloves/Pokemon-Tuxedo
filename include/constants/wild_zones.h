#ifndef GUARD_CONSTANTS_WILD_ZONES_H
#define GUARD_CONSTANTS_WILD_ZONES_H

#include "constants/wild_families.h"

// One battle kind on a map.
// exclude       Channel vetoes (X_*). Family dropped if it shares any.
// biome         Positive match; family needs at least one shared B_*.
// climate       Hard climate gates (C_*). See FamilyFitsZone.
// types         Ice lever; habitat rolls ignore for now.
// excludeTypes  Ice lever type veto; habitat rolls ignore for now.
// A missing pointer means this map does not have that kind of battle.
struct WildZonePool
{
    u8 exclude;
    u16 biome;
    u8 climate;
    u32 types;
    u32 excludeTypes;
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

extern const struct WildZoneInfo gWildZones[];
extern const u32 gWildZoneCount;

#endif // GUARD_CONSTANTS_WILD_ZONES_H
