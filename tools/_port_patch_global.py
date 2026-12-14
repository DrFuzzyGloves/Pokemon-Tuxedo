#!/usr/bin/env python3
"""Patch Pokemon-Tuxedo include/global.h for Tuxedo systems SaveBlocks."""
from pathlib import Path

path = Path("/home/joshl08/Pokemon-Tuxedo/include/global.h")
text = path.read_text()

NUZ = """
struct NuzlockeSave
{
    u8 faint:2;             // YYYY1 NUZ_FAINT_*
    u8 wipe:2;              // NUZ_WIPE_*
    u8 catchClause:2;       // NUZ_CATCH_*
    u8 dupe:2;              // NUZ_DUPE_*
    u8 graceBallGot:1;
    u8 staticGift:2;        // NUZ_STATIC_*
    u8 shiny:2;             // NUZ_SHINY_*
    u8 grace:2;             // NUZ_GRACE_*
    u8 nickname:2;          // NUZ_NICK_*
    u8 resets:2;            // NUZ_RESET_*
    u8 graceRivalDone:1;
    u8 graceGymDone:1;
    u8 starterGot:1;
    u8 unused:2;
    u8 caughtCount;
    u16 caughtMaps[NUZ_CAUGHT_MAP_CAP];
};

"""

# Insert NuzlockeSave before SaveBlock3 if missing
if "struct NuzlockeSave" not in text:
    text = text.replace(
        "struct SaveBlock3\n{",
        NUZ + "struct SaveBlock3\n{",
    )

# Inject nuzlocke + gameplay data into SaveBlock3
old_sb3_tail = """    u8 dexNavChain;
#if APRICORN_TREE_COUNT > 0
    u8 apricornTrees[NUM_APRICORN_TREE_BYTES];
#endif
}; /* max size 1624 bytes */"""

new_sb3_tail = """    u8 dexNavChain;
    struct NuzlockeSave nuzlocke; // YYYY1
#if APRICORN_TREE_COUNT > 0
    u8 apricornTrees[NUM_APRICORN_TREE_BYTES];
#endif
    // XXXX Gameplay Data (Options > Gameplay > Data)
    u8 physSpecSplit:1; // PHYS_SPEC_OFF / PHYS_SPEC_ON
    u8 gen1To:3;        // GEN1_TO_3 .. GEN1_TO_9
    u8 unusedData:4;
}; /* max size 1624 bytes */"""

if "struct NuzlockeSave nuzlocke" not in text:
    if old_sb3_tail not in text:
        raise SystemExit("SaveBlock3 tail not found")
    text = text.replace(old_sb3_tail, new_sb3_tail)

old_sb2_opts = """    /*0x13*/ u8 optionsButtonMode;  // OPTIONS_BUTTON_MODE_[NORMAL/LR/L_EQUALS_A]
    /*0x14*/ u16 optionsTextSpeed:3; // OPTIONS_TEXT_SPEED_[SLOW/MID/FAST]
             u16 optionsWindowFrameType:5; // Specifies one of the 20 decorative borders for text boxes
             u16 optionsSound:1; // OPTIONS_SOUND_[MONO/STEREO]
             u16 optionsBattleStyle:1; // OPTIONS_BATTLE_STYLE_[SHIFT/SET]
             u16 optionsBattleSceneOff:1; // whether battle animations are disabled
             u16 regionMapZoom:1; // whether the map is zoomed in
             //u16 padding1:4;
             //u16 padding2;
    /*0x18*/ struct Pokedex pokedex;
    /*0x90*/ u8 filler_90[0x8];
    /*0x98*/ struct Time localTimeOffset;"""

new_sb2_opts = """    /*0x13*/ u8 optionsButtonMode;          // OPTIONS_BUTTON_MODE_[NORMAL/LR/L_EQUALS_A]
    /*0x14*/ u16 optionsTextSpeed:3;        // OPTIONS_TEXT_SPEED_[SLOW/MID/FAST]
             u16 optionsWindowFrameType:5;  // Specifies one of the 20 decorative borders for text boxes
             u16 optionsSound:1;            // OPTIONS_SOUND_[MONO/STEREO]
             u16 optionsBattleStyle:1;      // OPTIONS_BATTLE_STYLE_[SHIFT/SET]
             u16 optionsBattleSceneOff:1;   // whether battle animations are disabled
             u16 regionMapZoom:1;           // whether the map is zoomed in
             u16 optionsBattleSpeed:1;      // WWWW OPTIONS_BATTLE_SPEED_[CLASSIC/FAST]
             u16 optionsRunShoes:1;         // OPTIONS_RUN_[B_TO_RUN/B_TO_WALK]
             u16 optionsMute:1;             // JJJJ13 OPTIONS_MUTE_[OFF/ON]
             u16 paddingOptions:1;
    /*0x18*/ struct Pokedex pokedex;
            // JJJJ / OOOO / UUUU / VVVV / GGGG packed options (offsets differ from expansion due to rivalName/playerRegion)
             u16 diffShop:3;
             u16 diffAI:3;
             u16 diffStatEvolve:1;
             u16 paddingDiff1:1;
             u16 diffLevel:3;
             u16 isDifficultyLocked:1;
             u16 diffBossRosters:2;
             u16 wildEncounter:2;            // OOOO1 low 2 bits
             u8 diffClearRank;               // JJJJ9
             u8 playerLevelMode:2;           // UUUU1
             u8 playerLevel:6;
             u16 playerXp;
             u8 enemyRosters:2;              // VVVV
             u8 xpRate:2;                    // GGGG5
             u8 xpCap:3;                     // GGGG7
             u8 preserveOptions:1;
             u8 gimmickZMoves:1;             // JJJJ14
             u8 gimmickMega:1;
             u8 gimmickDynamax:1;
             u8 gimmickTera:1;
             u8 battleItems:2;               // YYYY / NUZ_ITEMS_*
             u8 wildEncounterHi:1;           // OOOO1 high bit
             u8 wildWeightsOff:1;
    /*keep*/ struct Time localTimeOffset;"""

if "optionsBattleSpeed" not in text:
    if old_sb2_opts not in text:
        raise SystemExit("SaveBlock2 options block not found")
    text = text.replace(old_sb2_opts, new_sb2_opts)

# Legend hunt in SaveBlock1
LEGEND_STRUCT = """
#define LEGEND_HUNT_NONE 0xFF
#define LEGEND_HUNT_BIT_WORDS 4
struct LegendHuntSave
{
    u32 caught[LEGEND_HUNT_BIT_WORDS];
    u32 unlocked[LEGEND_HUNT_BIT_WORDS];
    u16 pressure;
    u16 zone;
    u8 rating;
    u8 active;
    u8 magic;
    u8 padding;
};

"""

if "struct LegendHuntSave" not in text:
    text = text.replace(
        "struct SaveBlock1\n{",
        LEGEND_STRUCT + "struct SaveBlock1\n{",
    )

import re
m = re.search(
    r"#if FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1 == FALSE\n.*?\#endif //FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1",
    text,
    re.S,
)
if m and "legendHunt" not in m.group(0):
    replacement = """#if FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1 == FALSE
    /*0x988*/ struct LegendHuntSave legendHunt; // TTTT1
    /*0x9B0*/ u8 seenFlagsFiller[0x0C];
#endif //FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1"""
    text = text[: m.start()] + replacement + text[m.end() :]

# Ensure nuzlocke.h constants are visible - NUZ_CAUGHT_MAP_CAP needs include
if '#include "constants/nuzlocke.h"' not in text:
    # Soft: NuzlockeSave uses NUZ_CAUGHT_MAP_CAP - include near other constants includes
    needle = '#include "constants/items.h"'
    if needle in text:
        text = text.replace(
            needle,
            needle + '\n#include "constants/nuzlocke.h"',
            1,
        )

path.write_text(text)
print("patched", path)
