#!/usr/bin/env python3
"""Cleanly wrap FRLG rival no_intro battles (one EventScript per starter)."""
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MAPS = ROOT / "data" / "maps"
LETS = "Text_BossRoster_LetsBattle"
NEED = "Text_BossRoster_NeedTwoMons"


def patch_helpers(map_dir, prefix, trainers):
    """trainers: list of (suffix_label, TRAINER_CONST, defeat_text)
    Replaces:
      Prefix_EventScript_X::
          trainerbattle_no_intro TRAINER, defeat
          return
    """
    path = MAPS / map_dir / "scripts.inc"
    text = path.read_text(encoding="utf-8")
    changed = 0
    for label_suffix, trainer, defeat in trainers:
        label = f"{prefix}_EventScript_{label_suffix}"
        if f"{label}Classic::" in text:
            continue
        old = (
            f"{label}::\n"
            f"\ttrainerbattle_no_intro {trainer}, {defeat}\n"
            f"\treturn\n"
        )
        if old not in text:
            raise SystemExit(f"miss {map_dir} {label}\n{old}")
        new = (
            f"{label}::\n"
            f"\tcallnative Special_GetBossRosterSetting\n"
            f"\tcompare VAR_RESULT, 0\n"
            f"\tgoto_if_eq {label}Classic\n"
            f"\tsetvar VAR_0x8004, 0\n"
            f"\tcall EventScript_BossRoster_Setup\n"
            f"\tcompare VAR_0x8009, 1\n"
            f"\tgoto_if_eq {label}Double\n"
            f"\tmsgbox {LETS}, MSGBOX_DEFAULT\n"
            f"\ttrainerbattle_no_intro {trainer}, {defeat}\n"
            f"\treturn\n"
            f"\n"
            f"{label}Classic::\n"
            f"\ttrainerbattle_no_intro {trainer}, {defeat}\n"
            f"\treturn\n"
            f"\n"
            f"{label}Double::\n"
            f"\ttrainerbattle_double {trainer}, {LETS}, {defeat}, {NEED}, {label}DoubleDone, NO_MUSIC\n"
            f"\treturn\n"
            f"\n"
            f"{label}DoubleDone::\n"
            f"\treturn\n"
        )
        text = text.replace(old, new, 1)
        changed += 1
    path.write_text(text, encoding="utf-8")
    print(f"ok {map_dir} ({changed})")


def main():
    # Mid/late rivals use RivalSquirtle/Bulbasaur/Charmander helpers
    specs = [
        ("CeruleanCity_Frlg", "CeruleanCity", "CeruleanCity_Text_RivalDefeat",
         "Rival", "TRAINER_RIVAL_CERULEAN"),
        ("SSAnne_2F_Corridor_Frlg", "SSAnne_2F_Corridor", "SSAnne_2F_Corridor_Text_RivalDefeat",
         "Rival", "TRAINER_RIVAL_SS_ANNE"),
        ("PokemonTower_2F_Frlg", "PokemonTower_2F", "PokemonTower_2F_Text_RivalDefeat",
         "Rival", "TRAINER_RIVAL_POKEMON_TOWER"),
        ("SilphCo_7F_Frlg", "SilphCo_7F", "SilphCo_7F_Text_RivalDefeat",
         "Rival", "TRAINER_RIVAL_SILPH"),
        ("Route22_Frlg", "Route22", "Route22_Text_LateRivalDefeat",
         "LateRival", "TRAINER_RIVAL_ROUTE22_LATE"),
    ]
    for map_dir, prefix, defeat, name, trainer_base in specs:
        trainers = []
        for starter in ("Squirtle", "Bulbasaur", "Charmander"):
            trainers.append((
                f"{name}{starter}",
                f"{trainer_base}_{starter.upper()}",
                defeat,
            ))
        patch_helpers(map_dir, prefix, trainers)

    # Oak lab + Route22 early use trainerbattle_earlyrival — C-hook only (party draft
    # still applies via GetLeaderIdFromTrainerId). No EventScript_BossRoster_Setup.
    print("earlyrival encounters left as C-hook only")


if __name__ == "__main__":
    main()
