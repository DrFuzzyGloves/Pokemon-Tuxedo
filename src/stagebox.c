#include "global.h"
#include "battle.h"
#include "battle_interface.h"
#include "constants/pokemon.h"
#include "sprite.h"
#include "stagebox.h"

// Singles Select overlay:
// - Stagebox halves sit on the same coords as the healthbox.
// - ±N marker sheets (left 64x64) sit on the stagebox, shifted +17px per column
//   (ATT=0, DEF=17, SPA=34, SPD=51, SPE=68). Drawn above the box.

#define TAG_STAGEBOX_PLAYER_TILE    0xD7E0
#define TAG_STAGEBOX_OPPONENT_TILE  0xD7E1
#define TAG_STAGEBOX_PAL            0xD7E2
#define TAG_STAGE_MARKER_FIRST      0xD7E3  // through +11 for 12 ± sheets

#define STAGEBOX_SHEET_SIZE         0x1000  // 128x64 @ 4bpp
#define STAGE_MARKER_SHEET_SIZE     0x800   // left 64x64 only (marker lives here)
#define STAGEBOX_RIGHT_TILE_OFF     64
#define STAGE_COLUMN_STRIDE         17
#define STAGE_STAT_COUNT            5
#define STAGE_MARKER_SLOT_COUNT     (STAGE_STAT_COUNT * 2) // player + opponent

#define sLinkedSpriteId             data[1]

static const u32 sStageboxPlayerGfx[] = INCBIN_U32("graphics/battle_interface/stage_box/stagebox_singles_player.4bpp");
static const u32 sStageboxOpponentGfx[] = INCBIN_U32("graphics/battle_interface/stage_box/stagebox_singles_opponent.4bpp");
static const u16 sStageboxPal[] = INCBIN_U16("graphics/battle_interface/stage_box/stagebox_singles_player.gbapal");

static const u32 sStagePlus1Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/+1_stagebox_singles_player.4bpp");
static const u32 sStagePlus2Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/+2_stagebox_singles_player.4bpp");
static const u32 sStagePlus3Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/+3_stagebox_singles_player.4bpp");
static const u32 sStagePlus4Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/+4_stagebox_singles_player.4bpp");
static const u32 sStagePlus5Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/+5_stagebox_singles_player.4bpp");
static const u32 sStagePlus6Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/+6_stagebox_singles_player.4bpp");
static const u32 sStageMinus1Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/-1_stagebox_singles_player.4bpp");
static const u32 sStageMinus2Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/-2_stagebox_singles_player.4bpp");
static const u32 sStageMinus3Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/-3_stagebox_singles_player.4bpp");
static const u32 sStageMinus4Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/-4_stagebox_singles_player.4bpp");
static const u32 sStageMinus5Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/-5_stagebox_singles_player.4bpp");
static const u32 sStageMinus6Gfx[] = INCBIN_U32("graphics/battle_interface/stage_box/-6_stagebox_singles_player.4bpp");

// ATT, DEF, SPA, SPD, SPE — art order, not Stat enum order.
static const u8 sStageboxStats[STAGE_STAT_COUNT] = { STAT_ATK, STAT_DEF, STAT_SPATK, STAT_SPDEF, STAT_SPEED };

static const u32 *const sStageMarkerGfx[12] =
{
    sStageMinus6Gfx, sStageMinus5Gfx, sStageMinus4Gfx, sStageMinus3Gfx, sStageMinus2Gfx, sStageMinus1Gfx,
    sStagePlus1Gfx,  sStagePlus2Gfx,  sStagePlus3Gfx,  sStagePlus4Gfx,  sStagePlus5Gfx,  sStagePlus6Gfx,
};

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

static u8 sStageboxMainSpriteIds[2];
static u8 sMarkerSpriteIds[STAGE_MARKER_SLOT_COUNT];
static u16 sLoadedMarkerTags[12];
static u8 sLoadedMarkerCount;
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

static s8 GetStageDelta(enum BattlerId battler, u32 column)
{
    s8 stage = gBattleMons[battler].statStages[sStageboxStats[column]];
    s8 delta = stage - DEFAULT_STAT_STAGE;

    if (delta > 6)
        delta = 6;
    if (delta < -6)
        delta = -6;
    return delta;
}

// Map delta (-6..-1, +1..+6) → index into sStageMarkerGfx / tag pool.
static u32 MarkerIndexFromDelta(s8 delta)
{
    if (delta < 0)
        return (u32)(delta + 6); // -6→0 … -1→5
    return (u32)(delta + 5);     // +1→6 … +6→11
}

static u16 EnsureMarkerSheetLoaded(s8 delta)
{
    u32 i;
    u32 idx = MarkerIndexFromDelta(delta);
    u16 tag = TAG_STAGE_MARKER_FIRST + idx;
    struct SpriteSheet sheet;

    for (i = 0; i < sLoadedMarkerCount; i++)
    {
        if (sLoadedMarkerTags[i] == tag)
            return tag;
    }

    sheet.data = sStageMarkerGfx[idx];
    sheet.size = STAGE_MARKER_SHEET_SIZE;
    sheet.tag = tag;
    LoadSpriteSheet(&sheet);
    sLoadedMarkerTags[sLoadedMarkerCount++] = tag;
    return tag;
}

static u8 CreateStageboxPair(bool32 isPlayer, enum BattlerId battler)
{
    u8 leftId, rightId;
    s16 x, y;
    const struct SpriteTemplate *tmpl = isPlayer ? &sSpriteTemplate_StageboxPlayer : &sSpriteTemplate_StageboxOpponent;

    GetBattlerHealthboxCoords(battler, &x, &y);

    // Same anchor as the healthbox left sprite; right half tracks +64.
    leftId = CreateSprite(tmpl, x, y, 1);
    if (leftId == MAX_SPRITES)
        return MAX_SPRITES;

    rightId = CreateSpriteAtEnd(tmpl, x + 64, y, 1);
    if (rightId == MAX_SPRITES)
    {
        DestroySprite(&gSprites[leftId]);
        return MAX_SPRITES;
    }

    gSprites[rightId].oam.tileNum += STAGEBOX_RIGHT_TILE_OFF;
    gSprites[rightId].sLinkedSpriteId = leftId;
    gSprites[rightId].callback = SpriteCB_StageboxRight;

    gSprites[leftId].sLinkedSpriteId = rightId;
    return leftId;
}

static void CreateMarkersForBattler(enum BattlerId battler, bool32 isPlayer, u32 slotBase)
{
    u32 col;
    s16 baseX, baseY;

    GetBattlerHealthboxCoords(battler, &baseX, &baseY);

    for (col = 0; col < STAGE_STAT_COUNT; col++)
    {
        s8 delta = GetStageDelta(battler, col);
        u32 slot = slotBase + col;
        struct SpriteTemplate tmpl;
        u16 tag;
        u8 spriteId;

        sMarkerSpriteIds[slot] = MAX_SPRITES;
        if (delta == 0)
            continue;

        tag = EnsureMarkerSheetLoaded(delta);
        tmpl.tileTag = tag;
        tmpl.paletteTag = TAG_STAGEBOX_PAL;
        tmpl.oam = &sOam_Stagebox;
        tmpl.anims = gDummySpriteAnimTable;
        tmpl.images = NULL;
        tmpl.affineAnims = gDummySpriteAffineAnimTable;
        tmpl.callback = SpriteCallbackDummy;

        // Attack at stagebox origin; each next stat +17px. Subpriority 0 = above the box.
        spriteId = CreateSprite(&tmpl, baseX + (s16)(col * STAGE_COLUMN_STRIDE), baseY, 0);
        if (spriteId == MAX_SPRITES)
            continue;

        gSprites[spriteId].oam.priority = 0;
        sMarkerSpriteIds[slot] = spriteId;
    }
}

static void DestroyAllMarkers(void)
{
    u32 i;

    for (i = 0; i < STAGE_MARKER_SLOT_COUNT; i++)
    {
        if (sMarkerSpriteIds[i] < MAX_SPRITES)
        {
            DestroySprite(&gSprites[sMarkerSpriteIds[i]]);
            sMarkerSpriteIds[i] = MAX_SPRITES;
        }
    }

    for (i = 0; i < sLoadedMarkerCount; i++)
        FreeSpriteTilesByTag(sLoadedMarkerTags[i]);
    sLoadedMarkerCount = 0;
}

static void ShowBattleStageboxes(void)
{
    enum BattlerId player = GetBattlerAtPosition(B_POSITION_PLAYER_LEFT);
    enum BattlerId opponent = GetBattlerAtPosition(B_POSITION_OPPONENT_LEFT);
    u32 i;

    if (sStageboxesVisible)
        return;

    for (i = 0; i < STAGE_MARKER_SLOT_COUNT; i++)
        sMarkerSpriteIds[i] = MAX_SPRITES;
    sLoadedMarkerCount = 0;

    LoadSpritePalette(&sStageboxSpritePal);
    LoadSpriteSheet(&sStageboxPlayerSheet);
    LoadSpriteSheet(&sStageboxOpponentSheet);

    sStageboxMainSpriteIds[0] = CreateStageboxPair(TRUE, player);
    sStageboxMainSpriteIds[1] = CreateStageboxPair(FALSE, opponent);

    CreateMarkersForBattler(player, TRUE, 0);
    CreateMarkersForBattler(opponent, FALSE, STAGE_STAT_COUNT);

    sStageboxesVisible = TRUE;
}

void HideBattleStageboxes(void)
{
    if (!sStageboxesVisible)
        return;

    DestroyAllMarkers();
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
