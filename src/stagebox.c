#include "global.h"
#include "battle.h"
#include "battle_interface.h"
#include "constants/pokemon.h"
#include "sprite.h"
#include "stagebox.h"

// Singles Select overlay: one stagebox (left+right halves) per side.
// ± rungs are painted with FillSpriteRectColor into the loaded base art.

#define TAG_STAGEBOX_PLAYER_TILE    0xD7E0
#define TAG_STAGEBOX_OPPONENT_TILE  0xD7E1
#define TAG_STAGEBOX_PAL            0xD7E2

#define STAGEBOX_PAL_EMPTY_RUNG     3
#define STAGEBOX_PAL_MINUS          12  // blue
#define STAGEBOX_PAL_PLUS           14  // red

#define STAGEBOX_SHEET_SIZE         0x1000  // 128x64 @ 4bpp
#define STAGEBOX_RIGHT_TILE_OFF     64

#define sMainBattler                data[0]
#define sLinkedSpriteId             data[1]

static const u32 sStageboxPlayerGfx[] = INCBIN_U32("graphics/battle_interface/stage_box/stagebox_singles_player.4bpp");
static const u32 sStageboxOpponentGfx[] = INCBIN_U32("graphics/battle_interface/stage_box/stagebox_singles_opponent.4bpp");
static const u16 sStageboxPal[] = INCBIN_U16("graphics/battle_interface/stage_box/stagebox_singles_player.gbapal");

// ATT DEF SPA SPD SPE column left edges in the 128-wide sheet.
static const u8 sPlayerColumnX[5] = { 16, 32, 49, 65, 81 };
static const u8 sOpponentColumnX[5] = { 8, 24, 41, 57, 73 };
static const u8 sColumnWidth[5] = { 9, 10, 9, 9, 9 };

// Bottom → top rung tops for +1…+6 / -1…-6 (2px tall, 1px gap).
static const u8 sRungTopY[6] = { 24, 21, 18, 15, 12, 9 };

// Display order matches the art, not Stat enum order (SPEED sits between DEF and SPATK).
static const u8 sStageboxStats[5] = { STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED };

static const struct OamData sOam_Stagebox =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(64x64),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(64x64),
    .tileNum = 0,
    .priority = 0,
    .paletteNum = 0,
    .affineParam = 0,
};

static const struct SpriteTemplate sSpriteTemplate_StageboxPlayer =
{
    .tileTag = TAG_STAGEBOX_PLAYER_TILE,
    .paletteTag = TAG_STAGEBOX_PAL,
    .oam = &sOam_Stagebox,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteTemplate sSpriteTemplate_StageboxOpponent =
{
    .tileTag = TAG_STAGEBOX_OPPONENT_TILE,
    .paletteTag = TAG_STAGEBOX_PAL,
    .oam = &sOam_Stagebox,
    .anims = gDummySpriteAnimTable,
    .images = NULL,
    .affineAnims = gDummySpriteAffineAnimTable,
    .callback = SpriteCallbackDummy,
};

static const struct SpriteSheet sStageboxPlayerSheet =
{
    .data = sStageboxPlayerGfx,
    .size = STAGEBOX_SHEET_SIZE,
    .tag = TAG_STAGEBOX_PLAYER_TILE,
};

static const struct SpriteSheet sStageboxOpponentSheet =
{
    .data = sStageboxOpponentGfx,
    .size = STAGEBOX_SHEET_SIZE,
    .tag = TAG_STAGEBOX_OPPONENT_TILE,
};

static const struct SpritePalette sStageboxSpritePal =
{
    .data = sStageboxPal,
    .tag = TAG_STAGEBOX_PAL,
};

static u8 sStageboxMainSpriteIds[2]; // [0]=player, [1]=opponent; MAX_SPRITES = hidden
static bool8 sStageboxesVisible;

static void SpriteCB_StageboxRight(struct Sprite *sprite)
{
    u8 mainId = sprite->sLinkedSpriteId;

    sprite->x = gSprites[mainId].x + 64;
    sprite->y = gSprites[mainId].y;
    sprite->x2 = gSprites[mainId].x2;
    sprite->y2 = gSprites[mainId].y2;
    sprite->invisible = gSprites[mainId].invisible;
}

static void DestroyStageboxPair(u8 mainId)
{
    u8 rightId;

    if (mainId >= MAX_SPRITES)
        return;

    rightId = gSprites[mainId].sLinkedSpriteId;
    if (rightId < MAX_SPRITES)
        DestroySprite(&gSprites[rightId]);
    DestroySprite(&gSprites[mainId]);
}

static void PaintColumnRungs(u8 leftSpriteId, u8 rightSpriteId, u8 sheetX, u8 width, s8 delta)
{
    u32 i;
    u32 absDelta;
    u32 color;
    u8 spriteId;
    u8 localX;

    absDelta = (delta < 0) ? -delta : delta;
    if (absDelta > 6)
        absDelta = 6;
    color = (delta < 0) ? STAGEBOX_PAL_MINUS : STAGEBOX_PAL_PLUS;

    for (i = 0; i < 6; i++)
    {
        if (sheetX < 64)
        {
            spriteId = leftSpriteId;
            localX = sheetX;
        }
        else
        {
            spriteId = rightSpriteId;
            localX = sheetX - 64;
        }

        // Reset rung to empty, then fill if this rung is active (bottom-up).
        FillSpriteRectColor(spriteId, localX, sRungTopY[i], width, 2, STAGEBOX_PAL_EMPTY_RUNG);
        if (i < absDelta && delta != 0)
            FillSpriteRectColor(spriteId, localX, sRungTopY[i], width, 2, color);
    }
}

static void UpdateStageboxForBattler(u8 mainId, enum BattlerId battler, bool32 isPlayer)
{
    u32 i;
    u8 rightId = gSprites[mainId].sLinkedSpriteId;
    const u8 *cols = isPlayer ? sPlayerColumnX : sOpponentColumnX;

    for (i = 0; i < 5; i++)
    {
        s8 stage = gBattleMons[battler].statStages[sStageboxStats[i]];
        s8 delta = stage - DEFAULT_STAT_STAGE;
        PaintColumnRungs(mainId, rightId, cols[i], sColumnWidth[i], delta);
    }
}

static u8 CreateStageboxPair(bool32 isPlayer, enum BattlerId battler)
{
    u8 leftId, rightId;
    s16 hbX, hbY;
    s16 x, y;
    const struct SpriteTemplate *tmpl = isPlayer ? &sSpriteTemplate_StageboxPlayer : &sSpriteTemplate_StageboxOpponent;

    GetBattlerHealthboxCoords(battler, &hbX, &hbY);
    if (isPlayer)
    {
        x = hbX - 20;
        y = hbY - 52;
    }
    else
    {
        x = hbX + 8;
        y = hbY + 36;
    }

    leftId = CreateSprite(tmpl, x, y, 0);
    if (leftId == MAX_SPRITES)
        return MAX_SPRITES;

    rightId = CreateSpriteAtEnd(tmpl, x + 64, y, 0);
    if (rightId == MAX_SPRITES)
    {
        DestroySpriteAndFreeResources(&gSprites[leftId]);
        return MAX_SPRITES;
    }

    gSprites[rightId].oam.tileNum += STAGEBOX_RIGHT_TILE_OFF;
    gSprites[rightId].sLinkedSpriteId = leftId;
    gSprites[rightId].callback = SpriteCB_StageboxRight;

    gSprites[leftId].sMainBattler = battler;
    gSprites[leftId].sLinkedSpriteId = rightId;

    UpdateStageboxForBattler(leftId, battler, isPlayer);
    return leftId;
}

static void ShowBattleStageboxes(void)
{
    enum BattlerId player = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    enum BattlerId opponent = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);

    if (sStageboxesVisible)
        return;

    LoadSpritePalette(&sStageboxSpritePal);
    LoadSpriteSheet(&sStageboxPlayerSheet);
    LoadSpriteSheet(&sStageboxOpponentSheet);

    sStageboxMainSpriteIds[0] = CreateStageboxPair(TRUE, player);
    sStageboxMainSpriteIds[1] = CreateStageboxPair(FALSE, opponent);
    sStageboxesVisible = TRUE;
}

void HideBattleStageboxes(void)
{
    if (!sStageboxesVisible)
        return;

    DestroyStageboxPair(sStageboxMainSpriteIds[0]);
    DestroyStageboxPair(sStageboxMainSpriteIds[1]);
    sStageboxMainSpriteIds[0] = MAX_SPRITES;
    sStageboxMainSpriteIds[1] = MAX_SPRITES;
    FreeSpritePaletteByTag(TAG_STAGEBOX_PAL);
    FreeSpriteTilesByTag(TAG_STAGEBOX_PLAYER_TILE);
    FreeSpriteTilesByTag(TAG_STAGEBOX_OPPONENT_TILE);
    sStageboxesVisible = FALSE;
}

void ToggleBattleStageboxes(void)
{
    if (IsDoubleBattle())
        return;

    if (sStageboxesVisible)
        HideBattleStageboxes();
    else
        ShowBattleStageboxes();
}

bool32 AreBattleStageboxesVisible(void)
{
    return sStageboxesVisible;
}
