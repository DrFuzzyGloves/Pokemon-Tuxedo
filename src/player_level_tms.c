#include "global.h"
#include "item.h"
#include "line_break.h"
#include "move.h"
#include "player_level_tms.h"
#include "string_util.h"
#include "text.h"

#define PLAYER_LEVEL_TM_DESC_WIDTH 104
#define PLAYER_LEVEL_TM_DESC_LINES 3

static EWRAM_DATA u8 sPlayerLevelTmDescBuffer[128] = {0};

static const enum Move sPlayerLevelTmMoves[PLAYER_LEVEL_TM_COUNT] =
{
    MOVE_WORK_UP,          // TM01
    MOVE_POWER_UP_PUNCH,   // TM02
    MOVE_TRAILBLAZE,       // TM03
    MOVE_CHILLING_WATER,   // TM04
    MOVE_FLAME_CHARGE,     // TM05
    MOVE_POUNCE,           // TM06
    MOVE_MUD_SHOT,         // TM07
    MOVE_BULLDOZE,         // TM08
    MOVE_ROCK_TOMB,        // TM09
    MOVE_AERIAL_ACE,       // TM10
    MOVE_DISARMING_VOICE,  // TM11
    MOVE_SNARL,            // TM12
    MOVE_ICY_WIND,         // TM13
    MOVE_ELECTROWEB,       // TM14
    MOVE_ACID_SPRAY,       // TM15
    MOVE_THIEF,            // TM16
    MOVE_EARTHQUAKE,       // TM17
    MOVE_HIGH_HORSEPOWER,  // TM18
    MOVE_CLOSE_COMBAT,     // TM19
    MOVE_BRICK_BREAK,      // TM20
    MOVE_DRAIN_PUNCH,      // TM21
    MOVE_STONE_EDGE,       // TM22
    MOVE_ROCK_SLIDE,       // TM23
    MOVE_IRON_HEAD,        // TM24
    MOVE_PLAY_ROUGH,       // TM25
    MOVE_OUTRAGE,          // TM26
    MOVE_DRAGON_CLAW,      // TM27
    MOVE_SCALE_SHOT,       // TM28
    MOVE_CRUNCH,           // TM29
    MOVE_KNOCK_OFF,        // TM30
    MOVE_THROAT_CHOP,      // TM31
    MOVE_SHADOW_CLAW,      // TM32
    MOVE_POLTERGEIST,      // TM33
    MOVE_X_SCISSOR,        // TM34
    MOVE_LEECH_LIFE,       // TM35
    MOVE_POISON_JAB,       // TM36
    MOVE_GUNK_SHOT,        // TM37
    MOVE_SEED_BOMB,        // TM38
    MOVE_LIQUIDATION,      // TM39
    MOVE_FLARE_BLITZ,      // TM40
    MOVE_WILD_CHARGE,      // TM41
    MOVE_ICICLE_CRASH,     // TM42
    MOVE_TRIPLE_AXEL,      // TM43
    MOVE_BRAVE_BIRD,       // TM44
    MOVE_DUAL_WINGBEAT,    // TM45
    MOVE_BODY_PRESS,       // TM46
    MOVE_FLAMETHROWER,     // TM47
    MOVE_FIRE_BLAST,       // TM48
    MOVE_OVERHEAT,         // TM49
    MOVE_SCALD,            // TM50
    MOVE_WATER_PULSE,      // TM51
    MOVE_HYDRO_PUMP,       // TM52
    MOVE_THUNDERBOLT,      // TM53
    MOVE_THUNDER,          // TM54
    MOVE_ICE_BEAM,         // TM55
    MOVE_BLIZZARD,         // TM56
    MOVE_ENERGY_BALL,      // TM57
    MOVE_GIGA_DRAIN,       // TM58
    MOVE_LEAF_STORM,       // TM59
    MOVE_PSYCHIC,          // TM60
    MOVE_PSYSHOCK,         // TM61
    MOVE_SHADOW_BALL,      // TM62
    MOVE_DARK_PULSE,       // TM63
    MOVE_FLASH_CANNON,     // TM64
    MOVE_DAZZLING_GLEAM,   // TM65
    MOVE_MOONBLAST,        // TM66
    MOVE_DRAGON_PULSE,     // TM67
    MOVE_DRACO_METEOR,     // TM68
    MOVE_SLUDGE_BOMB,      // TM69
    MOVE_EARTH_POWER,      // TM70
    MOVE_AIR_SLASH,        // TM71
    MOVE_AURA_SPHERE,      // TM72
    MOVE_U_TURN,           // TM73
    MOVE_VOLT_SWITCH,      // TM74
    MOVE_FLIP_TURN,        // TM75
    MOVE_PARTING_SHOT,     // TM76
    MOVE_PROTECT,          // TM77
    MOVE_SUBSTITUTE,       // TM78
    MOVE_TAUNT,            // TM79
    MOVE_ENCORE,           // TM80
    MOVE_TRICK,            // TM81
    MOVE_STEALTH_ROCK,     // TM82
    MOVE_SPIKES,           // TM83
    MOVE_TOXIC_SPIKES,     // TM84
    MOVE_DEFOG,            // TM85
    MOVE_ROOST,            // TM86
    MOVE_SWORDS_DANCE,     // TM87
    MOVE_NASTY_PLOT,       // TM88
    MOVE_CALM_MIND,        // TM89
    MOVE_BULK_UP,          // TM90
    MOVE_DRAGON_DANCE,     // TM91
    MOVE_AGILITY,          // TM92
    MOVE_TAILWIND,         // TM93
    MOVE_TRICK_ROOM,       // TM94
    MOVE_THUNDER_WAVE,     // TM95
    MOVE_WILL_O_WISP,      // TM96
    MOVE_TOXIC,            // TM97
    MOVE_SUNNY_DAY,        // TM98
    MOVE_RAIN_DANCE,       // TM99
    MOVE_SANDSTORM,        // TM100
};

bool32 IsPlayerLevelTmItem(enum Item item)
{
    return item >= ITEM_TM01 && item <= ITEM_TM100;
}

enum Move GetPlayerLevelTmMove(enum Item item)
{
    if (!IsPlayerLevelTmItem(item))
        return MOVE_NONE;
    return sPlayerLevelTmMoves[item - ITEM_TM01];
}

u32 GetPlayerLevelTmNumber(enum Item item)
{
    if (!IsPlayerLevelTmItem(item))
        return 0;
    return (item - ITEM_TM01) + 1;
}

const u8 *BuildPlayerLevelTmDescription(enum Item item)
{
    static const u8 sText_TM[] = _("TM");
    static const u8 sText_ColonSpace[] = _(": ");
    u8 number[4];
    enum Move move = GetPlayerLevelTmMove(item);

    ConvertIntToDecimalStringN(number, GetPlayerLevelTmNumber(item), STR_CONV_MODE_LEFT_ALIGN, 3);
    StringCopy(sPlayerLevelTmDescBuffer, sText_TM);
    StringAppend(sPlayerLevelTmDescBuffer, number);
    StringAppend(sPlayerLevelTmDescBuffer, sText_ColonSpace);
    StringAppend(sPlayerLevelTmDescBuffer, GetMoveDescription(move));
    BreakStringAutomatic(sPlayerLevelTmDescBuffer, PLAYER_LEVEL_TM_DESC_WIDTH, PLAYER_LEVEL_TM_DESC_LINES, FONT_NORMAL, HIDE_SCROLL_PROMPT);
    return sPlayerLevelTmDescBuffer;
}
