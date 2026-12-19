#!/usr/bin/env python3
"""Generate slim unified boss_rosters.h from old 16-slot pools."""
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
    "gArchieBossPool": "F_WATER | F_DARK",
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

# Prefer iconic/signature ace when first-of-block is a filler-ish pick.
STOCK_OVERRIDE = {
    "gBrockBossPool": "SPECIES_ONIX",  # traditional gym ace
    "gRivalBossPool": "SPECIES_TREECKO",  # starter row 0; lock maps others later
    "gWallyBossPool": "SPECIES_RALTS",
    "gRivalKantoBossPool": "SPECIES_BULBASAUR",
    "gChampionKantoBossPool": "SPECIES_BULBASAUR",
}

ORDER = [
    "gRoxanneBossPool", "gBrawlyBossPool", "gWattsonBossPool", "gFlanneryBossPool",
    "gNormanBossPool", "gWinonaBossPool", "gTateAndLizaBossPool", "gJuanBossPool",
    "gSidneyBossPool", "gPhoebeBossPool", "gGlaciaBossPool", "gDrakeBossPool",
    "gWallaceBossPool", "gRivalBossPool", "gWallyBossPool", "gArchieBossPool",
    "gMaxieBossPool", "gMattBossPool", "gShellyBossPool", "gTabithaBossPool",
    "gStevenBossPool", "gBrockBossPool", "gMistyBossPool", "gLtSurgeBossPool",
    "gErikaBossPool", "gKogaBossPool", "gSabrinaBossPool", "gBlaineBossPool",
    "gGiovanniBossPool", "gLoreleiBossPool", "gBrunoKantoBossPool", "gAgathaBossPool",
    "gLanceKantoBossPool", "gRivalKantoBossPool", "gChampionKantoBossPool",
]


def extract_pools():
    text = "\n".join(
        (ROOT / p).read_text(encoding="utf-8", errors="replace")
        for p in ("src/boss_roster.c", "src/data/boss_rosters_kanto.h")
    )
    found = {}
    for name, body in re.findall(
        r"const struct BossRosterPool (g\w+BossPool)\s*=\s*\{(.*?)\n\};", text, re.S
    ):
        cores = re.findall(r"PACK_BOSS_CORE\((SPECIES_\w+),\s*\n\s*(\d+),", body)
        if name in ("gRivalBossPool", "gRivalKantoBossPool", "gChampionKantoBossPool"):
            fillers, aces = cores[:13], cores[13:]
        elif name == "gWallyBossPool":
            fillers, aces = cores[:15], cores[15:]
        else:
            fillers, aces = cores[:12], cores[12:]
        found[name] = {
            "normal": int(fillers[0][1]),
            "aceLevel": int(aces[0][1]),
            "stock": aces[0][0],
        }
    return found


def ace_stub(family: str) -> str:
    none_band = """            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
            }"""
    bands = ",\n".join([none_band] * 4)
    return f"""        {{
            .family = {family},
            .abilityNum = 0,
            .forcedStage = 0,
            .viableTypes = 0,
            .bands = {{
{bands}
            }},
        }}"""


def emit_pool(name: str, info: dict) -> str:
    stock = STOCK_OVERRIDE.get(name, info["stock"])
    theme = THEME[name]
    aces = [ace_stub(stock)] + [ace_stub("SPECIES_NONE")] * 7
    aces_joined = ",\n".join(aces)
    return f"""const struct BossRosterPool {name} =
{{
    .normalLevel = {info['normal']},
    .aceLevel = {info['aceLevel']},
    .viableTypes = {theme},
    .aces =
    {{
{aces_joined}
    }},
}};
"""


def main():
    found = extract_pools()
    missing = [n for n in ORDER if n not in found]
    if missing:
        raise SystemExit(f"missing pools: {missing}")

    parts = [
        "/* Slim boss roster pools — included from boss_roster.c */",
        "/* Stub: fill ability/moves/items/families; stock ace family + levels kept. */",
        "",
        '#include "constants/wild_families.h"',
        "",
    ]
    for name in ORDER:
        parts.append(emit_pool(name, found[name]))
        parts.append("")

    OUT.write_text("\n".join(parts), encoding="utf-8")
    print(f"wrote {OUT} ({len(ORDER)} pools)")


if __name__ == "__main__":
    main()
