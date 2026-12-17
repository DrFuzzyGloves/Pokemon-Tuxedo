@ - KKKK19 - Shared pre-battle script (format ask + party trim + arm)
EventScript_BossRoster_Setup::
    @ 1. Check if Boss Rosters are enabled
    callnative Special_GetBossRosterSetting
    compare VAR_RESULT, 0
    goto_if_eq EventScript_BossRoster_ClassicReturn

    @ 0 = Ask, 1 = Force Single, 2 = Force Double, 3 = Ask and stay in the conversation
    setvar VAR_0x8007, 0
    compare VAR_0x8004, 3
    goto_if_eq EventScript_BossRoster_MarkNoExit
    setvar VAR_0x8008, 0
    goto EventScript_BossRoster_CheckForced

EventScript_BossRoster_MarkNoExit::
    setvar VAR_0x8008, 1
    setvar VAR_0x8004, 0

EventScript_BossRoster_CheckForced::
    compare VAR_0x8004, 1
    goto_if_eq EventScript_BossRoster_ForceSingle
    compare VAR_0x8004, 2
    goto_if_eq EventScript_BossRoster_ForceDouble

EventScript_BossRoster_AskFormat::
    setvar VAR_0x8007, 1
    msgbox Text_BossRoster_ChooseFormat
    compare VAR_0x8008, 1
    goto_if_eq EventScript_BossRoster_AskFormatNoExit
    dynmultipush Text_BossRoster_Single, 0
    dynmultipush Text_BossRoster_Double, 1
    dynmultistack 0, 0, FALSE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE
    goto EventScript_BossRoster_HandleFormat

EventScript_BossRoster_AskFormatNoExit::
    dynmultipush Text_BossRoster_Single, 0
    dynmultipush Text_BossRoster_Double, 1
    dynmultistack 0, 0, TRUE, 2, FALSE, 0, DYN_MULTICHOICE_CB_NONE

EventScript_BossRoster_HandleFormat::
    compare VAR_RESULT, MULTI_B_PRESSED
    goto_if_eq EventScript_BossRoster_Cancel
    compare VAR_RESULT, 0
    goto_if_eq EventScript_BossRoster_ForceSingle
    compare VAR_RESULT, 1
    goto_if_eq EventScript_BossRoster_ForceDouble
    goto EventScript_BossRoster_Cancel

EventScript_BossRoster_ForceSingle::
    setvar VAR_0x8005, 3     @ Tell UI we need 3 Pokemon
    setvar VAR_0x8009, 0     @ OUTPUT: 0 = Single Battle
    callnative Special_ChooseBossRosterParty
    waitstate
    compare VAR_0x8004, PARTY_SIZE
    goto_if_ge EventScript_BossRoster_PartyCancelled
    callnative Special_ArmBossRosterBattle
    return

EventScript_BossRoster_ForceDouble::
    setvar VAR_0x8005, 4     @ Tell UI we need 4 Pokemon
    setvar VAR_0x8009, 1     @ OUTPUT: 1 = Double Battle
    callnative Special_ChooseBossRosterParty
    waitstate
    compare VAR_0x8004, PARTY_SIZE
    goto_if_ge EventScript_BossRoster_PartyCancelled
    callnative Special_ArmBossRosterBattle
    return

EventScript_BossRoster_PartyCancelled::
    compare VAR_0x8007, 1
    goto_if_eq EventScript_BossRoster_AskFormat
    goto EventScript_BossRoster_Cancel

EventScript_BossRoster_Cancel::
    release
    end

EventScript_BossRoster_ClassicReturn::
    @ If Classic mode is on, we still need to respect forced formats so the map script knows where to branch.
    compare VAR_0x8004, 2
    goto_if_eq EventScript_BossRoster_SetClassicDouble
    setvar VAR_0x8009, 0     @ Default to Single
    return

EventScript_BossRoster_SetClassicDouble::
    setvar VAR_0x8009, 1     @ Force to Double
    return

Text_BossRoster_ChooseFormat:
    .string "How would you like to battle?$"

Text_BossRoster_Single:
    .string "SINGLE$"

Text_BossRoster_Double:
    .string "DOUBLE$"

Text_BossRoster_LetsBattle:
    .string "Let's battle!$"

Text_BossRoster_NeedTwoMons:
    .string "You need at least two POKéMON\n"
    .string "for a double battle.$"
