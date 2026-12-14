#!/usr/bin/env python3
"""Remap donor wild_zones.h onto Tuxedo MAP_* ids by map name.

Parses expansion wild_zones.h entries (MAP_* macros), resolves each map's
name from donor data/maps/*/map.json, then matches Tuxedo data/maps by name.

Kanto preference: *_Frlg folders → MAP_* without _Frlg, or with _FRLG when
that is what Tuxedo uses.

Drops Johto-only maps. Keeps Hoenn + Kanto + Sevii (when present in the donor
sheet). Writes src/data/wild_zones.h and prints remap/drop stats.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path

DONOR_DEFAULT = Path("/home/joshl08/pokeemerald-expansion/pokeemerald-expansion")
TUX_DEFAULT = Path("/home/joshl08/Pokemon-Tuxedo")

MAP_ASSIGN_RE = re.compile(
    r"\{[ \t]*\.map[ \t]*=[ \t]*(MAP_[A-Z0-9_]+)\s*,?\s*(?://[^\n]*)?\n"
)
# Alternate numeric form: .mapGroup = X, .mapNum = Y  (or MAP_GROUP/MAP_NUM macros)
MAP_GROUP_NUM_RE = re.compile(
    r"\{[ \t]*\n?\s*\.mapGroup\s*=\s*(?:MAP_GROUP\((MAP_[A-Z0-9_]+)\)|(\d+))\s*,\s*"
    r"\.mapNum\s*=\s*(?:MAP_NUM\((MAP_[A-Z0-9_]+)\)|(\d+))",
    re.MULTILINE,
)
SECTION_RE = re.compile(r"^// (Hoenn|FireRed|LeafGreen|Johto|Sevii|Kanto)\s*$", re.M)


def load_map_index(maps_root: Path) -> dict:
    """Return lookup structures for a project's data/maps tree."""
    by_id: dict[str, list[tuple[str, str]]] = {}
    by_name: dict[str, list[tuple[str, str]]] = {}
    by_folder: dict[str, tuple[str, str]] = {}
    ids: set[str] = set()

    if not maps_root.is_dir():
        raise SystemExit(f"maps root missing: {maps_root}")

    for folder in sorted(maps_root.iterdir()):
        if not folder.is_dir():
            continue
        mj = folder / "map.json"
        if not mj.exists():
            continue
        try:
            data = json.loads(mj.read_text(encoding="utf-8"))
        except Exception as exc:
            print(f"warn: skip {mj}: {exc}", file=sys.stderr)
            continue
        mid = data.get("id")
        name = data.get("name") or folder.name
        if not mid:
            continue
        ids.add(mid)
        by_folder[folder.name] = (mid, name)
        by_id.setdefault(mid, []).append((folder.name, name))
        by_name.setdefault(name, []).append((folder.name, mid))

    return {
        "by_id": by_id,
        "by_name": by_name,
        "by_folder": by_folder,
        "ids": ids,
    }


def is_johto_folder(folder: str) -> bool:
    return folder.endswith("_Johto") or folder.endswith("_Hns") or "_Johto" in folder


def is_johto_map_id(map_id: str) -> bool:
    return map_id.endswith("_JOHTO") or "_JOHTO_" in map_id or map_id.endswith("_HNS") or "_HNS_" in map_id


def is_frlg_folder(folder: str) -> bool:
    return folder.endswith("_Frlg") or "_Frlg" in folder


def prefer_folder(candidates: list[tuple[str, str]], want_frlg: bool) -> tuple[str, str] | None:
    """Pick best (folder, name_or_id) from candidates."""
    if not candidates:
        return None
    if want_frlg:
        frlg = [c for c in candidates if is_frlg_folder(c[0])]
        if frlg:
            return frlg[0]
    non_johto = [c for c in candidates if not is_johto_folder(c[0])]
    if non_johto:
        return non_johto[0]
    return candidates[0]


def donor_name_for_map(donor: dict, map_id: str) -> tuple[str | None, str | None]:
    """Return (folder, name) for a donor MAP_* id."""
    entries = donor["by_id"].get(map_id, [])
    if not entries:
        return None, None
    # Prefer Frlg when both exist; never prefer Johto when alternatives exist
    frlg = [e for e in entries if is_frlg_folder(e[0])]
    non_johto = [e for e in entries if not is_johto_folder(e[0])]
    chosen = (frlg or non_johto or entries)[0]
    return chosen[0], chosen[1]


def resolve_tux_map_id(tux: dict, donor_folder: str | None, donor_name: str | None, donor_map_id: str) -> str | None:
    """Map a donor map onto a Tuxedo MAP_* id by name / Frlg rules."""
    if donor_map_id and is_johto_map_id(donor_map_id):
        return None
    if donor_folder and is_johto_folder(donor_folder):
        return None

    names_to_try: list[str] = []
    folders_to_try: list[str] = []

    if donor_name:
        names_to_try.append(donor_name)
        if donor_name.endswith("_Frlg"):
            names_to_try.append(donor_name[: -len("_Frlg")])
        elif not donor_name.endswith("_Johto"):
            names_to_try.append(donor_name + "_Frlg")

    if donor_folder:
        folders_to_try.append(donor_folder)
        if donor_folder.endswith("_Frlg"):
            folders_to_try.append(donor_folder[: -len("_Frlg")])
        elif not donor_folder.endswith("_Johto"):
            folders_to_try.append(donor_folder + "_Frlg")

    # 1) Exact folder match, prefer *_Frlg
    for folder in folders_to_try:
        if folder in tux["by_folder"]:
            mid, _ = tux["by_folder"][folder]
            if not is_johto_map_id(mid):
                return mid

    # 2) Name match; for Kanto-ish names prefer *_Frlg folder's id
    for name in names_to_try:
        cands = tux["by_name"].get(name, [])
        # Also match folders whose name equals this string
        if name in tux["by_folder"]:
            mid, _ = tux["by_folder"][name]
            if not is_johto_map_id(mid):
                return mid
        pick = prefer_folder([(f, mid) for f, mid in cands], want_frlg=name.endswith("_Frlg") or name + "_Frlg" in tux["by_folder"])
        if pick:
            folder, mid = pick
            if is_johto_folder(folder) or is_johto_map_id(mid):
                continue
            return mid

    # 3) Direct id if Tuxedo defines it and it is not Johto
    if donor_map_id in tux["ids"] and not is_johto_map_id(donor_map_id):
        # Prefer Frlg folder's id when donor id has multiple Tuxedo folders
        cands = tux["by_id"].get(donor_map_id, [])
        pick = prefer_folder([(f, n) for f, n in cands], want_frlg=True)
        if pick and is_johto_folder(pick[0]):
            return None
        return donor_map_id

    return None


def split_zone_blocks(array_body: str) -> list[str]:
    """Split gWildZones array body into top-level `{ ... },` zone blocks."""
    blocks: list[str] = []
    i = 0
    n = len(array_body)
    while i < n:
        while i < n and array_body[i] in " \t\r\n":
            i += 1
        if i >= n:
            break
        # Preserve section comments as their own "blocks"
        if array_body.startswith("//", i):
            end = array_body.find("\n", i)
            if end < 0:
                end = n
            else:
                end += 1
            blocks.append(array_body[i:end].rstrip() + "\n")
            i = end
            continue
        if array_body[i] != "{":
            # trailing junk
            break
        depth = 0
        j = i
        while j < n:
            ch = array_body[j]
            if ch == "{":
                depth += 1
            elif ch == "}":
                depth -= 1
                if depth == 0:
                    j += 1
                    while j < n and array_body[j] in " \t":
                        j += 1
                    if j < n and array_body[j] == ",":
                        j += 1
                    while j < n and array_body[j] in " \t":
                        j += 1
                    if j < n and array_body[j] == "\n":
                        j += 1
                    blocks.append(array_body[i:j])
                    i = j
                    break
            j += 1
        else:
            raise SystemExit("unterminated wild zone block")
    return blocks


def extract_map_id(block: str) -> str | None:
    m = re.search(r"\.map\s*=\s*(MAP_[A-Z0-9_]+)", block)
    if m:
        return m.group(1)
    m = MAP_GROUP_NUM_RE.search(block)
    if m:
        return m.group(1) or m.group(3)
    return None


def rewrite_map_id(block: str, new_id: str) -> str:
    block = re.sub(r"(\.map\s*=\s*)MAP_[A-Z0-9_]+", r"\1" + new_id, block, count=1)
    return block


def remap(donor_root: Path, tux_root: Path, out_path: Path) -> dict:
    donor = load_map_index(donor_root / "data/maps")
    tux = load_map_index(tux_root / "data/maps")

    src = (donor_root / "src/data/wild_zones.h").read_text(encoding="utf-8")
    m = re.search(
        r"(?s)(.*?const struct WildZoneInfo gWildZones\[\]\s*=\s*\{\n)(.*)(\n\};\nconst u32 gWildZoneCount.*)",
        src,
    )
    if not m:
        # tolerate missing trailing newline variants
        m = re.search(
            r"(?s)(.*?const struct WildZoneInfo gWildZones\[\]\s*=\s*\{\n)(.*)(\n\};.*)",
            src,
        )
    if not m:
        raise SystemExit("could not locate gWildZones array in donor wild_zones.h")

    preamble, body, suffix = m.group(1), m.group(2), m.group(3)
    # Ensure suffix ends with gWildZoneCount line
    if "gWildZoneCount" not in suffix:
        suffix = "\n};\nconst u32 gWildZoneCount = ARRAY_COUNT(gWildZones);\n"

    blocks = split_zone_blocks(body)

    current_section = "Hoenn"
    kept_blocks: list[str] = []
    stats = {
        "total": 0,
        "kept": 0,
        "remapped": 0,
        "same": 0,
        "dropped_johto": 0,
        "dropped_unresolved": 0,
        "dropped_by_section": {},
        "remaps": [],
        "drops": [],
    }

    for block in blocks:
        section_hit = SECTION_RE.match(block.strip() + ("\n" if not block.endswith("\n") else ""))
        if block.lstrip().startswith("//") and SECTION_RE.match(block.lstrip()):
            sec = SECTION_RE.match(block.lstrip()).group(1)
            current_section = sec
            # Skip emitting Johto section header if empty later; emit others
            if sec == "Johto":
                # still record section but don't keep header unless we keep maps
                kept_blocks.append("// Johto (dropped — not in Tuxedo Stage 1)\n")
            else:
                kept_blocks.append(block if block.endswith("\n") else block + "\n")
            continue

        if block.lstrip().startswith("//"):
            kept_blocks.append(block if block.endswith("\n") else block + "\n")
            continue

        map_id = extract_map_id(block)
        if not map_id:
            kept_blocks.append(block)
            continue

        stats["total"] += 1
        donor_folder, donor_name = donor_name_for_map(donor, map_id)

        # Section / name Johto drop
        if current_section == "Johto" or is_johto_map_id(map_id) or (donor_folder and is_johto_folder(donor_folder)):
            stats["dropped_johto"] += 1
            stats["dropped_by_section"][current_section] = stats["dropped_by_section"].get(current_section, 0) + 1
            stats["drops"].append((map_id, "johto", donor_folder, donor_name))
            continue

        new_id = resolve_tux_map_id(tux, donor_folder, donor_name, map_id)
        if not new_id:
            stats["dropped_unresolved"] += 1
            stats["dropped_by_section"][current_section] = stats["dropped_by_section"].get(current_section, 0) + 1
            stats["drops"].append((map_id, "unresolved", donor_folder, donor_name))
            continue

        stats["kept"] += 1
        if new_id != map_id:
            stats["remapped"] += 1
            stats["remaps"].append((map_id, new_id, donor_name, donor_folder))
            block = rewrite_map_id(block, new_id)
        else:
            stats["same"] += 1

        if not block.endswith("\n"):
            block += "\n"
        kept_blocks.append(block)

    # Drop empty Johto placeholder if we want a clean file — keep a short note
    out_body = "".join(kept_blocks)
    # Clean double blank lines a bit
    out_body = re.sub(r"\n{3,}", "\n\n", out_body)

    # Rebuild suffix cleanly
    out_text = preamble + out_body.rstrip() + "\n};\nconst u32 gWildZoneCount = ARRAY_COUNT(gWildZones);\n"
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(out_text, encoding="utf-8")
    return stats


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--donor", type=Path, default=DONOR_DEFAULT)
    ap.add_argument("--tux", type=Path, default=TUX_DEFAULT)
    ap.add_argument(
        "--out",
        type=Path,
        default=None,
        help="Output path (default: <tux>/src/data/wild_zones.h)",
    )
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()
    out = args.out or (args.tux / "src/data/wild_zones.h")
    if args.dry_run:
        out = Path("/tmp/wild_zones_remapped.h")

    stats = remap(args.donor, args.tux, out)
    print(f"Wrote {out}")
    print(
        f"zones: total={stats['total']} kept={stats['kept']} "
        f"same={stats['same']} remapped={stats['remapped']} "
        f"dropped_johto={stats['dropped_johto']} dropped_unresolved={stats['dropped_unresolved']}"
    )
    if stats["dropped_by_section"]:
        print("dropped by section:", stats["dropped_by_section"])
    if stats["remaps"]:
        print(f"remaps ({len(stats['remaps'])}):")
        for old, new, name, folder in stats["remaps"][:40]:
            print(f"  {old} -> {new}  ({folder} / {name})")
        if len(stats["remaps"]) > 40:
            print(f"  ... {len(stats['remaps']) - 40} more")
    # Persist stats for the agent summary
    stats_path = args.tux / "tools/_remap_wild_zones_stats.json"
    try:
        import json as _json

        slim = {k: v for k, v in stats.items() if k not in ("remaps", "drops")}
        slim["remap_sample"] = stats["remaps"][:20]
        slim["drop_sample"] = stats["drops"][:20]
        stats_path.write_text(_json.dumps(slim, indent=2) + "\n", encoding="utf-8")
        print(f"stats: {stats_path}")
    except Exception:
        pass
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
