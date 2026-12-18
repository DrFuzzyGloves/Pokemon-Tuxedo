#ifndef GUARD_WILD_ENCOUNTER_H
#define GUARD_WILD_ENCOUNTER_H

#include "rtc.h"
#include "constants/wild_encounter.h"

#define HEADER_NONE 0xFFFF

enum WildPokemonArea {
    WILD_AREA_LAND,
    WILD_AREA_WATER,
    WILD_AREA_ROCKS,
    WILD_AREA_FISHING,
    WILD_AREA_HIDDEN
};

struct WildPokemon
{
    u8 minLevel;
    u8 maxLevel;
    enum Species species;
};

struct WildPokemonInfo
{
    u8 encounterRate;
    const struct WildPokemon *wildPokemon;
};

struct WildEncounterTypes
{
    const struct WildPokemonInfo *landMonsInfo;
    const struct WildPokemonInfo *waterMonsInfo;
    const struct WildPokemonInfo *rockSmashMonsInfo;
    const struct WildPokemonInfo *fishingMonsInfo;
    const struct WildPokemonInfo *hiddenMonsInfo;
};

struct WildPokemonHeader
{
    u8 mapGroup;
    u8 mapNum;
    const struct WildEncounterTypes encounterTypes[TIMES_OF_DAY_COUNT];
};


extern const struct WildPokemonHeader gWildMonHeaders[];
// gWildMonHeadersExpanded omitted — Expanded mode falls back to Classic headers.
extern bool8 gIsFishingEncounter;
extern bool8 gIsSurfingEncounter;
extern u8 gChainFishingDexNavStreak;

void DisableWildEncounters(bool8 disabled);
bool8 StandardWildEncounter(u16 curMetatileBehavior, u16 prevMetatileBehavior);
bool8 SweetScentWildEncounter(void);
bool8 DoesCurrentMapHaveFishingMons(void);
void PrepareFishingWildEncounter(u8 rod); // generate mon (+ OW reveal if enabled)
void FishingWildEncounter(u8 rod);        // start battle (uses prepared mon if any)
u16 GetLocalWildMon(bool8 *isWaterMon);
u16 GetLocalWaterMon(void);
bool8 UpdateRepelCounter(void);
bool8 TryDoDoubleWildBattle(void);
bool8 StandardWildEncounter_Debug(void);
u32 CalculateChainFishingShinyRolls(void);
void CreateWildMon(enum Species species, u8 level);
u16 GetCurrentMapWildMonHeaderId(void);
u32 ChooseWildMonIndex_Land(void);
u32 ChooseWildMonIndex_Water(void);
u32 ChooseWildMonIndex_Rocks(void);
u32 ChooseHiddenMonIndex(void);
bool32 MapHasNoEncounterData(void);
enum TimeOfDay GetTimeOfDayForEncounters(u32 headerId, enum WildPokemonArea area);


u8 GetWildEncounterMode(void);
void SetWildEncounterMode(u8 mode);
const struct WildPokemonHeader *GetWildMonHeaders(void);
bool8 WildEncounterUsesZones(void);
bool8 WildEncounterIgnoresHabitat(void);
bool8 WildEncounterWeightsOff(void);
bool8 TryPrepareIdleOwWildEncounter(bool8 *outSurfing); // land/water generate from player tile
bool8 TryPrepareOwWildEncounterArea(bool8 water, bool8 *outSurfing); // generate from map land/water table

struct WildFamilyInfo;
struct WildZoneRoll
{
    u8 minLevel;
    u8 maxLevel;
    const struct WildFamilyInfo *family;
    enum Species species;
};
u8 RollWildZoneMon(enum WildPokemonArea area, bool8 ignoreHabitat, struct WildZoneRoll *out);
void ApplyWildStageForm(const struct WildFamilyInfo *family);
bool8 TryGetZoneEncounterRate(enum WildPokemonArea area, u8 *encounterRate);

#endif // GUARD_WILD_ENCOUNTER_H
