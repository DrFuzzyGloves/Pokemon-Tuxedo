#!/usr/bin/env bash
set -euo pipefail
SRC=/home/joshl08/pokeemerald-expansion/pokeemerald-expansion
DST=/home/joshl08/Pokemon-Tuxedo

# Merge option constants into global.h constants via overlay of donor block
# Copy wild encounter constants wholesale (needed for O modes)
cp -v "$SRC/include/constants/wild_encounter.h" "$DST/include/constants/wild_encounter.h"
cp -v "$SRC/include/player_skills_screen.h" "$DST/include/player_skills_screen.h"

# Caps / wild encounter helpers often needed
# Copy expanded wild encounters json if present
if [ -f "$SRC/src/data/wild_encounters_expanded.json" ]; then
  cp -v "$SRC/src/data/wild_encounters_expanded.json" "$DST/src/data/wild_encounters_expanded.json"
fi

# Donor wild_encounter.c is heavily customized - keep a side copy for manual merge
mkdir -p "$DST/tools/port_donor"
cp -v "$SRC/src/wild_encounter.c" "$DST/tools/port_donor/wild_encounter.c"
cp -v "$SRC/include/constants/global.h" "$DST/tools/port_donor/constants_global.h"

# Patch constants/global.h options into Tuxedo with python
python3 - <<'PY'
from pathlib import Path
dst = Path("/home/joshl08/Pokemon-Tuxedo/include/constants/global.h")
donor = Path("/home/joshl08/Pokemon-Tuxedo/tools/port_donor/constants_global.h")
dtext = dst.read_text()
stext = donor.read_text()
# Extract OPTIONS_MUTE through OPTIONS_XP_CAP block from donor
import re
m = re.search(r"#define OPTIONS_MUTE_OFF.*?#define OPTIONS_XP_CAP_EXPERT\s+6\n", stext, re.S)
if not m:
    raise SystemExit("donor options block missing")
block = m.group(0)
if "OPTIONS_BATTLE_SPEED_CLASSIC" not in dtext:
    # Insert before enum Direction
    dtext = dtext.replace(
        "#define OPTIONS_BATTLE_STYLE_SHIFT 0\n#define OPTIONS_BATTLE_STYLE_SET 1\n",
        "#define OPTIONS_BATTLE_STYLE_SHIFT 0\n#define OPTIONS_BATTLE_STYLE_SET 1\n\n" + block + "\n",
    )
    dst.write_text(dtext)
    print("patched constants/global.h options")
else:
    print("constants/global.h already has battle speed")
PY

echo MORE_DONE
