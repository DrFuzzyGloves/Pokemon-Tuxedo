#include "global.h"
#include "player_level.h"
#include "constants/global.h"
#include "constants/wild_families.h"
#include "pokemon.h"
#include "random.h"
#include "wild_families.h"

// - UUUU1 - Mode Classic / Fast / Normal / Complete
// - UUUU3 - Effective level for unlocks / XP awards
// - UUUU5 - Catch boost
// - UUUU6 - Friend boost
// - UUUU9 - Skills / XP dialog

// Total XP required to reach each level. Index 0 unused; level 1 starts at 0.
static const u16 sPlayerLevelTotalXp[PLAYER_LEVEL_MAX + 1] =
{
    [1]  = 0,
    [2]  = 10,
    [3]  = 24,
    [4]  = 42,
    [5]  = 64,
    [6]  = 90,
    [7]  = 120,
    [8]  = 154,
    [9]  = 192,
    [10] = 234,
    [11] = 280,
    [12] = 330,
    [13] = 384,
    [14] = 442,
    [15] = 504,
};

// Catch overwrite rank: 1%..10% at levels 6..15 (TryPlayerCatchBoostOverwrite).
static const u8 sCatchBoostByLevel[PLAYER_LEVEL_MAX + 1] =
{
    [1] = 0, [2] = 0, [3] = 0, [4] = 0, [5] = 0,
    [6] = 1, [7] = 2, [8] = 3, [9] = 4, [10] = 5,
    [11] = 6, [12] = 7, [13] = 8, [14] = 9, [15] = 10,
};

// Friend boost: flat friendship points added to each positive gain. Levels 6..15 → +1..+10.
static const u8 sFriendBoostByLevel[PLAYER_LEVEL_MAX + 1] =
{
    [1] = 0, [2] = 0, [3] = 0, [4] = 0, [5] = 0,
    [6] = 1, [7] = 2, [8] = 3, [9] = 4, [10] = 5,
    [11] = 6, [12] = 7, [13] = 8, [14] = 9, [15] = 10,
};

struct UnlockLabel
{
    u8 level;
    const u8 *name;
};

static const u8 sText_Dashes[] = _("----");
static const u8 sText_Poke[] = _("POKE");
static const u8 sText_Repell[] = _("REPELL");
static const u8 sText_Great[] = _("GREAT");
static const u8 sText_SRepell[] = _("S REPELL");
static const u8 sText_Ultra[] = _("ULTRA");
static const u8 sText_MaxRpl[] = _("MAX RPL.");
static const u8 sText_Spec1[] = _("SPEC 1");
static const u8 sText_SpRpl[] = _("SP. RPL.");
static const u8 sText_Spec2[] = _("SPEC 2");
static const u8 sText_Master[] = _("MASTER");

static const u8 sText_Potion[] = _("POTION");
static const u8 sText_Status[] = _("STATUS");
static const u8 sText_Berry[] = _("BERRY");
static const u8 sText_Super[] = _("SUPER");
static const u8 sText_FullHl[] = _("FULL HL.");
static const u8 sText_Hyper[] = _("HYPER");
static const u8 sText_Revive[] = _("REVIVE");
static const u8 sText_Berry2[] = _("BERRY2");
static const u8 sText_FullRst[] = _("FULL RST.");
static const u8 sText_Ether[] = _("ETHER");
static const u8 sText_AllBry[] = _("ALL BRY");
static const u8 sText_MaxRev[] = _("MAX REV.");
static const u8 sText_Elixer[] = _("ELIXER");
static const u8 sText_Sacred[] = _("SACRED");

static const u8 sText_Feather[] = _("FEATHER");
static const u8 sText_XpShare[] = _("XP SHARE");
static const u8 sText_EvBrace[] = _("EV BRACE");
static const u8 sText_SmallXp[] = _("SMALL XP");
static const u8 sText_Vitamin[] = _("VITAMIN");
static const u8 sText_MidXp[] = _("MID XP");
static const u8 sText_BigXp[] = _("BIG XP");
static const u8 sText_Mint[] = _("MINT");
static const u8 sText_Capsul[] = _("CAPSUL");
static const u8 sText_HrbKnt[] = _("HRB/KNT");
static const u8 sText_Bottle[] = _("BOTTLE");
static const u8 sText_RCandy[] = _("R CANDY");
static const u8 sText_PpUp[] = _("PP UP");
static const u8 sText_FreeMod[] = _("FREE MOD");

static const u8 sText_Tm1[] = _("TM 1");
static const u8 sText_Bt1[] = _("BT 1");
static const u8 sText_Ev1[] = _("EV 1");
static const u8 sText_Tm2[] = _("TM 2");
static const u8 sText_Bt2[] = _("BT 2");
static const u8 sText_Tm3[] = _("TM 3");
static const u8 sText_Ev2[] = _("EV 2");
static const u8 sText_Bt3[] = _("BT 3");
static const u8 sText_Ev3[] = _("EV 3");
static const u8 sText_Mega[] = _("MEGA");
static const u8 sText_Pc[] = _("PC");

static const u8 sText_Catch1[] = _("1%");
static const u8 sText_Catch2[] = _("2%");
static const u8 sText_Catch3[] = _("3%");
static const u8 sText_Catch4[] = _("4%");
static const u8 sText_Catch5[] = _("5%");
static const u8 sText_Catch6[] = _("6%");
static const u8 sText_Catch7[] = _("7%");
static const u8 sText_Catch8[] = _("8%");
static const u8 sText_Catch9[] = _("9%");
static const u8 sText_Catch10[] = _("10%");

static const u8 sText_Friend1[] = _("+1");
static const u8 sText_Friend2[] = _("+2");
static const u8 sText_Friend3[] = _("+3");
static const u8 sText_Friend4[] = _("+4");
static const u8 sText_Friend5[] = _("+5");
static const u8 sText_Friend6[] = _("+6");
static const u8 sText_Friend7[] = _("+7");
static const u8 sText_Friend8[] = _("+8");
static const u8 sText_Friend9[] = _("+9");
static const u8 sText_Friend10[] = _("+10");

// Ball / repel shop track (CATCH column on skills UI).
static const struct UnlockLabel sBallUnlocks[] =
{
    {1, sText_Poke},
    {3, sText_Repell},
    {5, sText_Great},
    {6, sText_SRepell},
    {8, sText_Ultra},
    {9, sText_MaxRpl},
    {11, sText_Spec1},
    {12, sText_SpRpl},
    {13, sText_Spec2},
    {15, sText_Master},
};

static const struct UnlockLabel sRestoreUnlocks[] =
{
    {1, sText_Potion},
    {2, sText_Status},
    {3, sText_Berry},
    {4, sText_Super},
    {5, sText_FullHl},
    {6, sText_Hyper},
    {7, sText_Revive},
    {8, sText_Berry2},
    {9, sText_FullRst},
    {10, sText_Ether},
    {11, sText_AllBry},
    {12, sText_MaxRev},
    {13, sText_Elixer},
    {15, sText_Sacred},
};

static const struct UnlockLabel sTrainUnlocks[] =
{
    {2, sText_Feather},
    {3, sText_XpShare},
    {4, sText_EvBrace},
    {5, sText_SmallXp},
    {6, sText_Vitamin},
    {7, sText_MidXp},
    {8, sText_BigXp},
    {9, sText_Mint},
    {10, sText_Capsul},
    {11, sText_HrbKnt},
    {12, sText_Bottle},
    {13, sText_RCandy},
    {14, sText_PpUp},
    {15, sText_FreeMod},
};

static const struct UnlockLabel sSupportUnlocks[] =
{
    {5, sText_Tm1},
    {6, sText_Bt1},
    {7, sText_Ev1},
    {8, sText_Tm2},
    {9, sText_Bt2},
    {10, sText_Tm3},
    {11, sText_Ev2},
    {12, sText_Bt3},
    {13, sText_Ev3},
    {14, sText_Mega},
    {15, sText_Pc},
};

static const struct UnlockLabel sCatchPctUnlocks[] =
{
    {6, sText_Catch1},
    {7, sText_Catch2},
    {8, sText_Catch3},
    {9, sText_Catch4},
    {10, sText_Catch5},
    {11, sText_Catch6},
    {12, sText_Catch7},
    {13, sText_Catch8},
    {14, sText_Catch9},
    {15, sText_Catch10},
};

static const struct UnlockLabel sFriendUnlocks[] =
{
    {6, sText_Friend1},
    {7, sText_Friend2},
    {8, sText_Friend3},
    {9, sText_Friend4},
    {10, sText_Friend5},
    {11, sText_Friend6},
    {12, sText_Friend7},
    {13, sText_Friend8},
    {14, sText_Friend9},
    {15, sText_Friend10},
};

static const u8 *GetLatestUnlockName(const struct UnlockLabel *table, u32 count)
{
    u8 level = GetEffectivePlayerLevel();
    const u8 *name = sText_Dashes;
    u32 i;

    for (i = 0; i < count; i++)
    {
        if (table[i].level > level)
            break;
        name = table[i].name;
    }
    return name;
}

static void RecalculatePlayerLevel(void)
{
    u8 level = PLAYER_LEVEL_MIN;
    u16 xp = gSaveBlock2Ptr->playerXp;

    while (level < PLAYER_LEVEL_MAX && xp >= sPlayerLevelTotalXp[level + 1])
        level++;

    gSaveBlock2Ptr->playerLevel = level;
}

bool8 IsPlayerLevelSystemActive(void)
{
    return gSaveBlock2Ptr != NULL
        && gSaveBlock2Ptr->playerLevelMode != OPTIONS_PLAYER_LEVEL_CLASSIC;
}

u8 GetPlayerLevel(void)
{
    if (gSaveBlock2Ptr == NULL)
        return PLAYER_LEVEL_MIN;
    if (gSaveBlock2Ptr->playerLevel < PLAYER_LEVEL_MIN)
        return PLAYER_LEVEL_MIN;
    if (gSaveBlock2Ptr->playerLevel > PLAYER_LEVEL_MAX)
        return PLAYER_LEVEL_MAX;
    return gSaveBlock2Ptr->playerLevel;
}

u8 GetEffectivePlayerLevel(void)
{
    if (gSaveBlock2Ptr == NULL)
        return PLAYER_LEVEL_MIN;
    if (gSaveBlock2Ptr->playerLevelMode == OPTIONS_PLAYER_LEVEL_CLASSIC)
        return PLAYER_LEVEL_MIN;
    if (gSaveBlock2Ptr->playerLevelMode == OPTIONS_PLAYER_LEVEL_COMPLETE)
        return PLAYER_LEVEL_MAX;
    return GetPlayerLevel();
}

u16 GetPlayerXp(void)
{
    if (gSaveBlock2Ptr == NULL)
        return 0;
    return gSaveBlock2Ptr->playerXp;
}

u16 GetPlayerXpIntoLevel(void)
{
    u8 level = GetPlayerLevel();
    u16 xp = GetPlayerXp();

    if (level >= PLAYER_LEVEL_MAX)
        return 0;
    return xp - sPlayerLevelTotalXp[level];
}

u16 GetPlayerXpToNextLevel(void)
{
    u8 level = GetPlayerLevel();

    if (level >= PLAYER_LEVEL_MAX)
        return 0;
    return sPlayerLevelTotalXp[level + 1] - sPlayerLevelTotalXp[level];
}

EWRAM_DATA static u16 sLastAwardedPlayerXp = 0;
EWRAM_DATA static bool8 sPlayerLeveledUpFromLastXp = FALSE;

u16 GetLastAwardedPlayerXp(void)
{
    return sLastAwardedPlayerXp;
}

bool8 DidPlayerLevelUpFromLastXp(void)
{
    return sPlayerLeveledUpFromLastXp;
}

u16 GetPlayerXpRemainingToNextLevel(void)
{
    u16 span = GetPlayerXpToNextLevel();
    u16 into = GetPlayerXpIntoLevel();

    if (span == 0 || into >= span)
        return 0;
    return span - into;
}

static const struct WildFamilyInfo *FindFamilyForCatchXp(enum Species species)
{
    enum Species base = GET_BASE_SPECIES_ID(species);
    u32 i;

    for (i = 0; i < gWildFamilyCount; i++)
    {
        const struct WildFamilyInfo *family = &gWildFamilies[i];
        const struct WildFamilyForm *forms;

        if (family->spawn == species || family->spawn == base)
            return family;

        forms = family->forms;
        if (forms == NULL)
            continue;
        for (; forms->species != SPECIES_NONE; forms++)
        {
            if (forms->species == species || forms->species == base)
                return family;
        }
    }
    return NULL;
}

u16 GetPlayerXpForCatch(enum Species species)
{
    const struct WildFamilyInfo *family = FindFamilyForCatchXp(species);

    if (family != NULL)
    {
        switch (family->tier)
        {
        case T_5: return PLAYER_XP_CATCH_T5;
        case T_6: return PLAYER_XP_CATCH_T6;
        case T_7: return PLAYER_XP_CATCH_T7;
        default:  return PLAYER_XP_CATCH;
        }
    }

    return PLAYER_XP_CATCH;
}

u16 AwardPlayerXp(u16 amount)
{
    u32 xp;
    u8 oldLevel;

    sLastAwardedPlayerXp = 0;
    sPlayerLeveledUpFromLastXp = FALSE;
    if (amount == 0 || gSaveBlock2Ptr == NULL)
        return 0;
    if (gSaveBlock2Ptr->playerLevelMode == OPTIONS_PLAYER_LEVEL_CLASSIC)
        return 0;
    // Max level: no more XP awards or messages (cap sits under 511).
    if (GetPlayerLevel() >= PLAYER_LEVEL_MAX)
        return 0;

    if (gSaveBlock2Ptr->playerLevelMode == OPTIONS_PLAYER_LEVEL_FAST)
        amount *= 2;

    oldLevel = GetPlayerLevel();
    xp = gSaveBlock2Ptr->playerXp + amount;
    if (xp > 511)
        xp = 511;
    gSaveBlock2Ptr->playerXp = xp;
    RecalculatePlayerLevel();
    sLastAwardedPlayerXp = amount;
    sPlayerLeveledUpFromLastXp = (GetPlayerLevel() > oldLevel);
    return amount;
}

u8 GetPlayerCatchBoostRank(void)
{
    return sCatchBoostByLevel[GetEffectivePlayerLevel()];
}

// - UUUU6 - Friend boost rank from effective player level
u8 GetPlayerFriendBoostRank(void)
{
    return sFriendBoostByLevel[GetEffectivePlayerLevel()];
}

bool8 TryPlayerCatchBoostOverwrite(void)
{
    u8 rank = GetPlayerCatchBoostRank();

    if (rank == 0 || !IsPlayerLevelSystemActive())
        return FALSE;

    // ~rank% chance to force a catch after a failed shake sequence.
    return (Random() % 1023) < (10 * rank);
}

const u8 *GetPlayerUnlockBallName(void)
{
    return GetLatestUnlockName(sBallUnlocks, ARRAY_COUNT(sBallUnlocks));
}

const u8 *GetPlayerUnlockRestoreName(void)
{
    return GetLatestUnlockName(sRestoreUnlocks, ARRAY_COUNT(sRestoreUnlocks));
}

const u8 *GetPlayerUnlockTrainName(void)
{
    return GetLatestUnlockName(sTrainUnlocks, ARRAY_COUNT(sTrainUnlocks));
}

const u8 *GetPlayerUnlockSupportName(void)
{
    return GetLatestUnlockName(sSupportUnlocks, ARRAY_COUNT(sSupportUnlocks));
}

const u8 *GetPlayerUnlockCatchPctName(void)
{
    return GetLatestUnlockName(sCatchPctUnlocks, ARRAY_COUNT(sCatchPctUnlocks));
}

const u8 *GetPlayerUnlockFriendName(void)
{
    return GetLatestUnlockName(sFriendUnlocks, ARRAY_COUNT(sFriendUnlocks));
}
