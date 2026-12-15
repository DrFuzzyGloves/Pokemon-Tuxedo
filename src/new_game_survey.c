#include "global.h"
#include <string.h>
#include "new_game_survey.h"
#include "bg.h"
#include "event_data.h"
#include "gpu_regs.h"
#include "international_string_util.h"
#include "main.h"
#include "menu.h"
#include "menu_helpers.h"
#include "nuzlocke.h"
#include "option_menu.h"
#include "palette.h"
#include "scanline_effect.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "strings.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "wild_encounter.h"
#include "constants/enemy_rosters.h"
#include "constants/flags.h"
#include "constants/gameplay_data.h"
#include "constants/rgb.h"
#include "constants/songs.h"
#include "constants/vars.h"
#include "constants/wild_encounter.h"

// Runs as its own menu screen (after region select, before Birch/Oak intro).
// Embedding inside those intros fights their BG/VRAM layout and produces garbage tiles.

enum {
    SURVEY_STEP_DIVE_IN,   // Set up vs Dive in (first after region)
    SURVEY_STEP_NUZLOCKE,
    SURVEY_STEP_NUZ_MODE,
    SURVEY_STEP_GRIND,     // How would you like to train?
    SURVEY_STEP_EXPERIENCE,
    SURVEY_STEP_LOCK_ASK,
    SURVEY_STEP_LOCK_CONFIRM,
    SURVEY_STEP_GENERATION,
    SURVEY_STEP_WILD,
    SURVEY_STEP_WEIGHT,
    SURVEY_STEP_STATS,
    SURVEY_STEP_HINT,
    SURVEY_STEP_DONE,
};

enum {
    SURVEY_PHASE_PRINT,
    SURVEY_PHASE_YESNO,
    SURVEY_PHASE_MENU,
};

enum {
    WIN_SURVEY_DIALOG,
    WIN_SURVEY_MENU,
    WIN_SURVEY_DESC,
};

struct NewGameSurveyStaging
{
    bool8 valid;
    bool8 nuzlockeOn;
    u8 nuzlockePreset;
    u8 grindMode;
    u8 diffAI;
    u8 diffLevel;
    bool8 locked;
    u8 gen1To;
    u8 wildMode;
    u8 enemyRosters;
    u8 diffBossRosters;
    bool8 wildWeightsOff;
    u8 diffStatEvolve;
};

static EWRAM_DATA struct NewGameSurveyStaging sSurveyStaging;
static EWRAM_DATA TaskFunc sSurveyResumeFunc;
static EWRAM_DATA u8 sSurveyStep;
static EWRAM_DATA u8 sSurveyPhase;
static EWRAM_DATA u8 sSurveyCursor;
static EWRAM_DATA u8 sSurveyChoiceCount;
static EWRAM_DATA u8 sSurveyWildChoices[WILD_ENCOUNTER_COUNT];
static EWRAM_DATA u16 sSurveyBorderTile;
static EWRAM_DATA const u8 *const *sSurveyMenuLabels;
static EWRAM_DATA bool8 sSurveyMenuIsWild;
static EWRAM_DATA bool8 sSurveyYesNoActive;
static EWRAM_DATA bool8 sSurveyMenuVisible;
static EWRAM_DATA bool8 sSurveyDescVisible;

#define SURVEY_BORDER_TILE 0x1D5
#define SURVEY_YESNO_BASE_BLOCK 0x170

static const u8 sText_MenuCursor[] = _("▶");
static const u8 sText_MenuPad[] = _(" ");
static const u8 sSurveyColorNormal[] = { TEXT_COLOR_DARK_GRAY, TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY };
static const u8 sSurveyColorSelected[] = { TEXT_COLOR_WHITE, TEXT_COLOR_DARK_GRAY, TEXT_COLOR_LIGHT_GRAY };

static const u8 sText_DiveInAsk[] = _("Would you like to pick settings\nor dive in?");
static const u8 sText_SetUp[] = _("SET UP");
static const u8 sText_DiveIn[] = _("DIVE IN");
static const u8 sText_NuzlockeAsk[] = _("Interested in a nuzlocke?");
static const u8 sText_NuzModeAsk[] = _("How would you like to play?");
static const u8 sText_Casual[] = _("CASUAL");
static const u8 sText_HardCore[] = _("HARD-CORE");
static const u8 sText_GrindAsk[] = _("How would you like to train?");
static const u8 sText_Candy[] = _("CANDY");
static const u8 sText_CandyEv[] = _("CANDY + EV");
static const u8 sText_FreeTrain[] = _("FREE TRAIN");
static const u8 sText_ExperienceAsk[] = _("How experienced are you\nin battle?");
static const u8 sText_Rookie[] = _("ROOKIE");
static const u8 sText_Novice[] = _("NOVICE");
static const u8 sText_Average[] = _("AVERAGE");
static const u8 sText_Experienced[] = _("EXPERIENCED");
static const u8 sText_Veteran[] = _("VETERAN");
static const u8 sText_Expert[] = _("EXPERT");
static const u8 sText_LockAsk[] = _("Lock these settings until you\nbecome CHAMPION for a card mark?");
static const u8 sText_LockConfirm[] = _("Confirm lock?\nYou won't be able to change them.");
static const u8 sText_GenAsk[] = _("What generations are you\ninterested in experiencing?");
static const u8 sText_Gen13[] = _("1-3");
static const u8 sText_Gen14[] = _("1-4");
static const u8 sText_Gen15[] = _("1-5");
static const u8 sText_Gen16[] = _("1-6");
static const u8 sText_Gen17[] = _("1-7");
static const u8 sText_Gen18[] = _("1-8");
static const u8 sText_Gen19[] = _("1-9");
static const u8 sText_WildAsk[] = _("How would you like enemy\nencounters to be?");
static const u8 sText_Classic[] = _("CLASSIC");
static const u8 *const sGrindLabels[] =
{
    sText_Classic,
    sText_Candy,
    sText_CandyEv,
    sText_FreeTrain,
};
static const u8 sText_Expanded[] = _("EXPANDED");
static const u8 sText_Habitat[] = _("HABITAT");
static const u8 sText_HabLegend[] = _("HAB + LEGEND");
static const u8 sText_HabAll[] = _("HABITAT ALL");
static const u8 sText_Random[] = _("RANDOM");
static const u8 sText_RndLegend[] = _("RND + LEGEND");
static const u8 sText_RndAll[] = _("RANDOM ALL");
static const u8 sText_WeightAsk[] = _("Do you want wild encounters\nweighted or independent of strength?");
static const u8 sText_Weighted[] = _("WEIGHTED");
static const u8 sText_Independent[] = _("INDEPENDENT");
static const u8 sText_StatsAsk[] = _("Do you want classic POKéMON\nstats or rebalanced?");
static const u8 sText_Rebalanced[] = _("REBALANCED");
static const u8 sText_SettingsHint[] = _("You can visit Settings to change\nany of these later.");

static const u8 sDesc_WildClassic[] = _("Stock wild tables for each area.");
static const u8 sDesc_WildExpanded[] = _("Expanded wild tables. Gens 1-9.");
static const u8 sDesc_WildHabitat[] = _("Habitat zones. Weighted. No legends.");
static const u8 sDesc_WildHabLegend[] = _("Habitat zones. Weighted. No mythicals.");
static const u8 sDesc_WildHabAll[] = _("Habitat zones. Weighted. All Pokémon.");
static const u8 sDesc_WildRandom[] = _("Any family. Weighted. No legends.");
static const u8 sDesc_WildRndLegend[] = _("Random system. Weighted. No mythicals.");
static const u8 sDesc_WildRndAll[] = _("Random system. Weighted. All Pokémon.");

static const u8 *const sExperienceLabels[] =
{
    sText_Rookie,
    sText_Novice,
    sText_Average,
    sText_Experienced,
    sText_Veteran,
    sText_Expert,
};

// Top-to-bottom: 1-9 first so the default cursor lands on the usual pick.
static const u8 *const sGenLabels[] =
{
    sText_Gen19,
    sText_Gen18,
    sText_Gen17,
    sText_Gen16,
    sText_Gen15,
    sText_Gen14,
    sText_Gen13,
};

static const u8 *const sWildDescs[] =
{
    [WILD_ENCOUNTER_CLASSIC]        = sDesc_WildClassic,
    [WILD_ENCOUNTER_EXPANDED]       = sDesc_WildExpanded,
    [WILD_ENCOUNTER_HABITAT]        = sDesc_WildHabitat,
    [WILD_ENCOUNTER_RANDOM]         = sDesc_WildRandom,
    [WILD_ENCOUNTER_HABITAT_LEGEND] = sDesc_WildHabLegend,
    [WILD_ENCOUNTER_HABITAT_ALL]    = sDesc_WildHabAll,
    [WILD_ENCOUNTER_RANDOM_LEGEND]  = sDesc_WildRndLegend,
    [WILD_ENCOUNTER_RANDOM_ALL]     = sDesc_WildRndAll,
};

static const u8 *const sWildLabels[] =
{
    [WILD_ENCOUNTER_CLASSIC]        = sText_Classic,
    [WILD_ENCOUNTER_EXPANDED]       = sText_Expanded,
    [WILD_ENCOUNTER_HABITAT]        = sText_Habitat,
    [WILD_ENCOUNTER_RANDOM]         = sText_Random,
    [WILD_ENCOUNTER_HABITAT_LEGEND] = sText_HabLegend,
    [WILD_ENCOUNTER_HABITAT_ALL]    = sText_HabAll,
    [WILD_ENCOUNTER_RANDOM_LEGEND]  = sText_RndLegend,
    [WILD_ENCOUNTER_RANDOM_ALL]     = sText_RndAll,
};

static const u8 sWildOrderAll[] =
{
    WILD_ENCOUNTER_CLASSIC,
    WILD_ENCOUNTER_EXPANDED,
    WILD_ENCOUNTER_HABITAT,
    WILD_ENCOUNTER_HABITAT_LEGEND,
    WILD_ENCOUNTER_HABITAT_ALL,
    WILD_ENCOUNTER_RANDOM,
    WILD_ENCOUNTER_RANDOM_LEGEND,
    WILD_ENCOUNTER_RANDOM_ALL,
};

static const u16 sSurveyBgPal[] = INCBIN_U16("graphics/interface/main_menu_bg.gbapal");
static const u16 sSurveyTextPal[] = INCBIN_U16("graphics/interface/main_menu_text.gbapal");

static const struct BgTemplate sSurveyBgTemplates[] =
{
    {
        .bg = 0,
        .charBaseIndex = 0,
        .mapBaseIndex = 31,
        .screenSize = 0,
        .paletteMode = 0,
        .priority = 0,
        .baseTile = 0
    }
};

// Fixed windows (no AddWindow against an intro scene).
static const struct WindowTemplate sSurveyWindowTemplates[] =
{
    [WIN_SURVEY_DIALOG] =
    {
        .bg = 0,
        .tilemapLeft = 2,
        .tilemapTop = 15,
        .width = 26,
        .height = 4,
        .paletteNum = 15,
        .baseBlock = 1,
    },
    [WIN_SURVEY_MENU] =
    {
        .bg = 0,
        .tilemapLeft = 1,
        .tilemapTop = 1,
        .width = 14,
        .height = 13,
        .paletteNum = 15,
        .baseBlock = 0x69,
    },
    [WIN_SURVEY_DESC] =
    {
        .bg = 0,
        .tilemapLeft = 16,
        .tilemapTop = 1,
        .width = 13,
        .height = 6,
        .paletteNum = 15,
        .baseBlock = 0x11F,
    },
    DUMMY_WIN_TEMPLATE
};

static const struct WindowTemplate sSurveyYesNoTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 6,
    .height = 4,
    .paletteNum = 15,
    .baseBlock = SURVEY_YESNO_BASE_BLOCK,
};

static void Task_NewGameSurvey(u8 taskId);
static void Survey_BeginStep(u8 taskId);
static void Survey_CloseChoiceUi(void);
static void Survey_PrintQuestion(const u8 *str);
static void Survey_ShowYesNo(void);
static void Survey_ShowMenu(const u8 *const *labels, u8 count);
static void Survey_ShowWildMenu(void);
static void Survey_RedrawMenuChoices(void);
static void Survey_UpdateWildDesc(void);
static void Survey_MapWildToRosters(u8 wildMode);
static void Survey_Finish(u8 taskId);
static void Survey_LoadFrameTiles(void);

static void Survey_LoadFrameTiles(void)
{
    // Match main-menu / region-select: frame tiles + pal slot 2, draw with pal 15 text colors.
    LoadBgTiles(0, GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->tiles, 0x120, SURVEY_BORDER_TILE);
    LoadPalette(GetWindowFrameTilesPal(gSaveBlock2Ptr->optionsWindowFrameType)->pal, BG_PLTT_ID(2), PLTT_SIZE_4BPP);
    sSurveyBorderTile = SURVEY_BORDER_TILE;
}

static void Survey_CloseChoiceUi(void)
{
    if (sSurveyYesNoActive)
    {
        EraseYesNoWindow();
        sSurveyYesNoActive = FALSE;
    }
    if (sSurveyMenuVisible)
    {
        ClearStdWindowAndFrameToTransparent(WIN_SURVEY_MENU, FALSE);
        ClearWindowTilemap(WIN_SURVEY_MENU);
        sSurveyMenuVisible = FALSE;
    }
    if (sSurveyDescVisible)
    {
        ClearStdWindowAndFrameToTransparent(WIN_SURVEY_DESC, FALSE);
        ClearWindowTilemap(WIN_SURVEY_DESC);
        sSurveyDescVisible = FALSE;
    }
    CopyBgTilemapBufferToVram(0);
}

static u8 Survey_RowHeight(void)
{
    return (sSurveyChoiceCount > 6) ? 12 : 16;
}

static void Survey_RedrawMenuChoices(void)
{
    u8 i;
    u8 font = sSurveyMenuIsWild ? FONT_NARROW : FONT_NORMAL;
    u8 winW;
    u8 rowH = Survey_RowHeight();

    if (!sSurveyMenuVisible || sSurveyChoiceCount == 0)
        return;

    winW = GetWindowAttribute(WIN_SURVEY_MENU, WINDOW_WIDTH) * 8;
    FillWindowPixelBuffer(WIN_SURVEY_MENU, PIXEL_FILL(1));
    for (i = 0; i < sSurveyChoiceCount; i++)
    {
        const u8 *label;
        const u8 *colors;
        u8 y = 1 + i * rowH;

        if (sSurveyMenuIsWild)
            label = sWildLabels[sSurveyWildChoices[i]];
        else
            label = sSurveyMenuLabels[i];

        if (i == sSurveyCursor)
        {
            colors = sSurveyColorSelected;
            FillWindowPixelRect(WIN_SURVEY_MENU, PIXEL_FILL(2), 1, y - 1, winW - 2, rowH - 2);
            AddTextPrinterParameterized4(WIN_SURVEY_MENU, font, 2, y, 0, 0, colors, TEXT_SKIP_DRAW, sText_MenuCursor);
        }
        else
        {
            colors = sSurveyColorNormal;
            AddTextPrinterParameterized4(WIN_SURVEY_MENU, font, 2, y, 0, 0, colors, TEXT_SKIP_DRAW, sText_MenuPad);
        }
        AddTextPrinterParameterized4(WIN_SURVEY_MENU, font, 14, y, 0, 0, colors, TEXT_SKIP_DRAW, label);
    }
    PutWindowTilemap(WIN_SURVEY_MENU);
    CopyWindowToVram(WIN_SURVEY_MENU, COPYWIN_FULL);
}

bool8 NewGameSurvey_HasStagedAnswers(void)
{
    return sSurveyStaging.valid;
}

void ApplyStagedNewGameSurvey(void)
{
    if (!sSurveyStaging.valid)
        return;

    if (sSurveyStaging.nuzlockeOn)
    {
        VarSet(VAR_0x8004, sSurveyStaging.nuzlockePreset);
        ApplyNuzlockeSchoolPreset();
    }

    gSaveBlock2Ptr->diffAI = sSurveyStaging.diffAI;
    gSaveBlock2Ptr->diffLevel = sSurveyStaging.diffLevel;
    gSaveBlock3Ptr->grindMode = sSurveyStaging.grindMode;
    gSaveBlock3Ptr->gen1To = sSurveyStaging.gen1To;
    SetWildEncounterMode(sSurveyStaging.wildMode);
    gSaveBlock2Ptr->enemyRosters = sSurveyStaging.enemyRosters;
    gSaveBlock2Ptr->diffBossRosters = sSurveyStaging.diffBossRosters;
    gSaveBlock2Ptr->wildWeightsOff = sSurveyStaging.wildWeightsOff;
    gSaveBlock2Ptr->diffStatEvolve = sSurveyStaging.diffStatEvolve;

    if (sSurveyStaging.locked)
    {
        LockDifficulty();
        FlagSet(FLAG_DIFF_LOCKED);
    }
    else
    {
        UnlockDifficulty();
        FlagClear(FLAG_DIFF_LOCKED);
    }

    // Do not call ClampModesForGenCap here: Random may keep RANDOM/DYNAMIC
    // under a lower gen cap, matching the survey mapping.
    sSurveyStaging.valid = FALSE;
}

void StartNewGameSurvey(u8 taskId, TaskFunc resumeFunc, u16 borderTile)
{
    (void)borderTile;

    memset(&sSurveyStaging, 0, sizeof(sSurveyStaging));
    sSurveyYesNoActive = FALSE;
    sSurveyMenuVisible = FALSE;
    sSurveyDescVisible = FALSE;
    sSurveyStaging.valid = TRUE;
    sSurveyStaging.nuzlockeOn = FALSE;
    sSurveyStaging.nuzlockePreset = 0;
    sSurveyStaging.grindMode = OPTIONS_GRIND_CLASSIC;
    sSurveyStaging.diffAI = 3;
    sSurveyStaging.diffLevel = 3;
    sSurveyStaging.locked = FALSE;
    sSurveyStaging.gen1To = GEN1_TO_9;
    sSurveyStaging.wildMode = WILD_ENCOUNTER_HABITAT;
    sSurveyStaging.enemyRosters = ENEMY_ROSTERS_SEEDED;
    sSurveyStaging.diffBossRosters = 1;
    sSurveyStaging.wildWeightsOff = FALSE;
    sSurveyStaging.diffStatEvolve = 1;

    sSurveyResumeFunc = resumeFunc;
    sSurveyStep = SURVEY_STEP_DIVE_IN;
    sSurveyPhase = SURVEY_PHASE_PRINT;
    sSurveyCursor = 0;

    SetGpuReg(REG_OFFSET_DISPCNT, DISPCNT_OBJ_ON | DISPCNT_OBJ_1D_MAP);
    SetGpuReg(REG_OFFSET_BLDCNT, 0);
    SetGpuReg(REG_OFFSET_BLDALPHA, 0);
    SetGpuReg(REG_OFFSET_BLDY, 0);
    ScanlineEffect_Stop();
    ResetBgsAndClearDma3BusyFlags(0);
    InitBgsFromTemplates(0, sSurveyBgTemplates, ARRAY_COUNT(sSurveyBgTemplates));
    InitWindows(sSurveyWindowTemplates);
    DeactivateAllTextPrinters();
    ResetSpriteData();
    FreeAllSpritePalettes();

    LoadPalette(sSurveyBgPal, BG_PLTT_ID(0), PLTT_SIZE_4BPP);
    LoadPalette(sSurveyTextPal, BG_PLTT_ID(15), PLTT_SIZE_4BPP);
    Survey_LoadFrameTiles();
    FillBgTilemapBufferRect_Palette0(0, 0, 0, 0, DISPLAY_TILE_WIDTH, DISPLAY_TILE_HEIGHT);
    ShowBg(0);

    DrawStdFrameWithCustomTileAndPalette(WIN_SURVEY_DIALOG, FALSE, sSurveyBorderTile, 15);
    FillWindowPixelBuffer(WIN_SURVEY_DIALOG, PIXEL_FILL(1));
    PutWindowTilemap(WIN_SURVEY_DIALOG);
    CopyWindowToVram(WIN_SURVEY_DIALOG, COPYWIN_FULL);

    BeginNormalPaletteFade(PALETTES_ALL, 0, 16, 0, RGB_BLACK);
    gTasks[taskId].func = Task_NewGameSurvey;
    Survey_BeginStep(taskId);
}

static void Survey_PrintQuestion(const u8 *str)
{
    FillWindowPixelBuffer(WIN_SURVEY_DIALOG, PIXEL_FILL(1));
    AddTextPrinterParameterized2(WIN_SURVEY_DIALOG, FONT_NORMAL, str, 0, NULL,
                                  TEXT_COLOR_DARK_GRAY, TEXT_COLOR_WHITE, TEXT_COLOR_LIGHT_GRAY);
    PutWindowTilemap(WIN_SURVEY_DIALOG);
    CopyWindowToVram(WIN_SURVEY_DIALOG, COPYWIN_FULL);
}

static void Survey_ShowYesNo(void)
{
    Survey_CloseChoiceUi();
    CreateYesNoMenu(&sSurveyYesNoTemplate, sSurveyBorderTile, 15, 0);
    sSurveyYesNoActive = TRUE;
}

static void Survey_ShowMenu(const u8 *const *labels, u8 count)
{
    u8 rowH;

    Survey_CloseChoiceUi();
    sSurveyMenuLabels = labels;
    sSurveyMenuIsWild = FALSE;
    sSurveyChoiceCount = count;
    sSurveyCursor = 0;
    rowH = Survey_RowHeight();

    DrawStdFrameWithCustomTileAndPalette(WIN_SURVEY_MENU, FALSE, sSurveyBorderTile, 15);
    sSurveyMenuVisible = TRUE;
    InitMenuNormal(WIN_SURVEY_MENU, FONT_NORMAL, 0, 1, rowH, count, 0);
    Survey_RedrawMenuChoices();
}

static void Survey_BuildWildChoices(void)
{
    u8 i;
    u8 count = 0;

    for (i = 0; i < ARRAY_COUNT(sWildOrderAll); i++)
    {
        u8 mode = sWildOrderAll[i];
        if (mode == WILD_ENCOUNTER_EXPANDED && sSurveyStaging.gen1To != GEN1_TO_9)
            continue;
        sSurveyWildChoices[count++] = mode;
    }
    sSurveyChoiceCount = count;
}

static void Survey_UpdateWildDesc(void)
{
    u8 mode = sSurveyWildChoices[sSurveyCursor];
    if (!sSurveyDescVisible)
        return;
    FillWindowPixelBuffer(WIN_SURVEY_DESC, PIXEL_FILL(1));
    AddTextPrinterParameterized(WIN_SURVEY_DESC, FONT_NORMAL, sWildDescs[mode], 2, 1, TEXT_SKIP_DRAW, NULL);
    PutWindowTilemap(WIN_SURVEY_DESC);
    CopyWindowToVram(WIN_SURVEY_DESC, COPYWIN_FULL);
}

static void Survey_ShowWildMenu(void)
{
    u8 rowH;

    Survey_BuildWildChoices();
    Survey_CloseChoiceUi();

    sSurveyMenuLabels = NULL;
    sSurveyMenuIsWild = TRUE;
    sSurveyCursor = 0;
    rowH = Survey_RowHeight();

    DrawStdFrameWithCustomTileAndPalette(WIN_SURVEY_MENU, FALSE, sSurveyBorderTile, 15);
    sSurveyMenuVisible = TRUE;
    InitMenuNormal(WIN_SURVEY_MENU, FONT_NARROW, 0, 1, rowH, sSurveyChoiceCount, 0);
    Survey_RedrawMenuChoices();

    DrawStdFrameWithCustomTileAndPalette(WIN_SURVEY_DESC, FALSE, sSurveyBorderTile, 15);
    sSurveyDescVisible = TRUE;
    Survey_UpdateWildDesc();
}

static void Survey_MapWildToRosters(u8 wildMode)
{
    sSurveyStaging.wildMode = wildMode;
    switch (wildMode)
    {
    case WILD_ENCOUNTER_CLASSIC:
        sSurveyStaging.enemyRosters = ENEMY_ROSTERS_CLASSIC;
        sSurveyStaging.diffBossRosters = 0;
        break;
    case WILD_ENCOUNTER_RANDOM:
    case WILD_ENCOUNTER_RANDOM_LEGEND:
    case WILD_ENCOUNTER_RANDOM_ALL:
        sSurveyStaging.enemyRosters = ENEMY_ROSTERS_RANDOM;
        sSurveyStaging.diffBossRosters = 2;
        break;
    case WILD_ENCOUNTER_EXPANDED:
    case WILD_ENCOUNTER_HABITAT:
    case WILD_ENCOUNTER_HABITAT_LEGEND:
    case WILD_ENCOUNTER_HABITAT_ALL:
    default:
        sSurveyStaging.enemyRosters = ENEMY_ROSTERS_SEEDED;
        sSurveyStaging.diffBossRosters = 1;
        break;
    }
}

static void Survey_BeginStep(u8 taskId)
{
    Survey_CloseChoiceUi();
    sSurveyPhase = SURVEY_PHASE_PRINT;

    switch (sSurveyStep)
    {
    case SURVEY_STEP_DIVE_IN:
        Survey_PrintQuestion(sText_DiveInAsk);
        break;
    case SURVEY_STEP_NUZLOCKE:
        Survey_PrintQuestion(sText_NuzlockeAsk);
        break;
    case SURVEY_STEP_NUZ_MODE:
        Survey_PrintQuestion(sText_NuzModeAsk);
        break;
    case SURVEY_STEP_GRIND:
        Survey_PrintQuestion(sText_GrindAsk);
        break;
    case SURVEY_STEP_EXPERIENCE:
        Survey_PrintQuestion(sText_ExperienceAsk);
        break;
    case SURVEY_STEP_LOCK_ASK:
        Survey_PrintQuestion(sText_LockAsk);
        break;
    case SURVEY_STEP_LOCK_CONFIRM:
        Survey_PrintQuestion(sText_LockConfirm);
        break;
    case SURVEY_STEP_GENERATION:
        Survey_PrintQuestion(sText_GenAsk);
        break;
    case SURVEY_STEP_WILD:
        Survey_PrintQuestion(sText_WildAsk);
        break;
    case SURVEY_STEP_WEIGHT:
        Survey_PrintQuestion(sText_WeightAsk);
        break;
    case SURVEY_STEP_STATS:
        Survey_PrintQuestion(sText_StatsAsk);
        break;
    case SURVEY_STEP_HINT:
        Survey_PrintQuestion(sText_SettingsHint);
        break;
    case SURVEY_STEP_DONE:
    default:
        Survey_Finish(taskId);
        return;
    }
}

static void Survey_AdvanceAfterPrint(u8 taskId)
{
    switch (sSurveyStep)
    {
    case SURVEY_STEP_NUZLOCKE:
    case SURVEY_STEP_LOCK_ASK:
    case SURVEY_STEP_LOCK_CONFIRM:
        sSurveyPhase = SURVEY_PHASE_YESNO;
        Survey_ShowYesNo();
        break;
    case SURVEY_STEP_DIVE_IN:
    {
        static const u8 *const labels[] = { sText_SetUp, sText_DiveIn };
        sSurveyPhase = SURVEY_PHASE_MENU;
        Survey_ShowMenu(labels, 2);
        break;
    }
    case SURVEY_STEP_NUZ_MODE:
    {
        static const u8 *const labels[] = { sText_Casual, sText_HardCore };
        sSurveyPhase = SURVEY_PHASE_MENU;
        Survey_ShowMenu(labels, 2);
        break;
    }
    case SURVEY_STEP_GRIND:
        sSurveyPhase = SURVEY_PHASE_MENU;
        Survey_ShowMenu(sGrindLabels, ARRAY_COUNT(sGrindLabels));
        break;
    case SURVEY_STEP_EXPERIENCE:
        sSurveyPhase = SURVEY_PHASE_MENU;
        Survey_ShowMenu(sExperienceLabels, ARRAY_COUNT(sExperienceLabels));
        break;
    case SURVEY_STEP_GENERATION:
        sSurveyPhase = SURVEY_PHASE_MENU;
        Survey_ShowMenu(sGenLabels, ARRAY_COUNT(sGenLabels));
        break;
    case SURVEY_STEP_WILD:
        sSurveyPhase = SURVEY_PHASE_MENU;
        Survey_ShowWildMenu();
        break;
    case SURVEY_STEP_WEIGHT:
    {
        static const u8 *const labels[] = { sText_Weighted, sText_Independent };
        sSurveyPhase = SURVEY_PHASE_MENU;
        Survey_ShowMenu(labels, 2);
        break;
    }
    case SURVEY_STEP_STATS:
    {
        static const u8 *const labels[] = { sText_Classic, sText_Rebalanced };
        sSurveyPhase = SURVEY_PHASE_MENU;
        Survey_ShowMenu(labels, 2);
        break;
    }
    case SURVEY_STEP_HINT:
        sSurveyPhase = SURVEY_PHASE_PRINT;
        break;
    default:
        Survey_Finish(taskId);
        break;
    }
}

static void Survey_HandleYesNo(u8 taskId, s8 input)
{
    if (input == MENU_NOTHING_CHOSEN)
        return;

    // Menu_ProcessInputNoWrapClearOnChoose already erased the yes/no window.
    sSurveyYesNoActive = FALSE;
    PlaySE(SE_SELECT);
    switch (sSurveyStep)
    {
    case SURVEY_STEP_NUZLOCKE:
        if (input == 0) // YES
        {
            sSurveyStaging.nuzlockeOn = TRUE;
            sSurveyStep = SURVEY_STEP_NUZ_MODE;
        }
        else
        {
            sSurveyStaging.nuzlockeOn = FALSE;
            sSurveyStep = SURVEY_STEP_GRIND;
        }
        break;
    case SURVEY_STEP_LOCK_ASK:
        if (input == 0)
            sSurveyStep = SURVEY_STEP_LOCK_CONFIRM;
        else
        {
            sSurveyStaging.locked = FALSE;
            sSurveyStep = SURVEY_STEP_GENERATION;
        }
        break;
    case SURVEY_STEP_LOCK_CONFIRM:
        sSurveyStaging.locked = (input == 0);
        sSurveyStep = SURVEY_STEP_GENERATION;
        break;
    default:
        break;
    }
    Survey_BeginStep(taskId);
}

static void Survey_HandleMenuChoice(u8 taskId, u8 choice)
{
    PlaySE(SE_SELECT);
    switch (sSurveyStep)
    {
    case SURVEY_STEP_DIVE_IN:
        if (choice == 0) // SET UP
        {
            sSurveyStep = SURVEY_STEP_NUZLOCKE;
        }
        else // DIVE IN — keep staged defaults, skip remaining questions
        {
            sSurveyStep = SURVEY_STEP_DONE;
        }
        break;
    case SURVEY_STEP_NUZ_MODE:
        sSurveyStaging.nuzlockePreset = choice; // 0 Casual, 1 Hard-Core
        sSurveyStep = SURVEY_STEP_GRIND;
        break;
    case SURVEY_STEP_GRIND:
        sSurveyStaging.grindMode = choice; // OPTIONS_GRIND_*
        sSurveyStep = SURVEY_STEP_EXPERIENCE;
        break;
    case SURVEY_STEP_EXPERIENCE:
        sSurveyStaging.diffAI = choice + 1; // Rookie=1 .. Expert=6
        sSurveyStaging.diffLevel = choice + 1;
        if (sSurveyStaging.diffLevel >= 4)
            sSurveyStep = SURVEY_STEP_LOCK_ASK;
        else
        {
            sSurveyStaging.locked = FALSE;
            sSurveyStep = SURVEY_STEP_GENERATION;
        }
        break;
    case SURVEY_STEP_GENERATION:
        // Menu is shown 1-9 .. 1-3; map cursor back to GEN1_TO_* values.
        sSurveyStaging.gen1To = GEN1_TO_9 - choice;
        sSurveyStep = SURVEY_STEP_WILD;
        break;
    case SURVEY_STEP_WILD:
        Survey_MapWildToRosters(sSurveyWildChoices[choice]);
        sSurveyStep = SURVEY_STEP_WEIGHT;
        break;
    case SURVEY_STEP_WEIGHT:
        sSurveyStaging.wildWeightsOff = (choice != 0); // 0 Weighted, 1 Independent
        sSurveyStep = SURVEY_STEP_STATS;
        break;
    case SURVEY_STEP_STATS:
        sSurveyStaging.diffStatEvolve = choice; // 0 Classic, 1 Rebalanced
        if (!sSurveyStaging.locked)
            sSurveyStep = SURVEY_STEP_HINT;
        else
            sSurveyStep = SURVEY_STEP_DONE;
        break;
    default:
        sSurveyStep = SURVEY_STEP_DONE;
        break;
    }
    Survey_CloseChoiceUi();
    Survey_BeginStep(taskId);
}

static void Survey_Finish(u8 taskId)
{
    TaskFunc resume = sSurveyResumeFunc;

    Survey_CloseChoiceUi();
    ClearStdWindowAndFrameToTransparent(WIN_SURVEY_DIALOG, FALSE);
    ClearWindowTilemap(WIN_SURVEY_DIALOG);
    CopyBgTilemapBufferToVram(0);
    FreeAllWindowBuffers();
    sSurveyResumeFunc = NULL;
    if (resume != NULL)
        gTasks[taskId].func = resume;
}

static void Task_NewGameSurvey(u8 taskId)
{
    s8 input;

    if (gPaletteFade.active)
        return;

    switch (sSurveyPhase)
    {
    case SURVEY_PHASE_PRINT:
        if (IsTextPrinterActiveOnWindow(WIN_SURVEY_DIALOG))
            return;
        if (sSurveyStep == SURVEY_STEP_HINT)
        {
            if (JOY_NEW(A_BUTTON | B_BUTTON))
            {
                PlaySE(SE_SELECT);
                sSurveyStep = SURVEY_STEP_DONE;
                Survey_BeginStep(taskId);
            }
            return;
        }
        Survey_AdvanceAfterPrint(taskId);
        break;
    case SURVEY_PHASE_YESNO:
        input = Menu_ProcessInputNoWrapClearOnChoose();
        Survey_HandleYesNo(taskId, input);
        break;
    case SURVEY_PHASE_MENU:
        input = Menu_ProcessInputNoWrap();
        if (input == MENU_NOTHING_CHOSEN)
        {
            u8 newCursor = Menu_GetCursorPos();
            if (newCursor != sSurveyCursor && newCursor < sSurveyChoiceCount)
            {
                sSurveyCursor = newCursor;
                Survey_RedrawMenuChoices();
                if (sSurveyStep == SURVEY_STEP_WILD)
                    Survey_UpdateWildDesc();
            }
            return;
        }
        if (input == MENU_B_PRESSED)
            return;
        if (input >= 0 && input < sSurveyChoiceCount)
            Survey_HandleMenuChoice(taskId, (u8)input);
        break;
    }
}
