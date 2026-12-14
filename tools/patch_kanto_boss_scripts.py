#!/usr/bin/env python3
"""Wire FRLG boss scripts to EventScript_BossRoster_Setup."""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[1]
MAPS = ROOT / "data" / "maps"
LETS = "Text_BossRoster_LetsBattle"
NEED = "Text_BossRoster_NeedTwoMons"


def read(map_dir):
    return (MAPS / map_dir / "scripts.inc").read_text(encoding="utf-8")


def write(map_dir, text):
    (MAPS / map_dir / "scripts.inc").write_text(text, encoding="utf-8")


def patch_gym(map_dir, prefix, name, fame_line, trainer, intro, defeat, defeated, post_block, flag_defeated):
    text = read(map_dir)
    if f"{prefix}_EventScript_{name}Classic::" in text:
        print(f"skip gym {map_dir}/{name}")
        return
    old = (
        f"{prefix}_EventScript_{name}::\n"
        f"\t{fame_line}\n"
        f"\ttrainerbattle_single {trainer}, {intro}, {defeat}, {defeated}, NO_MUSIC\n"
        f"{post_block}"
    )
    if old not in text:
        raise SystemExit(f"pattern miss gym {map_dir}/{name}\nLOOKING FOR:\n{old}")
    new = (
        f"{prefix}_EventScript_{name}::\n"
        f"\t{fame_line}\n"
        f"\tcallnative Special_GetBossRosterSetting\n"
        f"\tcompare VAR_RESULT, 0\n"
        f"\tgoto_if_eq {prefix}_EventScript_{name}Classic\n"
        f"\tgoto_if_set {flag_defeated}, {prefix}_EventScript_{name}PostBattle\n"
        f"\tmsgbox {intro}, MSGBOX_DEFAULT\n"
        f"\tsetvar VAR_0x8004, 0\n"
        f"\tcall EventScript_BossRoster_Setup\n"
        f"\tcompare VAR_0x8009, 1\n"
        f"\tgoto_if_eq {prefix}_EventScript_{name}RosterDouble\n"
        f"\ttrainerbattle_single {trainer}, {LETS}, {defeat}, {defeated}, NO_MUSIC\n"
        f"\trelease\n"
        f"\tend\n"
        f"\n"
        f"{prefix}_EventScript_{name}RosterDouble::\n"
        f"\ttrainerbattle_double {trainer}, {LETS}, {defeat}, {NEED}, {defeated}, NO_MUSIC\n"
        f"\trelease\n"
        f"\tend\n"
        f"\n"
        f"{prefix}_EventScript_{name}Classic::\n"
        f"\ttrainerbattle_single {trainer}, {intro}, {defeat}, {defeated}, NO_MUSIC\n"
        f"{post_block}"
        f"{prefix}_EventScript_{name}PostBattle::\n"
        f"{post_block}"
    )
    write(map_dir, text.replace(old, new, 1))
    print(f"ok gym {map_dir}/{name}")


def wrap_no_intro_battle(text, label, trainer_const, defeat_text, after_battle_goto=None):
    """Insert BossRoster setup before a trainerbattle_no_intro for label's EventScript_Battle-like function."""
    marker = f"\ttrainerbattle_no_intro {trainer_const}, {defeat_text}\n"
    if "EventScript_BossRoster_Setup" in text and marker in text:
        # check if already wrapped near this marker
        idx = text.find(marker)
        window = text[max(0, idx - 200):idx]
        if "EventScript_BossRoster_Setup" in window:
            return text, False
    if marker not in text:
        raise SystemExit(f"no_intro miss {trainer_const}")
    classic = label + "Classic"
    double = label + "Double"
    wrap = (
        f"\tcallnative Special_GetBossRosterSetting\n"
        f"\tcompare VAR_RESULT, 0\n"
        f"\tgoto_if_eq {classic}\n"
        f"\tsetvar VAR_0x8004, 0\n"
        f"\tcall EventScript_BossRoster_Setup\n"
        f"\tcompare VAR_0x8009, 1\n"
        f"\tgoto_if_eq {double}\n"
        f"\tmsgbox {LETS}, MSGBOX_DEFAULT\n"
        f"\ttrainerbattle_no_intro {trainer_const}, {defeat_text}\n"
        f"\treturn\n"
        f"\n"
        f"{classic}::\n"
        f"\ttrainerbattle_no_intro {trainer_const}, {defeat_text}\n"
        f"\treturn\n"
        f"\n"
        f"{double}::\n"
        f"\ttrainerbattle_double {trainer_const}, {LETS}, {defeat_text}, {NEED}, {label}DefeatedDummy, NO_MUSIC\n"
        f"\treturn\n"
        f"\n"
        f"{label}DefeatedDummy::\n"
        f"\treturn\n"
        f"\n"
        f"@ was:\n"
        f"\ttrainerbattle_no_intro {trainer_const}, {defeat_text}\n"
    )
    # Simpler approach for E4: replace the Battle function body only
    return text, None  # signal unused


def patch_e4_room(map_dir, prefix, member, trainer, trainer2, defeat_text):
    """Wrap Battle and Rematch trainerbattle_no_intro with roster setup (Sidney-style)."""
    text = read(map_dir)
    if f"{prefix}_EventScript_{member}_RosterBattle::" in text:
        print(f"skip e4 {map_dir}")
        return

    battle_old = (
        f"{prefix}_EventScript_Battle::\n"
        f"\ttrainerbattle_no_intro {trainer}, {defeat_text}\n"
        f"\treturn\n"
    )
    rematch_old = (
        f"{prefix}_EventScript_Rematch::\n"
        f"\ttrainerbattle_no_intro {trainer2}, {defeat_text}\n"
        f"\treturn\n"
    )
    if battle_old not in text or rematch_old not in text:
        raise SystemExit(f"e4 pattern miss {map_dir}\n{battle_old!r}\n found battle={battle_old in text} rematch={rematch_old in text}")

    battle_new = (
        f"{prefix}_EventScript_Battle::\n"
        f"\tcallnative Special_GetBossRosterSetting\n"
        f"\tcompare VAR_RESULT, 0\n"
        f"\tgoto_if_eq {prefix}_EventScript_BattleClassic\n"
        f"\tsetvar VAR_0x8004, 0\n"
        f"\tcall EventScript_BossRoster_Setup\n"
        f"\tcompare VAR_0x8009, 1\n"
        f"\tgoto_if_eq {prefix}_EventScript_BattleDouble\n"
        f"\tmsgbox {LETS}, MSGBOX_DEFAULT\n"
        f"\ttrainerbattle_no_intro {trainer}, {defeat_text}\n"
        f"\treturn\n"
        f"\n"
        f"{prefix}_EventScript_BattleClassic::\n"
        f"\ttrainerbattle_no_intro {trainer}, {defeat_text}\n"
        f"\treturn\n"
        f"\n"
        f"{prefix}_EventScript_BattleDouble::\n"
        f"\ttrainerbattle_double {trainer}, {LETS}, {defeat_text}, {NEED}, {prefix}_EventScript_BattleDoubleDone, NO_MUSIC\n"
        f"\treturn\n"
        f"\n"
        f"{prefix}_EventScript_BattleDoubleDone::\n"
        f"\treturn\n"
    )
    rematch_new = (
        f"{prefix}_EventScript_Rematch::\n"
        f"\tcallnative Special_GetBossRosterSetting\n"
        f"\tcompare VAR_RESULT, 0\n"
        f"\tgoto_if_eq {prefix}_EventScript_RematchClassic\n"
        f"\tsetvar VAR_0x8004, 0\n"
        f"\tcall EventScript_BossRoster_Setup\n"
        f"\tcompare VAR_0x8009, 1\n"
        f"\tgoto_if_eq {prefix}_EventScript_RematchDouble\n"
        f"\tmsgbox {LETS}, MSGBOX_DEFAULT\n"
        f"\ttrainerbattle_no_intro {trainer2}, {defeat_text}\n"
        f"\treturn\n"
        f"\n"
        f"{prefix}_EventScript_RematchClassic::\n"
        f"\ttrainerbattle_no_intro {trainer2}, {defeat_text}\n"
        f"\treturn\n"
        f"\n"
        f"{prefix}_EventScript_RematchDouble::\n"
        f"\ttrainerbattle_double {trainer2}, {LETS}, {defeat_text}, {NEED}, {prefix}_EventScript_RematchDoubleDone, NO_MUSIC\n"
        f"\treturn\n"
        f"\n"
        f"{prefix}_EventScript_RematchDoubleDone::\n"
        f"\treturn\n"
    )
    text = text.replace(battle_old, battle_new, 1).replace(rematch_old, rematch_new, 1)
    write(map_dir, text)
    print(f"ok e4 {map_dir}")


def patch_no_intro_inline(map_dir, old_snippet, new_snippet, label):
    text = read(map_dir)
    if "EventScript_BossRoster_Setup" in text and label in text:
        print(f"skip {label}")
        return
    if old_snippet not in text:
        raise SystemExit(f"inline miss {label}\n{old_snippet}")
    write(map_dir, text.replace(old_snippet, new_snippet, 1))
    print(f"ok {label}")


def main():
    # ---- Gyms ----
    patch_gym(
        "PewterCity_Gym_Frlg", "PewterCity_Gym", "Brock",
        "famechecker FAMECHECKER_BROCK, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005",
        "TRAINER_LEADER_BROCK",
        "PewterCity_Gym_Text_BrockIntro", "PewterCity_Gym_Text_BrockDefeat",
        "PewterCity_Gym_EventScript_DefeatedBrock",
        "\tgoto_if_unset FLAG_GOT_TM39_FROM_BROCK, PewterCity_Gym_EventScript_GiveTM39\n"
        "\tmsgbox PewterCity_Gym_Text_BrockPostBattle\n\trelease\n\tend\n",
        "FLAG_DEFEATED_BROCK",
    )
    patch_gym(
        "CeruleanCity_Gym_Frlg", "CeruleanCity_Gym", "Misty",
        "famechecker FAMECHECKER_MISTY, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005",
        "TRAINER_LEADER_MISTY",
        "CeruleanCity_Gym_Text_MistyIntro", "CeruleanCity_Gym_Text_MistyDefeat",
        "CeruleanCity_Gym_EventScript_MistyDefeated",
        "\tgoto_if_unset FLAG_GOT_TM03_FROM_MISTY, CeruleanCity_Gym_EventScript_GiveTM03\n"
        "\tmsgbox CeruleanCity_Gym_Text_ExplainTM03\n\trelease\n\tend\n",
        "FLAG_DEFEATED_MISTY",
    )
    patch_gym(
        "CeladonCity_Gym_Frlg", "CeladonCity_Gym", "Erika",
        "famechecker FAMECHECKER_ERIKA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005",
        "TRAINER_LEADER_ERIKA",
        "CeladonCity_Gym_Text_ErikaIntro", "CeladonCity_Gym_Text_ErikaDefeat",
        "CeladonCity_Gym_EventScript_DefeatedErika",
        "\tgoto_if_unset FLAG_GOT_TM19_FROM_ERIKA, CeladonCity_Gym_EventScript_GiveTM19\n"
        "\tfamechecker FAMECHECKER_ERIKA, 4\n"
        "\tmsgbox CeladonCity_Gym_Text_ErikaPostBattle\n\trelease\n\tend\n",
        "FLAG_DEFEATED_ERIKA",
    )
    patch_gym(
        "FuchsiaCity_Gym_Frlg", "FuchsiaCity_Gym", "Koga",
        "famechecker FAMECHECKER_KOGA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005",
        "TRAINER_LEADER_KOGA",
        "FuchsiaCity_Gym_Text_KogaIntro", "FuchsiaCity_Gym_Text_KogaDefeat",
        "FuchsiaCity_Gym_EventScript_DefeatedKoga",
        "\tgoto_if_unset FLAG_GOT_TM06_FROM_KOGA, FuchsiaCity_Gym_EventScript_GiveTM06\n"
        "\tmsgbox FuchsiaCity_Gym_Text_KogaPostBattle\n\trelease\n\tend\n",
        "FLAG_DEFEATED_KOGA",
    )
    patch_gym(
        "SaffronCity_Gym_Frlg", "SaffronCity_Gym", "Sabrina",
        "famechecker FAMECHECKER_SABRINA, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005",
        "TRAINER_LEADER_SABRINA",
        "SaffronCity_Gym_Text_SabrinaIntro", "SaffronCity_Gym_Text_SabrinaDefeat",
        "SaffronCity_Gym_EventScript_DefeatedSabrina",
        "\tgoto_if_unset FLAG_GOT_TM04_FROM_SABRINA, SaffronCity_Gym_EventScript_GiveTM04\n"
        "\tmsgbox SaffronCity_Gym_Text_ExplainTM04\n\trelease\n\tend\n",
        "FLAG_DEFEATED_SABRINA",
    )
    patch_gym(
        "ViridianCity_Gym_Frlg", "ViridianCity_Gym", "Giovanni",
        "famechecker FAMECHECKER_GIOVANNI, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005",
        "TRAINER_LEADER_GIOVANNI",
        "ViridianCity_Gym_Text_GiovanniIntro", "ViridianCity_Gym_Text_GiovanniDefeat",
        "ViridianCity_Gym_EventScript_DefeatedGiovanni",
        "\tgoto_if_unset FLAG_GOT_TM26_FROM_GIOVANNI, ViridianCity_Gym_EventScript_GiveTM26\n"
        "\tmsgbox ViridianCity_Gym_Text_GiovanniPostBattle\n"
        "\tclosemessage\n"
        "\tfadescreen FADE_TO_BLACK\n"
        "\tremoveobject LOCALID_VIRIDIAN_GIOVANNI\n"
        "\tfadescreen FADE_FROM_BLACK\n"
        "\trelease\n\tend\n",
        "FLAG_DEFEATED_LEADER_GIOVANNI",
    )

    patch_gym(
        "VermilionCity_Gym_Frlg", "VermilionCity_Gym", "LtSurge",
        "famechecker FAMECHECKER_LTSURGE, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005",
        "TRAINER_LEADER_LT_SURGE",
        "VermilionCity_Gym_Text_LtSurgeIntro", "VermilionCity_Gym_Text_LtSurgeDefeat",
        "VermilionCity_Gym_EventScript_DefeatedLtSurge",
        "\tgoto_if_unset FLAG_GOT_TM34_FROM_SURGE, VermilionCity_Gym_EventScript_GiveTM34\n"
        "\tmsgbox VermilionCity_Gym_Text_LtSurgePostBattle\n\trelease\n\tend\n",
        "FLAG_DEFEATED_LT_SURGE",
    )
    patch_gym(
        "CinnabarIsland_Gym_Frlg", "CinnabarIsland_Gym", "Blaine",
        "famechecker FAMECHECKER_BLAINE, FCPICKSTATE_COLORED, UpdatePickStateFromSpecialVar8005",
        "TRAINER_LEADER_BLAINE",
        "CinnabarIsland_Gym_Text_BlaineIntro", "CinnabarIsland_Gym_Text_BlaineDefeat",
        "CinnabarIsland_Gym_EventScript_DefeatedBlaine",
        "\tgoto_if_unset FLAG_GOT_TM38_FROM_BLAINE, CinnabarIsland_Gym_EventScript_GiveTM38\n"
        "\tmsgbox CinnabarIsland_Gym_Text_BlainePostBattle\n\trelease\n\tend\n",
        "FLAG_DEFEATED_BLAINE",
    )
    # ---- E4 ----
    for map_dir, prefix, member, t1, t2 in [
        ("PokemonLeague_LoreleisRoom_Frlg", "PokemonLeague_LoreleisRoom", "Lorelei",
         "TRAINER_ELITE_FOUR_LORELEI", "TRAINER_ELITE_FOUR_LORELEI_2"),
        ("PokemonLeague_BrunosRoom_Frlg", "PokemonLeague_BrunosRoom", "Bruno",
         "TRAINER_ELITE_FOUR_BRUNO", "TRAINER_ELITE_FOUR_BRUNO_2"),
        ("PokemonLeague_AgathasRoom_Frlg", "PokemonLeague_AgathasRoom", "Agatha",
         "TRAINER_ELITE_FOUR_AGATHA", "TRAINER_ELITE_FOUR_AGATHA_2"),
        ("PokemonLeague_LancesRoom_Frlg", "PokemonLeague_LancesRoom", "Lance",
         "TRAINER_ELITE_FOUR_LANCE", "TRAINER_ELITE_FOUR_LANCE_2"),
    ]:
        defeat = f"{prefix}_Text_Defeat"
        patch_e4_room(map_dir, prefix, member, t1, t2, defeat)

    # ---- Giovanni Rocket (C-hook works without script; plan asks for Setup wrap) ----
    patch_no_intro_inline(
        "RocketHideout_B4F_Frlg",
        "\ttrainerbattle_no_intro TRAINER_BOSS_GIOVANNI, RocketHideout_B4F_Text_GiovanniDefeat\n",
        (
            "\tcallnative Special_GetBossRosterSetting\n"
            "\tcompare VAR_RESULT, 0\n"
            "\tgoto_if_eq RocketHideout_B4F_EventScript_GiovanniClassic\n"
            "\tsetvar VAR_0x8004, 0\n"
            "\tcall EventScript_BossRoster_Setup\n"
            "\tcompare VAR_0x8009, 1\n"
            "\tgoto_if_eq RocketHideout_B4F_EventScript_GiovanniDouble\n"
            f"\tmsgbox {LETS}, MSGBOX_DEFAULT\n"
            "\ttrainerbattle_no_intro TRAINER_BOSS_GIOVANNI, RocketHideout_B4F_Text_GiovanniDefeat\n"
            "\tgoto RocketHideout_B4F_EventScript_GiovanniAfter\n"
            "\n"
            "RocketHideout_B4F_EventScript_GiovanniClassic::\n"
            "\ttrainerbattle_no_intro TRAINER_BOSS_GIOVANNI, RocketHideout_B4F_Text_GiovanniDefeat\n"
            "\tgoto RocketHideout_B4F_EventScript_GiovanniAfter\n"
            "\n"
            "RocketHideout_B4F_EventScript_GiovanniDouble::\n"
            f"\ttrainerbattle_double TRAINER_BOSS_GIOVANNI, {LETS}, RocketHideout_B4F_Text_GiovanniDefeat, {NEED}, RocketHideout_B4F_EventScript_GiovanniAfter, NO_MUSIC\n"
            "\tgoto RocketHideout_B4F_EventScript_GiovanniAfter\n"
            "\n"
            "RocketHideout_B4F_EventScript_GiovanniAfter::\n"
        ),
        "RocketHideout Giovanni",
    )

    # Silph Giovanni
    text = read("SilphCo_11F_Frlg")
    if "SilphCo_11F_EventScript_GiovanniClassic" not in text:
        m = re.search(r"\ttrainerbattle_no_intro TRAINER_BOSS_GIOVANNI_2, .*\n", text)
        if not m:
            raise SystemExit("Silph Giovanni miss")
        line = m.group(0)
        defeat = line.strip().split(", ")[1]
        wrap = (
            "\tcallnative Special_GetBossRosterSetting\n"
            "\tcompare VAR_RESULT, 0\n"
            "\tgoto_if_eq SilphCo_11F_EventScript_GiovanniClassic\n"
            "\tsetvar VAR_0x8004, 0\n"
            "\tcall EventScript_BossRoster_Setup\n"
            "\tcompare VAR_0x8009, 1\n"
            "\tgoto_if_eq SilphCo_11F_EventScript_GiovanniDouble\n"
            f"\tmsgbox {LETS}, MSGBOX_DEFAULT\n"
            f"\ttrainerbattle_no_intro TRAINER_BOSS_GIOVANNI_2, {defeat}\n"
            "\tgoto SilphCo_11F_EventScript_GiovanniAfterBattle\n"
            "\n"
            "SilphCo_11F_EventScript_GiovanniClassic::\n"
            f"\ttrainerbattle_no_intro TRAINER_BOSS_GIOVANNI_2, {defeat}\n"
            "\tgoto SilphCo_11F_EventScript_GiovanniAfterBattle\n"
            "\n"
            "SilphCo_11F_EventScript_GiovanniDouble::\n"
            f"\ttrainerbattle_double TRAINER_BOSS_GIOVANNI_2, {LETS}, {defeat}, {NEED}, SilphCo_11F_EventScript_GiovanniAfterBattle, NO_MUSIC\n"
            "\tgoto SilphCo_11F_EventScript_GiovanniAfterBattle\n"
            "\n"
            "SilphCo_11F_EventScript_GiovanniAfterBattle::\n"
        )
        # Insert label before next line after battle - the original continues after trainerbattle
        # Replace only the trainerbattle line; AfterBattle continues into existing post-battle
        write("SilphCo_11F_Frlg", text.replace(line, wrap, 1))
        print("ok Silph Giovanni")
    else:
        print("skip Silph Giovanni")

    # ---- Champion (per-starter Battle/Rematch helpers) ----
    text = read("PokemonLeague_ChampionsRoom_Frlg")
    if "PokemonLeague_ChampionsRoom_EventScript_BattleSquirtleClassic::" not in text:
        defeat = "PokemonLeague_ChampionsRoom_Text_Defeat"
        for kind, trainer_prefix in (("Battle", "TRAINER_CHAMPION_FIRST"), ("Rematch", "TRAINER_CHAMPION_REMATCH")):
            for starter in ("Squirtle", "Bulbasaur", "Charmander"):
                trainer = f"{trainer_prefix}_{starter.upper()}"
                label = f"PokemonLeague_ChampionsRoom_EventScript_{kind}{starter}"
                old = (
                    f"{label}::\n"
                    f"\ttrainerbattle_no_intro {trainer}, {defeat}\n"
                    f"\treturn\n"
                )
                if old not in text:
                    raise SystemExit(f"champ miss block {label}")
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
        write("PokemonLeague_ChampionsRoom_Frlg", text)
        print("ok champion")
    else:
        print("skip champion")
    # ---- Rivals: wrap each trainerbattle involving TRAINER_RIVAL_ ----
    rival_maps = [
        "PalletTown_ProfessorOaksLab_Frlg",
        "Route22_Frlg",
        "CeruleanCity_Frlg",
        "SSAnne_2F_Corridor_Frlg",
        "PokemonTower_2F_Frlg",
        "SilphCo_7F_Frlg",
    ]
    for map_dir in rival_maps:
        text = read(map_dir)
        changed = 0
        # Find all rival trainerbattle lines (single or no_intro)
        pattern = re.compile(
            r"\ttrainerbattle_(single|no_intro) (TRAINER_RIVAL_\w+), ([^,]+)(?:, ([^,]+))?(?:, ([^,]+))?(?:, ([^\n]+))?\n"
        )
        matches = list(pattern.finditer(text))
        # Process reverse so offsets stay valid if we use replace by unique string
        for i, m in enumerate(matches):
            full = m.group(0)
            kind = m.group(1)
            trainer = m.group(2)
            tag = f"{map_dir.replace('/', '_')}_RivalRoster_{trainer}"
            if f"{tag}Classic" in text:
                continue
            # For rivals, keep original intro/defeat strings on classic; roster uses LetsBattle
            # Reconstruct depends on kind
            if kind == "no_intro":
                defeat = m.group(3).strip()
                wrap = (
                    f"\tcallnative Special_GetBossRosterSetting\n"
                    f"\tcompare VAR_RESULT, 0\n"
                    f"\tgoto_if_eq {tag}Classic\n"
                    f"\tsetvar VAR_0x8004, 0\n"
                    f"\tcall EventScript_BossRoster_Setup\n"
                    f"\tcompare VAR_0x8009, 1\n"
                    f"\tgoto_if_eq {tag}Double\n"
                    f"\tmsgbox {LETS}, MSGBOX_DEFAULT\n"
                    f"\ttrainerbattle_no_intro {trainer}, {defeat}\n"
                    f"\tgoto {tag}Done\n"
                    f"\n"
                    f"{tag}Classic::\n"
                    f"\ttrainerbattle_no_intro {trainer}, {defeat}\n"
                    f"\tgoto {tag}Done\n"
                    f"\n"
                    f"{tag}Double::\n"
                    f"\ttrainerbattle_double {trainer}, {LETS}, {defeat}, {NEED}, {tag}Done, NO_MUSIC\n"
                    f"\tgoto {tag}Done\n"
                    f"\n"
                    f"{tag}Done::\n"
                )
            else:
                # trainerbattle_single TRAINER, intro, defeat [, after] [, NO_MUSIC]
                intro = m.group(3).strip()
                defeat = m.group(4).strip() if m.group(4) else "NULL"
                rest_parts = []
                if m.group(5):
                    rest_parts.append(m.group(5).strip())
                if m.group(6):
                    rest_parts.append(m.group(6).strip())
                rest = (", " + ", ".join(rest_parts)) if rest_parts else ""
                after = rest_parts[0] if rest_parts and not rest_parts[0].startswith("NO_") else None
                done_target = after if after else f"{tag}Done"
                wrap = (
                    f"\tcallnative Special_GetBossRosterSetting\n"
                    f"\tcompare VAR_RESULT, 0\n"
                    f"\tgoto_if_eq {tag}Classic\n"
                    f"\tsetvar VAR_0x8004, 0\n"
                    f"\tcall EventScript_BossRoster_Setup\n"
                    f"\tcompare VAR_0x8009, 1\n"
                    f"\tgoto_if_eq {tag}Double\n"
                    f"\ttrainerbattle_single {trainer}, {LETS}, {defeat}{rest}\n"
                    f"\tgoto {tag}Fallthrough\n"
                    f"\n"
                    f"{tag}Classic::\n"
                    f"{full}"
                    f"\tgoto {tag}Fallthrough\n"
                    f"\n"
                    f"{tag}Double::\n"
                    f"\ttrainerbattle_double {trainer}, {LETS}, {defeat}, {NEED}"
                    + (f", {after}" if after else "")
                    + (", NO_MUSIC" if "NO_MUSIC" in full else "")
                    + "\n"
                    f"\tgoto {tag}Fallthrough\n"
                    f"\n"
                    f"{tag}Fallthrough::\n"
                )
            text = text.replace(full, wrap, 1)
            changed += 1
        if changed:
            write(map_dir, text)
        print(f"ok rivals {map_dir} ({changed} battles)")

    print("ALL DONE")


if __name__ == "__main__":
    main()
