#include "global.h"
#include "legend_hunt.h"
#include "event_scripts.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "constants/maps.h"
#include "strings.h"
#include "new_game.h"
#include "new_game_survey.h"
#include "random.h"
#include "pokemon.h"
#include "roamer.h"
#include "pokemon_size_record.h"
#include "script.h"
#include "lottery_corner.h"
#include "play_time.h"
#include "mauville_old_man.h"
#include "match_call.h"
#include "lilycove_lady.h"
#include "load_save.h"
#include "pokeblock.h"
#include "dewford_trend.h"
#include "berry.h"
#include "rtc.h"
#include "siirtc.h"
#include "easy_chat.h"
#include "event_data.h"
#include "money.h"
#include "trainer_hill.h"
#include "trainer_tower.h"
#include "tv.h"
#include "coins.h"
#include "text.h"
#include "overworld.h"
#include "mail.h"
#include "battle_records.h"
#include "item.h"
#include "pokedex.h"
#include "apprentice.h"
#include "frontier_util.h"
#include "pokedex.h"
#include "save.h"
#include "link_rfu.h"
#include "main.h"
#include "contest.h"
#include "item_menu.h"
#include "pokemon_storage_system.h"
#include "pokemon_jump.h"
#include "decoration_inventory.h"
#include "secret_base.h"
#include "string_util.h"
#include "player_pc.h"
#include "field_specials.h"
#include "berry_powder.h"
#include "mystery_gift.h"
#include "union_room_chat.h"
#include "constants/map_groups.h"
#include "constants/items.h"
#include "difficulty.h"
#include "wild_encounter.h"
#include "follower_npc.h"
#include "player_level.h"
#include "constants/regions.h"
#include "regions.h"

static EWRAM_DATA u8 sResetStartRegion;
static EWRAM_DATA bool8 sResetPlusRun;

void Special_SetResetStartHoenn(void)
{
    sResetStartRegion = REGION_HOENN;
}

void Special_SetResetStartKanto(void)
{
    sResetStartRegion = REGION_KANTO;
}

void Special_MarkResetPlusRun(void)
{
    sResetPlusRun = TRUE;
}

void Special_MarkResetStandardRun(void)
{
    sResetPlusRun = FALSE;
}

void Special_GetResetStartRegion(void)
{
    gSpecialVar_Result = sResetStartRegion == REGION_KANTO ? REGION_KANTO : REGION_HOENN;
}

void Special_BufferRivalName(void)
{
    StringCopy(gStringVar1, gSaveBlock2Ptr->rivalName);
}

void Special_EnsureRivalNamedGary(void)
{
    if (gSaveBlock2Ptr->rivalName[0] == EOS)
        StringCopy(gSaveBlock2Ptr->rivalName, COMPOUND_STRING("Gary"));
}

static EWRAM_DATA u8 sRegionTravelLabReturn;

void Special_SetRegionTravelLabReturn(void)
{
    sRegionTravelLabReturn = gSpecialVar_0x8004;
}

void Special_TakeRegionTravelLabReturn(void)
{
    gSpecialVar_Result = sRegionTravelLabReturn;
    sRegionTravelLabReturn = REGION_NONE;
}

void Special_ClearRegionTravelLabReturn(void)
{
    sRegionTravelLabReturn = REGION_NONE;
}

void Special_GetCurrentRegionForTravel(void)
{
    gSpecialVar_Result = GetCurrentRegion();
}

extern const u8 EventScript_ResetAllMapFlags[];
extern const u8 EventScript_ResetAllMapFlagsFrlg[];
extern const u8 EventScript_SetFlagIsFrlg[];

static void ClearFrontierRecord(void);
static void WarpToTruck(void);
static void ResetMiniGamesRecords(void);
static void ResetItemFlags(void);
static void ResetDexNav(void);

EWRAM_DATA bool8 gDifferentSaveFile = FALSE;
EWRAM_DATA bool8 gEnableContestDebugging = FALSE;

static const struct ContestWinner sContestWinnerPicDummy =
{
    .monName = _(""),
    .trainerName = _("")
};

void SetTrainerId(u32 trainerId, u8 *dst)
{
    dst[0] = trainerId;
    dst[1] = trainerId >> 8;
    dst[2] = trainerId >> 16;
    dst[3] = trainerId >> 24;
}

u32 GetTrainerId(u8 *trainerId)
{
    return (trainerId[3] << 24) | (trainerId[2] << 16) | (trainerId[1] << 8) | (trainerId[0]);
}

void CopyTrainerId(u8 *dst, u8 *src)
{
    s32 i;
    for (i = 0; i < TRAINER_ID_LENGTH; i++)
        dst[i] = src[i];
}

static void InitPlayerTrainerId(void)
{
    u32 trainerId = (Random() << 16) | GetGeneratedTrainerIdLower();
    SetTrainerId(trainerId, gSaveBlock2Ptr->playerTrainerId);
}

// L=A isnt set here for some reason.
static void SetDefaultOptions(void)
{
    gSaveBlock2Ptr->optionsTextSpeed = OPTIONS_TEXT_SPEED_MID;
    gSaveBlock2Ptr->optionsWindowFrameType = 0;
    gSaveBlock2Ptr->optionsSound = OPTIONS_SOUND_MONO;
    gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
    gSaveBlock2Ptr->optionsBattleSceneOff = FALSE;
    gSaveBlock2Ptr->regionMapZoom = FALSE;
    gSaveBlock2Ptr->optionsBattleSpeed = OPTIONS_BATTLE_SPEED_CLASSIC;
    gSaveBlock2Ptr->optionsRunShoes = OPTIONS_RUN_B_TO_WALK; // - NNNN3 -
    gSaveBlock2Ptr->optionsFollowersLegacy = 0; // legacy ON bit; real value on SaveBlock3
    gSaveBlock2Ptr->playerLevelMode = OPTIONS_PLAYER_LEVEL_NORMAL;
    gSaveBlock2Ptr->playerLevel = 1;
    gSaveBlock2Ptr->playerXp = 0;
    gSaveBlock2Ptr->xpRate = OPTIONS_XP_RATE_SMOOTH;
    gSaveBlock2Ptr->xpCap = OPTIONS_XP_CAP_CLASSIC;
    gSaveBlock2Ptr->battleItems = NUZ_ITEMS_CLASSIC;
    gSaveBlock2Ptr->wildWeightsOff = FALSE;
}

static void ClearPokedexFlags(void)
{
    gUnusedPokedexU8 = 0;
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    memset(&gSaveBlock1Ptr->dexSeen, 0, sizeof(gSaveBlock1Ptr->dexSeen));
}

void ClearAllContestWinnerPics(void)
{
    s32 i;

    ClearContestWinnerPicsInContestHall();

    // Clear Museum paintings
    for (i = MUSEUM_CONTEST_WINNERS_START; i < NUM_CONTEST_WINNERS; i++)
        gSaveBlock1Ptr->contestWinners[i] = sContestWinnerPicDummy;
}

static void ClearFrontierRecord(void)
{
    CpuFill32(0, &gSaveBlock2Ptr->frontier, sizeof(gSaveBlock2Ptr->frontier));

    gSaveBlock2Ptr->frontier.opponentNames[0][0] = EOS;
    gSaveBlock2Ptr->frontier.opponentNames[1][0] = EOS;
}

static void WarpToTruck(void)
{
    if (gSaveBlock2Ptr->playerRegion == REGION_KANTO)
        SetWarpDestination(MAP_GROUP(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), MAP_NUM(MAP_PALLET_TOWN_PLAYERS_HOUSE_2F), WARP_ID_NONE, 6, 6);
    else
        SetWarpDestination(MAP_GROUP(MAP_INSIDE_OF_TRUCK), MAP_NUM(MAP_INSIDE_OF_TRUCK), WARP_ID_NONE, -1, -1);
    WarpIntoMap();
}

void Sav2_ClearSetDefault(void)
{
    ClearSav2();
    SetDefaultOptions();
}

void ResetMenuAndMonGlobals(void)
{
    gDifferentSaveFile = FALSE;
    ResetPokedexScrollPositions();
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetBagScrollPositions();
    ResetPokeblockScrollPositions();
}

void NewGameInitData(void)
{
    u8 rivalName[PLAYER_NAME_LENGTH + 1];
    if (gSaveFileStatus == SAVE_STATUS_EMPTY || gSaveFileStatus == SAVE_STATUS_CORRUPT)
        RtcReset();

    StringCopy(rivalName, gSaveBlock2Ptr->rivalName);
    gDifferentSaveFile = TRUE;
    gSaveBlock2Ptr->encryptionKey = 0;
    ZeroPlayerPartyMons();
    ZeroEnemyPartyMons();
    ResetPokedex();
    ClearFrontierRecord();
    ClearSav1();
    ClearSav3();
    ClearAllMail();
    gSaveBlock2Ptr->specialSaveWarpFlags = 0;
    gSaveBlock2Ptr->gcnLinkFlags = 0;
    InitPlayerTrainerId();
    PlayTimeCounter_Reset();
    ClearPokedexFlags();
    InitEventData();
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    SetMoney(&gSaveBlock1Ptr->money, 3000);
    SetCoins(0);
    ResetLinkContestBoolean();
    ResetGameStats();
    ClearAllContestWinnerPics();
    ClearPlayerLinkBattleRecords();
    InitSeedotSizeRecord();
    InitLotadSizeRecord();
    gPartiesCount[B_TRAINER_0] = 0;
    ZeroPlayerPartyMons();
    ResetPokemonStorageSystem();
    DeactivateAllRoamers();
    gSaveBlock1Ptr->registeredItem = ITEM_NONE;
    ClearBag();
    NewGameInitPCItems();
    ClearPokeblocks();
    ClearDecorationInventories();
    InitEasyChatPhrases();
    SetMauvilleOldMan();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    WarpToTruck();
    RunScriptImmediately(EventScript_ResetAllMapFlagsFrlg);
    RunScriptImmediately(EventScript_ResetAllMapFlags);
    if (gSaveBlock2Ptr->playerRegion == REGION_KANTO)
        RunScriptImmediately(EventScript_SetFlagIsFrlg);
    StringCopy(gSaveBlock2Ptr->rivalName, rivalName);
    ResetMiniGamesRecords();
    InitUnionRoomChatRegisteredTexts();
    InitLilycoveLady();
    ResetAllApprenticeData();
    ClearRankingHallRecords();
    InitMatchCallCounters();
    ClearMysteryGift();
    WipeTrainerNameRecords();
    ResetTrainerHillResults();
    ResetTrainerTowerResults();
    ResetContestLinkResults();
    SetCurrentDifficultyLevel(DIFFICULTY_NORMAL);
    ResetItemFlags();
    ResetDexNav();
    ClearFollowerNPCData();
    // Custom systems defaults (SaveBlock3 cleared above). Keep Crossroads rivalName/playerRegion/warps.
    gSaveBlock2Ptr->diffShop = 0;
    gSaveBlock2Ptr->diffAI = 3;
    gSaveBlock2Ptr->diffLevel = 3;
    gSaveBlock2Ptr->diffBossRosters = 1;
    gSaveBlock2Ptr->enemyRosters = ENEMY_ROSTERS_SEEDED;
    gSaveBlock2Ptr->diffStatEvolve = 1; // Rebalanced
    gSaveBlock2Ptr->isDifficultyLocked = FALSE;
    SetWildEncounterMode(WILD_ENCOUNTER_HABITAT);
    gSaveBlock3Ptr->physSpecSplit = PHYS_SPEC_ON;
    gSaveBlock3Ptr->gen1To = GEN1_TO_9;
    gSaveBlock3Ptr->grindMode = OPTIONS_GRIND_CLASSIC;
    gSaveBlock3Ptr->shinyOdds = OPTIONS_SHINY_CLASSIC;
    gSaveBlock3Ptr->xpShare = OPTIONS_XP_SHARE_OFF;
    gSaveBlock3Ptr->optionsFollowers = OPTIONS_FOLLOWERS_SMART;
    gSaveBlock3Ptr->optionsVolume = OPTIONS_VOLUME_100;
    gSaveBlock3Ptr->followersMigrated = TRUE;
    gSaveBlock3Ptr->bossResetCount = 0;
    gSaveBlock2Ptr->overworldWild = OPTIONS_OW_WILD_ON;
    gSaveBlock2Ptr->playerLevelMode = OPTIONS_PLAYER_LEVEL_NORMAL;
    gSaveBlock2Ptr->playerLevel = 1;
    gSaveBlock2Ptr->playerXp = 0;
    gSaveBlock2Ptr->xpRate = OPTIONS_XP_RATE_SMOOTH;
    gSaveBlock2Ptr->xpCap = OPTIONS_XP_CAP_CLASSIC;
    gSaveBlock2Ptr->battleItems = NUZ_ITEMS_CLASSIC;
    gSaveBlock2Ptr->optionsFollowersLegacy = 0;

    // - NNNN2 - Running shoes / PokéNav defaults as needed
    // Running shoes from the start. Narrative gift scripts skip when this is set.
    FlagSet(FLAG_SYS_B_DASH);
    FlagSet(FLAG_RECEIVED_RUNNING_SHOES);
    FlagSet(FLAG_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY);
    FlagSet(FLAG_SYS_POKENAV_GET);
    FlagSet(FLAG_RECEIVED_POKENAV);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL1_SP);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL2_SP);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL3_SP);
    FlagSet(FLAG_SET_WALL_CLOCK);
    SyncClockToSystemTime();
    ApplyBattleStyleFromAiDifficulty();

    // Survey answers staged during intro; apply after defaults so they stick.
    ApplyStagedNewGameSurvey();
    ApplyBattleStyleFromAiDifficulty();

    // National Dex from the start (receipt scripts also enable; keeps SpeciesToPokedexNum national).
    EnableNationalPokedex();
}

void ApplyBattleStyleFromAiDifficulty(void)
{
    // Rookie and Novice keep Shift. Average through Expert use Set. Classic stays Shift.
    if (gSaveBlock2Ptr->diffAI >= 3)
        gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SET;
    else
        gSaveBlock2Ptr->optionsBattleStyle = OPTIONS_BATTLE_STYLE_SHIFT;
}

void SyncClockToSystemTime(void)
{
    struct SiiRtcInfo rtc;

    RtcGetDateTime(&rtc);
    RtcInitLocalTimeOffset(ConvertBcdToBinary(rtc.hour), ConvertBcdToBinary(rtc.minute));
    FlagSet(FLAG_SYS_CLOCK_SET);
}

void GetPlayerStartRegion(void)
{
    gSpecialVar_Result = gSaveBlock2Ptr->playerRegion;
}

static void ResetMiniGamesRecords(void)
{
    CpuFill16(0, &gSaveBlock2Ptr->berryCrush, sizeof(struct BerryCrush));
    SetBerryPowder(&gSaveBlock2Ptr->berryCrush.berryPowderAmount, 0);
    ResetPokemonJumpRecords();
    CpuFill16(0, &gSaveBlock2Ptr->berryPick, sizeof(struct BerryPickingResults));
}

static void ResetItemFlags(void)
{
#if OW_SHOW_ITEM_DESCRIPTIONS == OW_ITEM_DESCRIPTIONS_FIRST_TIME
    memset(&gSaveBlock3Ptr->itemFlags, 0, sizeof(gSaveBlock3Ptr->itemFlags));
#endif
}

static void ResetDexNav(void)
{
#if USE_DEXNAV_SEARCH_LEVELS == TRUE
    memset(gSaveBlock3Ptr->dexNavSearchLevels, 0, sizeof(gSaveBlock3Ptr->dexNavSearchLevels));
#endif
    gSaveBlock3Ptr->dexNavChain = 0;
}

void SyncDifficultyToSaveBlock(void)
{
    // Grab the variable from the scratchpad (school form: 1 Rookie .. 6 Expert)
    u16 difficultyChoice = VarGet(VAR_0x8004);
    u8 shopVal;

    // A nuzlocke reset already restored these. The form still asks, once.
    if (gSaveBlock2Ptr->preserveOptions)
    {
        gSaveBlock2Ptr->preserveOptions = FALSE;
        return;
    }

    // AI / Levels stay on the named difficulty scale (0 Classic .. 6 Expert).
    gSaveBlock2Ptr->diffAI = difficultyChoice;
    gSaveBlock2Ptr->diffLevel = difficultyChoice;
    ApplyBattleStyleFromAiDifficulty();

    // Shop prices use their own 0-7 scale. Named diffs map as:
    // Rookie -75%, Novice -50%, Average NORMAL, Experienced +50%,
    // Veteran +100%, Expert +200%. Classic/unknown -> NORMAL.
    switch (difficultyChoice)
    {
    case 1: shopVal = 1; break; // Rookie      -> -75%
    case 2: shopVal = 2; break; // Novice      -> -50%
    case 3: shopVal = 0; break; // Average     -> NORMAL
    case 4: shopVal = 3; break; // Experienced -> +50%
    case 5: shopVal = 4; break; // Veteran     -> +100%
    case 6: shopVal = 6; break; // Expert      -> +200%
    default: shopVal = 0; break; // Classic / fallback -> NORMAL
    }
    gSaveBlock2Ptr->diffShop = shopVal;

    // Boss roster from the master choice
    if (difficultyChoice == 0)
    {
        gSaveBlock2Ptr->diffBossRosters = 0; // Classic
    }
    else if (difficultyChoice >= 1 && difficultyChoice <= 3) // Covers 1, 2, and 3
    {
        gSaveBlock2Ptr->diffBossRosters = 1; // Seeded
    }
    else if (difficultyChoice >= 4) // Covers 4, 5, and 6
    {
        gSaveBlock2Ptr->diffBossRosters = 2; // Dynamic
    }

    // Check if the player locked their difficulty.
    if(FlagGet(FLAG_DIFF_LOCKED))
    {
        gSaveBlock2Ptr->isDifficultyLocked = TRUE; // Somewhere, somehow, Mr. T knew it was his time to shine
    }
    else
    {
        gSaveBlock2Ptr->isDifficultyLocked = FALSE;
    }
}

// - RRRR10 - Story flags reset, the rest of the save stays
void ResetPlusInitData(void)
{
    // --- 1. THE SNAPSHOT ---
    bool8 keepPokemonGet = FlagGet(FLAG_SYS_POKEMON_GET);


    // --- 2. THE SAFE NUKE & CLEANUP ---
    InitEventData(); // - RRRR10 - Wipes flags and vars to 0
    
    ClearTVShowData();
    ResetGabbyAndTy();
    ClearSecretBases();
    ClearBerryTrees();
    ResetLinkContestBoolean();
    DeactivateAllRoamers();
    ClearPokeblocks();
    ClearDecorationInventories();
    InitDewfordTrend();
    ResetFanClub();
    ResetLotteryCorner();
    
    // THE CURE FOR THE TWILIGHT ZONE:
    RunScriptImmediately(EventScript_ResetAllMapFlags); 


    InitMatchCallCounters();
    ClearMysteryGift();
    ResetItemFlags();
    ResetDexNav();
    ClearFollowerNPCData();


    // --- 3. THE RESTORE ---
    FlagSet(FLAG_SYS_POKEDEX_GET);
    EnableNationalPokedex();
    if (keepPokemonGet)  FlagSet(FLAG_SYS_POKEMON_GET);
    FlagSet(FLAG_SYS_POKENAV_GET);
    FlagSet(FLAG_RECEIVED_POKENAV);
    FlagSet(FLAG_SYS_B_DASH);
    FlagSet(FLAG_RECEIVED_RUNNING_SHOES);
    FlagSet(FLAG_SET_WALL_CLOCK);
    SyncClockToSystemTime();
    ApplyBattleStyleFromAiDifficulty();

    BankPlayerXpForReset();
    if (sResetPlusRun)
        FlagSet(FLAG_RESET_PLUS_RUN);

    if (sResetStartRegion == REGION_KANTO)
    {
        FlagSet(FLAG_KANTO_LATER_VISIT);
        FlagSet(FLAG_HIDE_OAK_IN_PALLET_TOWN);
        VarSet(VAR_MAP_SCENE_PALLET_TOWN_OAK, 1);
        VarSet(VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB, 0);
        LegendHunt_OnStoryReset();
        sResetPlusRun = FALSE;
        return;
    }

    // Second pass drops into Hoenn. Skip the truck, clock, and Birch rescue.
    FlagSet(FLAG_HOENN_SECOND_PASS);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_TRUCK);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_TRUCK);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL1_SP);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL2_SP);
    FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BALL3_SP);
    FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH);
    FlagSet(FLAG_HIDE_ROUTE_101_BIRCH);
    FlagSet(FLAG_HIDE_ROUTE_101_ZIGZAGOON);
    FlagSet(FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG);
    FlagSet(FLAG_RESCUED_BIRCH);
    VarSet(VAR_LITTLEROOT_INTRO_STATE, 7);
    VarSet(VAR_LITTLEROOT_TOWN_STATE, 0);
    VarSet(VAR_ROUTE101_STATE, 3);
    VarSet(VAR_LITTLEROOT_HOUSES_STATE_MAY, 2);
    VarSet(VAR_LITTLEROOT_HOUSES_STATE_BRENDAN, 2);
    if (gSaveBlock2Ptr->playerGender == MALE)
    {
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM);
    }
    else
    {
        FlagSet(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING);
        FlagClear(FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM);
    }

    LegendHunt_OnStoryReset();
    sResetPlusRun = FALSE;
}
