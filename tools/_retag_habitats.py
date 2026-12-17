#!/usr/bin/env python3
"""Convert wild_families.h / wild_zones.h from H_* to X_/B_/C_* three-layer tags."""
from __future__ import annotations

import re
from pathlib import Path

ROOT = Path("/home/joshl08/Pokemon-Tuxedo")
FAMILIES = ROOT / "src/data/wild_families.h"
ZONES = ROOT / "src/data/wild_zones.h"

OLD_H = {
    "H_NONE": 0,
    "H_CAVE": 1 << 0,
    "H_HOT": 1 << 1,
    "H_COLD": 1 << 2,
    "H_DARK": 1 << 3,
    "H_SUNNY": 1 << 4,
    "H_WATER": 1 << 5,
    "H_LAND": 1 << 6,
    "H_FOREST": 1 << 7,
    "H_SAFARI": 1 << 8,
    "H_AIR": 1 << 9,
    "H_GRASS": 1 << 10,
    "H_WET": 1 << 11,
    "H_DRY": 1 << 12,
    "H_ROCKY": 1 << 13,
    "H_UNDERWATER": 1 << 14,
    "H_URBAN": 1 << 15,
}

BIOME_PRIO = [
    ("B_CAVE", 1 << 0),
    ("B_FOREST", 1 << 1),
    ("B_SAFARI", 1 << 2),
    ("B_ROCKY", 1 << 3),
    ("B_WATER", 1 << 4),
    ("B_URBAN", 1 << 5),
    ("B_GRASS", 1 << 6),
]


def parse_flags(expr: str) -> int:
    expr = expr.strip()
    if not expr or expr == "0":
        return 0
    bits = 0
    for part in re.split(r"\s*\|\s*", expr):
        part = part.strip()
        if not part or part == "0":
            continue
        if part not in OLD_H:
            raise ValueError(f"unknown flag {part} in {expr!r}")
        bits |= OLD_H[part]
    return bits


def fmt_flags(bits: int, mapping: list[tuple[str, int]], none: str = "0") -> str:
    names = [name for name, bit in mapping if bits & bit]
    return " | ".join(names) if names else none


def split_old(bits: int) -> tuple[int, int, int]:
    """Map old H_* bits into exclude / biome / climate."""
    exclude = 0
    biome = 0
    climate = 0

    if bits & OLD_H["H_LAND"]:
        exclude |= 1 << 0  # X_LAND
    if bits & OLD_H["H_AIR"]:
        exclude |= 1 << 1  # X_AIR
    if bits & OLD_H["H_UNDERWATER"]:
        exclude |= 1 << 2  # X_UNDERWATER

    if bits & OLD_H["H_CAVE"]:
        biome |= 1 << 0
    if bits & OLD_H["H_FOREST"]:
        biome |= 1 << 1
    if bits & OLD_H["H_SAFARI"]:
        biome |= 1 << 2
    if bits & OLD_H["H_ROCKY"]:
        biome |= 1 << 3
    if bits & OLD_H["H_WATER"]:
        biome |= 1 << 4
    if bits & OLD_H["H_URBAN"]:
        biome |= 1 << 5
    if bits & OLD_H["H_GRASS"]:
        biome |= 1 << 6

    if bits & OLD_H["H_WET"]:
        climate |= 1 << 0
    if bits & OLD_H["H_DRY"]:
        climate |= 1 << 1
    if bits & OLD_H["H_SUNNY"]:
        climate |= 1 << 2
    if bits & OLD_H["H_DARK"]:
        climate |= 1 << 3
    if bits & OLD_H["H_HOT"]:
        climate |= 1 << 4
    if bits & OLD_H["H_COLD"]:
        climate |= 1 << 5

    return exclude, biome, climate


def normalize_family(exclude: int, biome: int, climate: int, types: int) -> tuple[int, int, int]:
    X_LAND, X_AIR, X_UNDERWATER = 1 << 0, 1 << 1, 1 << 2
    B_WATER, B_GRASS = 1 << 4, 1 << 6
    C_WET, C_DRY = 1 << 0, 1 << 1
    C_SUNNY, C_DARK = 1 << 2, 1 << 3
    C_HOT, C_COLD = 1 << 4, 1 << 5
    F_WATER, F_FLYING, F_FIRE, F_ICE = 1 << 11, 1 << 2, 1 << 10, 1 << 15

    # Exclude channel: underwater XOR land-channel (air may pair with land).
    if exclude & X_UNDERWATER:
        exclude = X_UNDERWATER
    elif not (exclude & (X_LAND | X_AIR)):
        # Infer from types/biomes.
        if types & F_WATER and (biome & B_WATER) and not (exclude & X_LAND):
            # Water-typed with water biome and no land tag → underwater-bound.
            if not (types & F_FLYING):
                exclude = X_UNDERWATER
            else:
                exclude = X_AIR
        else:
            exclude = X_LAND
            if types & F_FLYING:
                exclude |= X_AIR

    # Pure waterbound cleanup: Squirtle-class (water type, water/wet, no land/air/flying).
    if (types & F_WATER) and not (types & F_FLYING) and not (exclude & X_LAND) and not (exclude & X_AIR):
        if biome & B_WATER or climate & C_WET:
            exclude = X_UNDERWATER

    # If still land+underwater somehow, prefer underwater for water types else land.
    if (exclude & X_LAND) and (exclude & X_UNDERWATER):
        if types & F_WATER:
            exclude = X_UNDERWATER
        else:
            exclude &= ~X_UNDERWATER

    # Biome: need ≥1; drop GRASS when other biomes exist (keep ≤3 preferring specifics).
    if biome == 0:
        if exclude & X_UNDERWATER:
            biome = B_WATER
        else:
            biome = B_GRASS
    else:
        specifics = biome & ~B_GRASS
        if specifics:
            # Keep up to 3 specific biomes; drop grass.
            kept = 0
            biome = 0
            for name, bit in BIOME_PRIO:
                if bit == B_GRASS:
                    continue
                if specifics & bit:
                    biome |= bit
                    kept += 1
                    if kept >= 3:
                        break
        # commons may keep grass alone or with urban
        if biome == 0:
            biome = B_GRASS

    # Climate wet xor dry
    if (climate & C_WET) and (climate & C_DRY):
        climate &= ~C_DRY if (exclude & X_UNDERWATER or biome & B_WATER) else ~C_WET
    if not (climate & (C_WET | C_DRY)):
        if exclude & X_UNDERWATER or biome & B_WATER:
            climate |= C_WET
        else:
            climate |= C_DRY

    # Sunny/Dark: allow both; if neither, infer
    if not (climate & (C_SUNNY | C_DARK)):
        if biome & (1 << 0):  # cave
            climate |= C_DARK
        else:
            climate |= C_SUNNY

    # Hot xor cold
    if (climate & C_HOT) and (climate & C_COLD):
        climate &= ~C_COLD if (types & F_FIRE) else ~C_HOT
    # mild = neither is fine

    # Fire prefers hot if neither set and dry/sunny rocky/safari
    if (types & F_FIRE) and not (climate & (C_HOT | C_COLD)):
        climate |= C_HOT
    if (types & F_ICE) and not (climate & (C_HOT | C_COLD)):
        climate |= C_COLD

    return exclude, biome, climate


def convert_families(text: str) -> str:
    header = '''// OOOO - Wild Families
// Wild family sheet (Exclude / Biome / Climate).
//
// spawn     Family namesake / default wild form.
// exclude   X_LAND and/or X_AIR, or X_UNDERWATER (channel veto vs zone.exclude).
// biome     B_* positive tags; need ≥1 shared with the zone (ideally ≤3; prefer not B_GRASS).
// climate   C_WET xor C_DRY; C_SUNNY and/or C_DARK; C_HOT xor C_COLD xor neither (mild).
// tier      T_1..T_7 rarity / legend bands.
// types     Ice lever only for now (habitat rolls ignore).
// forms / stageForms  unchanged.
//
'''
    # Strip old header through include
    m = re.search(r'#include "constants/wild_families.h"', text)
    if not m:
        raise SystemExit("families: missing include")
    rest = text[m.end():]

    def repl_entry(match: re.Match) -> str:
        full = match.group(0)
        spawn = match.group(1)
        habitat_expr = match.group(2)
        tier = match.group(3)
        types_expr = match.group(4)
        tail = match.group(5)

        bits = parse_flags(habitat_expr)
        types_bits = 0
        # types are F_* — don't parse into OLD_H; leave expression as-is
        exclude, biome, climate = split_old(bits)

        # Parse types for heuristics only
        for part in re.split(r"\s*\|\s*", types_expr.strip()):
            part = part.strip()
            # TYPE enum order in wild_families.h F_* uses TYPE_* shifts — approximate via names
            pass

        # Heuristic type bits from names in expression
        tbits = 0
        type_map = {
            "F_NORMAL": 1 << 0, "F_FIGHTING": 1 << 1, "F_FLYING": 1 << 2, "F_POISON": 1 << 3,
            "F_GROUND": 1 << 4, "F_ROCK": 1 << 5, "F_BUG": 1 << 6, "F_GHOST": 1 << 7,
            "F_STEEL": 1 << 8, "F_FIRE": 1 << 10, "F_WATER": 1 << 11, "F_GRASS": 1 << 12,
            "F_ELECTRIC": 1 << 13, "F_PSYCHIC": 1 << 14, "F_ICE": 1 << 15, "F_DRAGON": 1 << 16,
            "F_DARK": 1 << 17, "F_FAIRY": 1 << 18,
        }
        # Actually TYPE_FIRE is not bit 10 in enum - F_FIRE = (1u << TYPE_FIRE).
        # For heuristics we only need WATER/FLYING/FIRE/ICE presence by name.
        has_water = "F_WATER" in types_expr
        has_flying = "F_FLYING" in types_expr
        has_fire = "F_FIRE" in types_expr
        has_ice = "F_ICE" in types_expr
        tbits = 0
        if has_flying:
            tbits |= 1 << 2
        if has_fire:
            tbits |= 1 << 10
        if has_water:
            tbits |= 1 << 11
        if has_ice:
            tbits |= 1 << 15

        exclude, biome, climate = normalize_family(exclude, biome, climate, tbits)

        excl_s = fmt_flags(exclude, [("X_LAND", 1), ("X_AIR", 2), ("X_UNDERWATER", 4)], "X_NONE")
        biome_s = fmt_flags(biome, BIOME_PRIO, "B_NONE")
        clim_s = fmt_flags(
            climate,
            [("C_WET", 1), ("C_DRY", 2), ("C_SUNNY", 4), ("C_DARK", 8), ("C_HOT", 16), ("C_COLD", 32)],
            "C_NONE",
        )

        return (
            f"{{ .spawn = {spawn},\n"
            f"        .exclude = {excl_s},\n"
            f"        .biome = {biome_s},\n"
            f"        .climate = {clim_s},\n"
            f"        .tier = {tier},\n"
            f"        .types = {types_expr},{tail}\n"
            f"    }},"
        )

    # Match family entries with .habitat =
    pattern = re.compile(
        r"\{\s*\.spawn\s*=\s*(SPECIES_[A-Z0-9_]+)\s*,\s*"
        r"\.habitat\s*=\s*([^,]+?)\s*,\s*"
        r"\.tier\s*=\s*(T_[0-7])\s*,\s*"
        r"\.types\s*=\s*([^,]+?)\s*,"
        r"(.*?)\n\s*\},",
        re.S,
    )

    new_rest, n = pattern.subn(repl_entry, rest)
    if n < 500:
        raise SystemExit(f"families: only converted {n} entries")

    return header + '#include "constants/wild_families.h"' + new_rest


def pick_zone_biome(biome_bits: int, kind: str) -> int:
    """Prefer a single biome for a zone pool."""
    if kind in ("water", "fishing"):
        return 1 << 4  # B_WATER
    for name, bit in BIOME_PRIO:
        if name == "B_GRASS":
            continue
        if biome_bits & bit:
            return bit
    if biome_bits & (1 << 6):
        return 1 << 6
    return 1 << 6  # grass catch-all


def normalize_zone_climate(climate: int, kind: str, biome: int, map_name: str) -> int:
    C_WET, C_DRY = 1 << 0, 1 << 1
    C_SUNNY, C_DARK = 1 << 2, 1 << 3
    C_HOT, C_COLD = 1 << 4, 1 << 5

    upper = map_name.upper()

    if kind in ("water", "fishing"):
        climate = (climate & ~(C_WET | C_DRY)) | C_WET
    else:
        if (climate & C_WET) and (climate & C_DRY):
            climate &= ~C_DRY
        if not (climate & (C_WET | C_DRY)):
            # land on wet routes often had H_WET in old habitats via split_old
            climate |= C_DRY

    # Sunny / Dark
    if biome == (1 << 0) or "CAVE" in upper or "UNDERGROUND" in upper or "VICTORY_ROAD" in upper:
        climate = (climate & ~(C_SUNNY | C_DARK)) | C_DARK
    elif (climate & C_SUNNY) and (climate & C_DARK):
        climate &= ~C_DARK
    elif not (climate & (C_SUNNY | C_DARK)):
        climate |= C_SUNNY

    # Hot / Cold by map name discernment
    hot_keys = ("DESERT", "MT_CHIMNEY", "LAVARIDGE", "MT_EMBER", "FIERY", "MAGMA", "VOLCANO", "CINNABAR", "HEAT")
    cold_keys = ("SHOAL", "ICE", "FROST", "SNOW", "ARTICUNO", "COLD")
    if any(k in upper for k in hot_keys):
        climate = (climate & ~(C_HOT | C_COLD)) | C_HOT
    elif any(k in upper for k in cold_keys):
        climate = (climate & ~(C_HOT | C_COLD)) | C_COLD
    else:
        # mild: strip hot/cold unless already exclusive
        if (climate & C_HOT) and (climate & C_COLD):
            climate &= ~C_COLD
        # leave mild as neither for generic routes
        if "CAVE" not in upper and not any(k in upper for k in hot_keys + cold_keys):
            # keep hot only if explicitly from old tags on desert-like; else mild
            if not any(k in upper for k in hot_keys):
                climate &= ~(C_HOT | C_COLD)

    return climate


def zone_exclude_for_kind(kind: str, biome: int, old_excl: int, map_name: str) -> int:
    X_LAND, X_AIR, X_UNDERWATER = 1 << 0, 1 << 1, 1 << 2
    upper = map_name.upper()

    if kind == "fishing":
        return X_LAND | X_AIR
    if kind == "water":
        excl = X_LAND
        # underwater-ish: also exclude air
        if "UNDERWATER" in upper or "DIVE" in upper:
            excl |= X_AIR
        return excl
    # land / rock
    excl = X_UNDERWATER
    if biome == (1 << 0) or "CAVE" in upper or "UNDERGROUND" in upper or "VICTORY_ROAD" in upper:
        excl |= X_AIR
    if "INTERIOR" in upper or "GYM" in upper or "BUILDING" in upper:
        excl |= X_AIR
    # preserve old air exclude if present
    if old_excl & OLD_H["H_AIR"]:
        excl |= X_AIR
    return excl


def convert_zones(text: str) -> str:
    header = '''//
// Wild zone sheet (Exclude / Biome / Climate).
//
// One block is one map. Hoenn first, then FireRed. LeafGreen shares Kanto maps.
//
// exclude       X_* channel vetoes (required). Land/rock: X_UNDERWATER;
//               water: X_LAND; fishing: X_LAND|X_AIR; caves/interiors: +X_AIR.
// biome         Prefer one B_* (Cave/Forest/Safari/Rocky/Water/Urban/Grass).
// climate       C_WET xor C_DRY; C_SUNNY xor C_DARK; C_HOT or C_COLD or neither.
// types         Ice lever (ignored by habitat rolls for now).
// excludeTypes  Ice lever type veto (ignored for now).
// minLevel / maxLevel / encounterRate  unchanged.
//
#include "constants/wild_zones.h"
'''
    m = re.search(r"const struct WildZoneInfo gWildZones\[\]\s*=", text)
    if not m:
        raise SystemExit("zones: missing array")
    # Keep from array start through gWildZoneCount line
    body = text[m.start():]
    count_m = re.search(r"const u32 gWildZoneCount\s*=\s*ARRAY_COUNT\(gWildZones\);", body)
    if not count_m:
        raise SystemExit("zones: missing count")
    body = body[: count_m.end()]

    current_map = "MAP_UNKNOWN"

    def convert_pool(kind: str, map_name: str, inner: str) -> str:
        hab = re.search(r"\.habitats\s*=\s*([^,]+),", inner)
        types = re.search(r"\.types\s*=\s*([^,]+),", inner)
        excl = re.search(r"\.exclude\s*=\s*EXCLUDE\(([^,]+),\s*([^)]+)\),", inner)
        minl = re.search(r"\.minLevel\s*=\s*(\d+),", inner)
        maxl = re.search(r"\.maxLevel\s*=\s*(\d+),", inner)
        rate = re.search(r"\.encounterRate\s*=\s*(\d+),", inner)
        if not (hab and types and minl and maxl and rate):
            raise ValueError(f"bad pool on {map_name} {kind}: {inner[:120]!r}")

        bits = parse_flags(hab.group(1))
        _, biome_bits, climate_bits = split_old(bits)
        old_excl = 0
        excl_types = "0"
        if excl:
            old_excl = parse_flags(excl.group(1))
            excl_types = excl.group(2).strip()

        biome = pick_zone_biome(biome_bits, kind)
        climate = normalize_zone_climate(climate_bits, kind, biome, map_name)
        if kind == "land" and (bits & OLD_H["H_WET"]):
            climate = (climate & ~((1 << 0) | (1 << 1))) | (1 << 0)

        exclude = zone_exclude_for_kind(kind, biome, old_excl, map_name)

        excl_s = fmt_flags(exclude, [("X_LAND", 1), ("X_AIR", 2), ("X_UNDERWATER", 4)], "X_NONE")
        biome_s = fmt_flags(biome, BIOME_PRIO, "B_GRASS")
        clim_s = fmt_flags(
            climate,
            [("C_WET", 1), ("C_DRY", 2), ("C_SUNNY", 4), ("C_DARK", 8), ("C_HOT", 16), ("C_COLD", 32)],
            "C_NONE",
        )

        return (
            f"\n.exclude = {excl_s},"
            f"\n.biome = {biome_s},"
            f"\n.climate = {clim_s},"
            f"\n.types = {types.group(1).strip()},"
            f"\n.excludeTypes = {excl_types},"
            f"\n.minLevel = {minl.group(1)},"
            f"\n.maxLevel = {maxl.group(1)},"
            f"\n.encounterRate = {rate.group(1)},\n"
        )

    def zone_repl(m: re.Match) -> str:
        kind = m.group(1)
        inner = m.group(2)
        return f".{kind} = ZONE({convert_pool(kind, current_map, inner)}),"

    parts = re.split(r"(\{\s*\.map\s*=\s*MAP_[A-Z0-9_]+)", body)
    rebuilt: list[str] = [parts[0]]
    i = 1
    while i < len(parts):
        map_header = parts[i]
        content = parts[i + 1] if i + 1 < len(parts) else ""
        mm = re.search(r"MAP_[A-Z0-9_]+", map_header)
        current_map = mm.group(0) if mm else "MAP_UNKNOWN"
        content2 = re.sub(
            r"\.(land|water|fishing|rock)\s*=\s*ZONE\((.*?)\n\),",
            zone_repl,
            content,
            flags=re.S,
        )
        rebuilt.append(map_header)
        rebuilt.append(content2)
        i += 2

    return header + "".join(rebuilt)


def main() -> None:
    # Families may already be converted; only convert if still on .habitat
    fam = FAMILIES.read_text()
    if ".habitat" in fam:
        FAMILIES.write_text(convert_families(fam))
        print(f"families: wrote {FAMILIES}")
    else:
        print("families: already converted, skip")

    zones = ZONES.read_text()
    if ".habitats" not in zones:
        raise SystemExit("zones: expected pristine .habitats file (git checkout first)")
    ZONES.write_text(convert_zones(zones))
    print(f"zones: wrote {ZONES}")


if __name__ == "__main__":
    main()
