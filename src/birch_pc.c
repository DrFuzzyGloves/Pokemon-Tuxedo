#include "global.h"
#include "event_data.h"
#include "field_message_box.h"
#include "pokemon.h"
#include "pokedex.h"
#include "strings.h"
#include "constants/species.h"

bool16 ScriptGetPokedexInfo(void)
{
    if (gSpecialVar_0x8004 == 0) // is national dex not present?
    {
        gSpecialVar_0x8005 = GetRegionalPokedexCount(FLAG_GET_SEEN);
        gSpecialVar_0x8006 = GetRegionalPokedexCount(FLAG_GET_CAUGHT);
    }
    else
    {
        gSpecialVar_0x8005 = GetNationalPokedexCount(FLAG_GET_SEEN);
        gSpecialVar_0x8006 = GetNationalPokedexCount(FLAG_GET_CAUGHT);
    }

    return IsNationalPokedexEnabled();
}

#define BIRCH_DEX_STRINGS 21

static const u8 *const sBirchDexRatingTexts[BIRCH_DEX_STRINGS] =
{
    gBirchDexRatingText_LessThan10,
    gBirchDexRatingText_LessThan20,
    gBirchDexRatingText_LessThan30,
    gBirchDexRatingText_LessThan40,
    gBirchDexRatingText_LessThan50,
    gBirchDexRatingText_LessThan60,
    gBirchDexRatingText_LessThan70,
    gBirchDexRatingText_LessThan80,
    gBirchDexRatingText_LessThan90,
    gBirchDexRatingText_LessThan100,
    gBirchDexRatingText_LessThan110,
    gBirchDexRatingText_LessThan120,
    gBirchDexRatingText_LessThan130,
    gBirchDexRatingText_LessThan140,
    gBirchDexRatingText_LessThan150,
    gBirchDexRatingText_LessThan160,
    gBirchDexRatingText_LessThan170,
    gBirchDexRatingText_LessThan180,
    gBirchDexRatingText_LessThan190,
    gBirchDexRatingText_LessThan200,
    gBirchDexRatingText_DexCompleted,
};

// Rates against National Dex when enabled (default from receipt); else regional.
const u8 *GetPokedexRatingText(u32 count)
{
    u32 i, j;
    u16 maxDex;

    if (IsNationalPokedexEnabled())
    {
        maxDex = NATIONAL_DEX_COUNT;
        for (i = 1; i <= NATIONAL_DEX_COUNT; i++)
        {
            j = NationalPokedexNumToSpecies(i);
            if (j != SPECIES_NONE && gSpeciesInfo[j].isMythical && !gSpeciesInfo[j].dexForceRequired)
            {
                if (GetSetPokedexFlag(i, FLAG_GET_CAUGHT))
                    count--;
                maxDex--;
            }
        }
    }
    else
    {
        u16 regDexCount;
        if (gSaveBlock2Ptr->playerRegion == REGION_KANTO)
            regDexCount = KANTO_DEX_COUNT;
        else
            regDexCount = HOENN_DEX_COUNT;

        maxDex = regDexCount - 1;
        for (i = 0; i < regDexCount; i++)
        {
            enum NationalDexOrder natNum = RegionalToNationalOrder(i + 1);
            j = NationalPokedexNumToSpecies(natNum);
            if (j != SPECIES_NONE && gSpeciesInfo[j].isMythical && !gSpeciesInfo[j].dexForceRequired)
            {
                if (GetSetPokedexFlag(natNum, FLAG_GET_CAUGHT))
                    count--;
                maxDex--;
            }
        }
    }

    if (maxDex == 0)
        maxDex = 1;
    return sBirchDexRatingTexts[(count * (BIRCH_DEX_STRINGS - 1)) / maxDex];
}

void ShowPokedexRatingMessage(void)
{
    ShowFieldMessage(GetPokedexRatingText(gSpecialVar_0x8004));
}

// FRLG
extern const u8 PokedexRating_Text_LessThan10[];
extern const u8 PokedexRating_Text_LessThan20[];
extern const u8 PokedexRating_Text_LessThan30[];
extern const u8 PokedexRating_Text_LessThan40[];
extern const u8 PokedexRating_Text_LessThan50[];
extern const u8 PokedexRating_Text_LessThan60[];
extern const u8 PokedexRating_Text_LessThan70[];
extern const u8 PokedexRating_Text_LessThan80[];
extern const u8 PokedexRating_Text_LessThan90[];
extern const u8 PokedexRating_Text_LessThan100[];
extern const u8 PokedexRating_Text_LessThan110[];
extern const u8 PokedexRating_Text_LessThan120[];
extern const u8 PokedexRating_Text_LessThan130[];
extern const u8 PokedexRating_Text_LessThan140[];
extern const u8 PokedexRating_Text_LessThan150[];
extern const u8 PokedexRating_Text_Complete[];

u16 GetFrlgPokedexCount(void)
{
    if (gSpecialVar_0x8004 == 0)
    {
        gSpecialVar_0x8005 = GetKantoPokedexCount(FLAG_GET_SEEN);
        gSpecialVar_0x8006 = GetKantoPokedexCount(FLAG_GET_CAUGHT);
    }
    else
    {
        gSpecialVar_0x8005 = GetNationalPokedexCount(FLAG_GET_SEEN);
        gSpecialVar_0x8006 = GetNationalPokedexCount(FLAG_GET_CAUGHT);
    }
    return IsNationalPokedexEnabled();
}

static const u8 *GetProfOaksRatingMessageByCount(u16 count)
{
    gSpecialVar_Result = FALSE;

    // National Dex from receipt: scale rating tiers to national completion.
    if (IsNationalPokedexEnabled())
    {
        u32 i, j;
        u16 maxDex = NATIONAL_DEX_COUNT;
        u16 adjusted = count;
        u16 tier;

        for (i = 1; i <= NATIONAL_DEX_COUNT; i++)
        {
            j = NationalPokedexNumToSpecies(i);
            if (j != SPECIES_NONE && gSpeciesInfo[j].isMythical && !gSpeciesInfo[j].dexForceRequired)
            {
                if (GetSetPokedexFlag(i, FLAG_GET_CAUGHT))
                    adjusted--;
                maxDex--;
            }
        }
        if (maxDex == 0)
            maxDex = 1;
        if (adjusted >= maxDex)
        {
            gSpecialVar_Result = TRUE;
            return PokedexRating_Text_Complete;
        }
        // Map progress onto the existing 15 Oak rating lines (excl. Complete).
        tier = (adjusted * 15) / maxDex;
        switch (tier)
        {
        case 0:  return PokedexRating_Text_LessThan10;
        case 1:  return PokedexRating_Text_LessThan20;
        case 2:  return PokedexRating_Text_LessThan30;
        case 3:  return PokedexRating_Text_LessThan40;
        case 4:  return PokedexRating_Text_LessThan50;
        case 5:  return PokedexRating_Text_LessThan60;
        case 6:  return PokedexRating_Text_LessThan70;
        case 7:  return PokedexRating_Text_LessThan80;
        case 8:  return PokedexRating_Text_LessThan90;
        case 9:  return PokedexRating_Text_LessThan100;
        case 10: return PokedexRating_Text_LessThan110;
        case 11: return PokedexRating_Text_LessThan120;
        case 12: return PokedexRating_Text_LessThan130;
        case 13: return PokedexRating_Text_LessThan140;
        default: return PokedexRating_Text_LessThan150;
        }
    }

    if (count > 0 && GetSetPokedexFlag(NATIONAL_DEX_MEW, FLAG_GET_CAUGHT))
        count--;

    if (count < 10)
        return PokedexRating_Text_LessThan10;

    if (count < 20)
        return PokedexRating_Text_LessThan20;

    if (count < 30)
        return PokedexRating_Text_LessThan30;

    if (count < 40)
        return PokedexRating_Text_LessThan40;

    if (count < 50)
        return PokedexRating_Text_LessThan50;

    if (count < 60)
        return PokedexRating_Text_LessThan60;

    if (count < 70)
        return PokedexRating_Text_LessThan70;

    if (count < 80)
        return PokedexRating_Text_LessThan80;

    if (count < 90)
        return PokedexRating_Text_LessThan90;

    if (count < 100)
        return PokedexRating_Text_LessThan100;

    if (count < 110)
        return PokedexRating_Text_LessThan110;

    if (count < 120)
        return PokedexRating_Text_LessThan120;

    if (count < 130)
        return PokedexRating_Text_LessThan130;

    if (count < 140)
        return PokedexRating_Text_LessThan140;

    if (count < KANTO_DEX_COUNT - 1)
        return PokedexRating_Text_LessThan150;

    gSpecialVar_Result = TRUE;
    return PokedexRating_Text_Complete;
}

void GetProfOaksRatingMessage(void)
{
    ShowFieldMessage(GetProfOaksRatingMessageByCount(gSpecialVar_0x8004));
}

