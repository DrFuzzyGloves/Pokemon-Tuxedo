#!/usr/bin/env bash
set -euo pipefail
SRC=/home/joshl08/pokeemerald-expansion/pokeemerald-expansion
DST=/home/joshl08/Pokemon-Tuxedo

copy_one() {
  local f="$1"
  if [ -f "$SRC/$f" ]; then
    mkdir -p "$DST/$(dirname "$f")"
    cp -v "$SRC/$f" "$DST/$f"
  else
    echo "MISSING $f"
  fi
}

FILES=(
  src/gameplay_data.c
  include/gameplay_data.h
  include/constants/gameplay_data.h
  src/nuzlocke.c
  include/nuzlocke.h
  include/constants/nuzlocke.h
  src/boss_roster.c
  include/boss_roster.h
  src/enemy_rosters.c
  include/enemy_rosters.h
  include/constants/enemy_rosters.h
  src/legend_hunt.c
  include/legend_hunt.h
  src/player_level.c
  include/player_level.h
  src/player_shop.c
  include/player_shop.h
  include/constants/player_shop.h
  src/data/player_shop_catalog.h
  src/reset_system.c
  include/reset_system.h
  src/wild_zones.c
  include/constants/wild_zones.h
  src/wild_families.c
  include/wild_families.h
  include/constants/wild_families.h
  src/data/wild_families.h
  src/data/wild_zones.h
  src/player_skills_screen.c
  include/difficulty.h
  include/constants/difficulty.h
  src/difficulty.c
  src/option_menu.c
  include/option_menu.h
)

for f in "${FILES[@]}"; do
  copy_one "$f"
done

echo DONE
