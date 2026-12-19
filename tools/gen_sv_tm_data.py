#!/usr/bin/env python3
"""Generate Gen 9 SV TM fragments for Pokemon-Tuxedo Player Level TMs."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
SEREBII = Path(
    "/mnt/c/Users/joshl/AppData/Roaming/Cursor/User/globalStorage/"
    "anysphere.cursor-agent-worker/worker-data/"
    "cursor-agent-worker-d9972fd86b/projects/"
    "wsl-localhost-Ubuntu-home-joshl08-pokeemerald-expansion-pokeemerald-expansion/"
    "agent-tools/1d060d25-7e3e-462c-bb1f-33f92426fb27.txt"
)
OUT = ROOT / "tools" / "_gen_sv_tm_out"

ALIASES = {
    "U-turn": "U_TURN",
    "Will-O-Wisp": "WILL_O_WISP",
    "Double-Edge": "DOUBLE_EDGE",
    "Self-Destruct": "SELF_DESTRUCT",
    "X-Scissor": "X_SCISSOR",
    "Baby-Doll Eyes": "BABY_DOLL_EYES",
    "Lock-On": "LOCK_ON",
    "Mud-Slap": "MUD_SLAP",
    "Power-Up Punch": "POWER_UP_PUNCH",
    "Freeze-Dry": "FREEZE_DRY",
}

# Unlock levels working backward from 70000 @ 15
LP_LEVEL = {
    200: 6,
    400: 7,
    800: 8,
    1500: 9,
    3000: 10,
    5000: 11,
    8000: 12,
    10000: 13,
    12000: 14,
    14000: 15,
    15000: 15,  # Meteor Beam with 14000 batch
}


def move_enum(name: str) -> str:
    if name in ALIASES:
        return "MOVE_" + ALIASES[name]
    e = "MOVE_" + re.sub(r"[^A-Za-z0-9]+", "_", name).upper()
    return re.sub(r"_+", "_", e).strip("_")


def shop_sub(num: int) -> str:
    if num <= 39:
        return "PSHOP_SUB_TM_01_39"
    if num <= 79:
        return "PSHOP_SUB_TM_40_79"
    if num <= 119:
        return "PSHOP_SUB_TM_80_119"
    if num <= 159:
        return "PSHOP_SUB_TM_120_159"
    if num <= 199:
        return "PSHOP_SUB_TM_160_199"
    return "PSHOP_SUB_TM_200_239"


def price(lp: int, name: str) -> int:
    if name == "Meteor Beam":
        return 70000
    return lp * 5


def parse_entries():
    text = SEREBII.read_text(encoding="utf-8", errors="replace")
    parts = re.split(r"\n\s*TM0*(\d+)\s*\n", text)
    entries = []
    for i in range(1, len(parts), 2):
        num = int(parts[i])
        body = parts[i + 1]
        name = re.match(r"\s*\n?\s*([A-Za-z][A-Za-z0-9 \-\']+)", body).group(1).strip()
        lp = int(re.search(r"(\d+)\s*LP", body).group(1))
        entries.append((num, name, lp))
    return entries


def main():
    entries = parse_entries()
    assert len(entries) == 229, len(entries)
    moves_h = (ROOT / "include/constants/moves.h").read_text(encoding="utf-8", errors="replace")
    missing = [(n, m, move_enum(m)) for n, m, _ in entries if move_enum(m) not in moves_h]
    if missing:
        raise SystemExit(f"missing moves: {missing}")

    OUT.mkdir(exist_ok=True)

    move_lines = [
        "static const enum Move sPlayerLevelTmMoves[PLAYER_LEVEL_TM_COUNT] =",
        "{",
    ]
    for num, name, lp in entries:
        move_lines.append(f"    {move_enum(name)},  // TM{num:03d} ({lp} LP)")
    move_lines.append("};")
    (OUT / "moves.cfrag").write_text("\n".join(move_lines) + "\n", encoding="utf-8")

    def item_token(num: int) -> str:
        return f"ITEM_TM0{num}" if num < 10 else f"ITEM_TM{num}"

    cat = []
    for num, name, lp in entries:
        cat.append(
            f"    {{ {item_token(num)}, {LP_LEVEL[lp]}, PSHOP_CAT_TMS, {shop_sub(num)}, {price(lp, name)} }},"
        )
    (OUT / "catalog.cfrag").write_text("\n".join(cat) + "\n", encoding="utf-8")

    stubs = []
    for num in range(101, 230):
        stubs.append(
            f"""    [ITEM_TM{num}] =
    {{
        .name = ITEM_NAME("TM{num}"),
        .price = 3000,
        .description = sQuestionMarksDesc, // Todo
        .importance = I_REUSABLE_TMS,
        .pocket = POCKET_TM_HM,
        .type = ITEM_USE_PARTY_MENU,
        .fieldUseFunc = ItemUseOutOfBattle_TMHM,
    }},"""
        )
    (OUT / "items_stubs.cfrag").write_text("\n".join(stubs) + "\n", encoding="utf-8")

    enums = [f"    ITEM_TM{n}," for n in range(101, 230)]
    (OUT / "item_enums.cfrag").write_text("\n".join(enums) + "\n", encoding="utf-8")

    print(f"OK {len(entries)} TMs -> {OUT}")
    for e in entries:
        if e[2] in (200, 400, 12000, 14000, 15000) or e[0] in (1, 220, 229):
            print(e, "lv", LP_LEVEL[e[2]], "price", price(e[2], e[1]))


if __name__ == "__main__":
    main()
