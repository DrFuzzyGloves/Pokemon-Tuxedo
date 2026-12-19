#!/usr/bin/env python3
"""Generate slim unified boss_rosters.h (per-band ability + forcedSpecies)."""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "src/data/boss_rosters.h"

THEME = {
    "gRoxanneBossPool": "F_ROCK",
    "gBrawlyBossPool": "F_FIGHTING",
    "gWattsonBossPool": "F_ELECTRIC",
    "gFlanneryBossPool": "F_FIRE",
    "gNormanBossPool": "F_NORMAL",
    "gWinonaBossPool": "F_FLYING",
    "gTateAndLizaBossPool": "F_PSYCHIC",
    "gJuanBossPool": "F_WATER",
    "gSidneyBossPool": "F_DARK",
    "gPhoebeBossPool": "F_GHOST",
    "gGlaciaBossPool": "F_ICE",
    "gDrakeBossPool": "F_DRAGON",
    "gWallaceBossPool": "F_WATER",
    "gRivalBossPool": "F_GRASS | F_FIRE | F_WATER",
    "gWallyBossPool": "F_PSYCHIC | F_FIGHTING",
    "gArchieBossPool": "F_WATER | F_DARK | F_FIGHTING",
    "gMaxieBossPool": "F_FIRE | F_GROUND",
    "gMattBossPool": "F_WATER | F_DARK",
    "gShellyBossPool": "F_WATER | F_DARK",
    "gTabithaBossPool": "F_FIRE | F_GROUND",
    "gStevenBossPool": "F_STEEL | F_ROCK",
    "gBrockBossPool": "F_ROCK",
    "gMistyBossPool": "F_WATER",
    "gLtSurgeBossPool": "F_ELECTRIC",
    "gErikaBossPool": "F_GRASS",
    "gKogaBossPool": "F_POISON",
    "gSabrinaBossPool": "F_PSYCHIC",
    "gBlaineBossPool": "F_FIRE",
    "gGiovanniBossPool": "F_GROUND",
    "gLoreleiBossPool": "F_ICE",
    "gBrunoKantoBossPool": "F_FIGHTING",
    "gAgathaBossPool": "F_GHOST",
    "gLanceKantoBossPool": "F_DRAGON",
    "gRivalKantoBossPool": "F_GRASS | F_FIRE | F_WATER",
    "gChampionKantoBossPool": "F_NORMAL | F_FLYING | F_WATER | F_FIRE | F_GRASS",
}

# Single stock ace for leaders/team; rivals use three starters.
STOCK = {
    "gRoxanneBossPool": "SPECIES_NOSEPASS",
    "gBrawlyBossPool": "SPECIES_MAKUHITA",
    "gWattsonBossPool": "SPECIES_ELECTRIKE",
    "gFlanneryBossPool": "SPECIES_TORKOAL",
    "gNormanBossPool": "SPECIES_SLAKOTH",
    "gWinonaBossPool": "SPECIES_SWABLU",
    "gTateAndLizaBossPool": "SPECIES_LUNATONE",
    "gJuanBossPool": "SPECIES_KINGDRA",
    "gSidneyBossPool": "SPECIES_ABSOL",
    "gPhoebeBossPool": "SPECIES_DUSKULL",
    "gGlaciaBossPool": "SPECIES_SPHEAL",
    "gDrakeBossPool": "SPECIES_SHELGON",
    "gWallaceBossPool": "SPECIES_FEEBAS",
    "gWallyBossPool": "SPECIES_RALTS",
    "gArchieBossPool": "SPECIES_SHARPEDO",
    "gMaxieBossPool": "SPECIES_CAMERUPT",
    "gMattBossPool": "SPECIES_SHARPEDO",
    "gShellyBossPool": "SPECIES_SHARPEDO",
    "gTabithaBossPool": "SPECIES_CAMERUPT",
    "gStevenBossPool": "SPECIES_METAGROSS",
    "gBrockBossPool": "SPECIES_ONIX",
    "gMistyBossPool": "SPECIES_STARYU",
    "gLtSurgeBossPool": "SPECIES_PIKACHU",
    "gErikaBossPool": "SPECIES_VILEPLUME",
    "gKogaBossPool": "SPECIES_WEEZING",
    "gSabrinaBossPool": "SPECIES_ALAKAZAM",
    "gBlaineBossPool": "SPECIES_ARCANINE",
    "gGiovanniBossPool": "SPECIES_RHYHORN",
    "gLoreleiBossPool": "SPECIES_LAPRAS",
    "gBrunoKantoBossPool": "SPECIES_MACHAMP",
    "gAgathaBossPool": "SPECIES_GENGAR",
    "gLanceKantoBossPool": "SPECIES_DRAGONITE",
}

RIVAL_STARTERS = {
    "gRivalBossPool": ("SPECIES_TREECKO", "SPECIES_TORCHIC", "SPECIES_MUDKIP"),
    "gRivalKantoBossPool": ("SPECIES_BULBASAUR", "SPECIES_CHARMANDER", "SPECIES_SQUIRTLE"),
    "gChampionKantoBossPool": ("SPECIES_BULBASAUR", "SPECIES_CHARMANDER", "SPECIES_SQUIRTLE"),
}

LEVELS = {}  # filled from old extract if present, else defaults

ORDER = list(THEME.keys())

COMMENT = {
    "gRoxanneBossPool": "GYM LEADER: ROXANNE",
    "gBrawlyBossPool": "GYM LEADER: BRAWLY",
    "gWattsonBossPool": "GYM LEADER: WATTSON",
    "gFlanneryBossPool": "GYM LEADER: FLANNERY",
    "gNormanBossPool": "GYM LEADER: NORMAN",
    "gWinonaBossPool": "GYM LEADER: WINONA",
    "gTateAndLizaBossPool": "GYM LEADER: TATE AND LIZA",
    "gJuanBossPool": "GYM LEADER: JUAN",
    "gSidneyBossPool": "ELITE FOUR: SIDNEY",
    "gPhoebeBossPool": "ELITE FOUR: PHOEBE",
    "gGlaciaBossPool": "ELITE FOUR: GLACIA",
    "gDrakeBossPool": "ELITE FOUR: DRAKE",
    "gWallaceBossPool": "CHAMPION: WALLACE",
    "gRivalBossPool": "RIVAL: BRENDAN / MAY (3 starters)",
    "gWallyBossPool": "RIVAL: WALLY",
    "gArchieBossPool": "TEAM AQUA: ARCHIE",
    "gMaxieBossPool": "TEAM MAGMA: MAXIE",
    "gMattBossPool": "TEAM AQUA: MATT",
    "gShellyBossPool": "TEAM AQUA: SHELLY",
    "gTabithaBossPool": "TEAM MAGMA: TABITHA",
    "gStevenBossPool": "STEVEN",
    "gBrockBossPool": "GYM LEADER: BROCK",
    "gMistyBossPool": "GYM LEADER: MISTY",
    "gLtSurgeBossPool": "GYM LEADER: LT. SURGE",
    "gErikaBossPool": "GYM LEADER: ERIKA",
    "gKogaBossPool": "GYM LEADER: KOGA",
    "gSabrinaBossPool": "GYM LEADER: SABRINA",
    "gBlaineBossPool": "GYM LEADER: BLAINE",
    "gGiovanniBossPool": "GIOVANNI",
    "gLoreleiBossPool": "ELITE FOUR: LORELEI",
    "gBrunoKantoBossPool": "ELITE FOUR: BRUNO",
    "gAgathaBossPool": "ELITE FOUR: AGATHA",
    "gLanceKantoBossPool": "ELITE FOUR: LANCE",
    "gRivalKantoBossPool": "RIVAL: BLUE (3 starters)",
    "gChampionKantoBossPool": "CHAMPION: BLUE (3 starters)",
}


def load_levels():
    """Prefer levels from a previous slim file if present."""
    path = OUT
    if not path.exists():
        # fallback defaults from prior extract
        return {
            "gRoxanneBossPool": (12, 15), "gBrawlyBossPool": (16, 19),
            "gWattsonBossPool": (21, 24), "gFlanneryBossPool": (25, 29),
            "gNormanBossPool": (28, 31), "gWinonaBossPool": (30, 33),
            "gTateAndLizaBossPool": (41, 42), "gJuanBossPool": (42, 46),
            "gSidneyBossPool": (47, 49), "gPhoebeBossPool": (49, 51),
            "gGlaciaBossPool": (51, 53), "gDrakeBossPool": (53, 53),
            "gWallaceBossPool": (56, 58), "gRivalBossPool": (18, 18),
            "gWallyBossPool": (43, 43), "gArchieBossPool": (41, 43),
            "gMaxieBossPool": (24, 25), "gMattBossPool": (34, 34),
            "gShellyBossPool": (28, 28), "gTabithaBossPool": (20, 22),
            "gStevenBossPool": (76, 78), "gBrockBossPool": (12, 15),
            "gMistyBossPool": (18, 21), "gLtSurgeBossPool": (21, 24),
            "gErikaBossPool": (24, 27), "gKogaBossPool": (30, 33),
            "gSabrinaBossPool": (33, 36), "gBlaineBossPool": (36, 39),
            "gGiovanniBossPool": (30, 35), "gLoreleiBossPool": (48, 52),
            "gBrunoKantoBossPool": (48, 52), "gAgathaBossPool": (50, 54),
            "gLanceKantoBossPool": (52, 56), "gRivalKantoBossPool": (18, 18),
            "gChampionKantoBossPool": (50, 50),
        }
    text = path.read_text(encoding="utf-8")
    out = {}
    for name in ORDER:
        m = re.search(
            rf"const struct BossRosterPool {name}\s*=\s*\{{[^}}]*?\.normalLevel\s*=\s*(\d+),\s*\.aceLevel\s*=\s*(\d+),",
            text,
            re.S,
        )
        if m:
            out[name] = (int(m.group(1)), int(m.group(2)))
    return out


def none_band() -> str:
    return """            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }"""


def ace_entry(family: str) -> str:
    bands = ",\n".join([none_band()] * 4)
    return f"""        {{
            .family = {family},
            .bands = {{
{bands}
            }},
        }}"""


def emit_pool(name: str, normal: int, ace: int) -> str:
    theme = THEME[name]
    label = COMMENT.get(name, name)
    if name in RIVAL_STARTERS:
        families = list(RIVAL_STARTERS[name]) + ["SPECIES_NONE"] * 5
    else:
        stock = STOCK[name]
        families = [stock] + ["SPECIES_NONE"] * 7
    aces = ",\n".join(ace_entry(f) for f in families)
    return f"""// - KKKK - Boss Roster - {label}
const struct BossRosterPool {name} =
{{
    .normalLevel = {normal},
    .aceLevel = {ace},
    .viableTypes = {theme},
    .aces =
    {{
{aces}
    }},
}};
"""


def main():
    levels = load_levels()
    parts = [
        "/* Slim boss roster pools — included from boss_roster.c */",
        "/* Per-band: moves, item, abilityNum, forcedSpecies (NONE = family + evo). */",
        "/* Includes below help VS Code IntelliSense when editing this file alone. */",
        "",
        '#include "boss_roster.h"',
        '#include "constants/species.h"',
        '#include "constants/moves.h"',
        '#include "constants/items.h"',
        '#include "constants/wild_families.h"',
        "",
    ]
    for name in ORDER:
        normal, ace = levels[name]
        parts.append(emit_pool(name, normal, ace))
        parts.append("")
    OUT.write_text("\n".join(parts), encoding="utf-8")
    print(f"wrote {OUT} ({len(ORDER)} pools)")


if __name__ == "__main__":
    main()
