#!/usr/bin/env python3
from pathlib import Path
import subprocess

subprocess.check_call(
    ["git", "checkout", "HEAD", "--", "include/wild_encounter.h"],
    cwd="/home/joshl08/Pokemon-Tuxedo",
)
p = Path("/home/joshl08/Pokemon-Tuxedo/include/wild_encounter.h")
t = p.read_text()
extra = """
u8 GetWildEncounterMode(void);
void SetWildEncounterMode(u8 mode);
bool8 WildEncounterUsesZones(void);
bool8 WildEncounterIgnoresHabitat(void);
bool8 WildEncounterWeightsOff(void);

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
"""
if "GetWildEncounterMode" not in t:
    t = t.replace("#endif // GUARD_WILD_ENCOUNTER_H", extra + "\n#endif // GUARD_WILD_ENCOUNTER_H")
    p.write_text(t)
    print("patched wild_encounter.h")
else:
    print("already patched")
