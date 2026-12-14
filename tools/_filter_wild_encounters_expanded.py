#!/usr/bin/env python3
"""Filter wild_encounters_expanded.json to maps that exist in Tuxedo.

Drops Johto / _HNS / missing MAP_* rows. Keeps Hoenn + Kanto + Sevii.
"""

from __future__ import annotations

import json
import re
import sys
from pathlib import Path

TUX = Path("/home/joshl08/Pokemon-Tuxedo")


def main() -> int:
    mg = (TUX / "include/constants/map_groups.h").read_text(encoding="utf-8")
    tux_maps = set(re.findall(r"\bMAP_[A-Z0-9_]+\b", mg))

    path = TUX / "src/data/wild_encounters_expanded.json"
    data = json.loads(path.read_text(encoding="utf-8"))

    kept = dropped = 0
    for group in data.get("wild_encounter_groups", []):
        enc = group.get("encounters")
        if not isinstance(enc, list):
            continue
        new_enc = []
        for row in enc:
            mid = row.get("map")
            if not mid:
                new_enc.append(row)
                continue
            if mid not in tux_maps or mid.endswith("_JOHTO") or mid.endswith("_HNS") or "_JOHTO_" in mid or "_HNS_" in mid:
                dropped += 1
                continue
            new_enc.append(row)
            kept += 1
        group["encounters"] = new_enc

    path.write_text(json.dumps(data, indent=2) + "\n", encoding="utf-8")
    print(f"filtered {path}: kept={kept} dropped={dropped}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
