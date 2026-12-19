#!/usr/bin/env python3
"""Extract stock ace + levels from old 16-slot boss pools for slim migration."""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
files = [
    ROOT / "src/boss_roster.c",
    ROOT / "src/data/boss_rosters_kanto.h",
]
text = "\n".join(p.read_text(encoding="utf-8", errors="replace") for p in files)
pools = re.findall(
    r"const struct BossRosterPool (g\w+BossPool)\s*=\s*\{(.*?)\n\};",
    text,
    re.S,
)
print(f"pools {len(pools)}")
for name, body in pools:
    cores = re.findall(r"PACK_BOSS_CORE\((SPECIES_\w+),\s*\n\s*(\d+),", body)
    n = len(cores)
    if n == 16:
        fillers, aces = cores[:12], cores[12:]
    elif n >= 4:
        # rival 13+3 or wally 15+1 — treat last (n-12 if n>=13 else 1) as aces
        if "Rival" in name or "Champion" in name:
            fillers, aces = cores[:13], cores[13:]
        elif "Wally" in name:
            fillers, aces = cores[:15], cores[15:]
        else:
            fillers, aces = cores[:-4], cores[-4:]
    else:
        print(f"{name}: BAD n={n}")
        continue
    print(
        f"{name}: n={n} normal={fillers[0][1]} aceLevel={aces[0][1]} "
        f"stock={aces[0][0]} aceCount={len(aces)}"
    )
