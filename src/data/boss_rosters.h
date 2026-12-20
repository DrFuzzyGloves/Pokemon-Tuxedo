/* Slim boss roster pools — included from boss_roster.c */
/* Per-band: moves, item, abilityNum, forcedSpecies (NONE = family + evo). */
/* Includes below help VS Code IntelliSense when editing this file alone. */

#include "boss_roster.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/items.h"

// - KKKK - Boss Roster - GYM LEADER: ROXANNE

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sRoxanneEncounters[] = {
    {12, 15}, // badge battle
    {32, 37}, // rematch
};

// - Normal Pool
static const enum Species sRoxanneViableFamilies[] =
{
    SPECIES_GEODUDE,        // 1
    SPECIES_GEODUDE_ALOLA,  // 2
    SPECIES_ROGGENROLA,     // 3
    SPECIES_DWEBBLE,        // 4
    SPECIES_NACLI,          // 5
    SPECIES_RHYHORN,        // 6
    SPECIES_STONJOURNER,    // 7
    SPECIES_BINACLE,        // 8
    SPECIES_ANORITH,        // 9
    SPECIES_LILEEP,         // 10
    SPECIES_SUDOWOODO,      // 11
    SPECIES_RELICANTH,      // 12
    SPECIES_ROLYCOLY,       // 13
    SPECIES_AMAURA,         // 14
    SPECIES_CORSOLA,        // 15
    SPECIES_TIRTOUGA,       // 16
    SPECIES_KLAWF,          // 17
    SPECIES_SHUCKLE,        // 18
    SPECIES_LARVITAR,       // 19
    SPECIES_ARON,           // 20
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gRoxanneBossPool =
{
    .encounters = sRoxanneEncounters,
    .encounterCount = 2,
    .viableFamilies = sRoxanneViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_NOSEPASS,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ROCK_TOMB, MOVE_HARDEN, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_THUNDER_WAVE, MOVE_VOLT_SWITCH, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POWER_GEM, MOVE_FLASH_CANNON, MOVE_EARTH_POWER, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_FLASH_CANNON, MOVE_BODY_PRESS, MOVE_VOLT_SWITCH},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PROBOPASS,
            }
            },
        },
        {
            .family = SPECIES_AERODACTYL,
            .bands = {
            {
                .moves = {MOVE_WING_ATTACK, MOVE_ROCK_TOMB, MOVE_BITE, MOVE_SUPERSONIC},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_WING_ATTACK, MOVE_CRUNCH, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_ICE_FANG},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STONE_EDGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_ICE_FANG},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_LARVITAR,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_ROCK_TOMB, MOVE_LEER, MOVE_SANDSTORM},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_BITE, MOVE_BULLDOZE, MOVE_SCREECH},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PUPITAR,
            },
            {
                .moves = {MOVE_STONE_EDGE, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_TYRANITAR,
            }
            },
        },
        {
            .family = SPECIES_CRANIDOS,
            .bands = {
            {
                .moves = {MOVE_HEADBUTT, MOVE_ROCK_TOMB, MOVE_FOCUS_ENERGY, MOVE_LEER},
                .heldItem = ITEM_MUSCLE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_ZEN_HEADBUTT, MOVE_BULLDOZE, MOVE_SCARY_FACE},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_ZEN_HEADBUTT, MOVE_FIRE_PUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEAD_SMASH, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_FIRE_PUNCH},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_RAMPARDOS,
            }
            },
        },
        {
            .family = SPECIES_TYRUNT,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_ROCK_TOMB, MOVE_TAIL_WHIP, MOVE_ROAR},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_TOMB, MOVE_DRAGON_TAIL, MOVE_BITE, MOVE_FIRE_FANG},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_DRAGON_CLAW, MOVE_CRUNCH, MOVE_FIRE_FANG},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEAD_SMASH, MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_TYRANTRUM,
            }
            },
        },
        {
            .family = SPECIES_GLIMMET,
            .bands = {
            {
                .moves = {MOVE_ACID_SPRAY, MOVE_ROCK_THROW, MOVE_MUD_SHOT, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ANCIENT_POWER, MOVE_VENOSHOCK, MOVE_ACID_SPRAY, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POWER_GEM, MOVE_SLUDGE_WAVE, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MORTAL_SPIN, MOVE_POWER_GEM, MOVE_SLUDGE_WAVE, MOVE_EARTH_POWER},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLIMMORA,
            }
            },
        },
        {
            .family = SPECIES_ROCKRUFF,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ROCK_TOMB, MOVE_BITE, MOVE_HOWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_ACCELEROCK, MOVE_BITE, MOVE_FIRE_FANG},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STONE_EDGE, MOVE_ACCELEROCK, MOVE_CRUNCH, MOVE_DRILL_RUN},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_LYCANROC_MIDNIGHT,
            },
            {
                .moves = {MOVE_STONE_EDGE, MOVE_ACCELEROCK, MOVE_CLOSE_COMBAT, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_LYCANROC_DUSK,
            }
            },
        },
        {
            .family = SPECIES_CHEWTLE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_BITE, MOVE_ROCK_TOMB},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_SHELL, MOVE_ROCK_TOMB, MOVE_BITE, MOVE_PROTECT},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DREDNAW,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_ICE_FANG},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DREDNAW,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_LIQUIDATION, MOVE_STONE_EDGE, MOVE_EARTHQUAKE},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DREDNAW,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - GYM LEADER: BRAWLY

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sBrawlyEncounters[] = {
    {16, 19}, // badge battle
    {33, 37}, // rematch
};

// - Normal Pool
static const enum Species sBrawlyViableFamilies[] =
{
    SPECIES_MANKEY,                // 1
    SPECIES_MACHOP,                // 2
    SPECIES_TAUROS_PALDEA_COMBAT,  // 3
    SPECIES_TYROGUE,               // 4
    SPECIES_POLIWAG,               // 5
    SPECIES_THROH,                 // 6
    SPECIES_SAWK,                  // 7
    SPECIES_PANCHAM,               // 8
    SPECIES_CRABRAWLER,            // 9
    SPECIES_TIMBURR,               // 10
    SPECIES_FALINKS,               // 11
    SPECIES_CLOBBOPUS,             // 12
    SPECIES_SCRAGGY,               // 13
    SPECIES_MIENFOO,               // 14
    SPECIES_SHROOMISH,             // 15
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gBrawlyBossPool =
{
    .encounters = sBrawlyEncounters,
    .encounterCount = 2,
    .viableFamilies = sBrawlyViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_MAKUHITA,
            .bands = {
            {
                .moves = {MOVE_ARM_THRUST, MOVE_FAKE_OUT, MOVE_TACKLE, MOVE_SAND_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FORCE_PALM, MOVE_KNOCK_OFF, MOVE_FAKE_OUT, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_FACADE, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TYROGUE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_MACH_PUNCH, MOVE_FAKE_OUT, MOVE_HELPING_HAND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_MACH_PUNCH, MOVE_THUNDER_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_PUNCHING_GLOVE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HITMONCHAN,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_ICE_PUNCH, MOVE_THUNDER_PUNCH, MOVE_MACH_PUNCH},
                .heldItem = ITEM_PUNCHING_GLOVE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HITMONCHAN,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_ICE_PUNCH, MOVE_THUNDER_PUNCH, MOVE_MACH_PUNCH},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HITMONCHAN,
            }
            },
        },
        {
            .family = SPECIES_TYROGUE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_MACH_PUNCH, MOVE_FAKE_OUT, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_MUSCLE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRICK_BREAK, MOVE_LOW_SWEEP, MOVE_FAKE_OUT, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_WIDE_LENS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HITMONLEE,
            },
            {
                .moves = {MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_BLAZE_KICK, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_BLACK_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HITMONLEE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_POISON_JAB, MOVE_STONE_EDGE},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HITMONLEE,
            }
            },
        },
        {
            .family = SPECIES_HERACROSS,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ARM_THRUST, MOVE_FURY_ATTACK, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRICK_BREAK, MOVE_PIN_MISSILE, MOVE_AERIAL_ACE, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PIN_MISSILE, MOVE_ROCK_BLAST, MOVE_CLOSE_COMBAT, MOVE_BULK_UP},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_MEGAHORN, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_RIOLU,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_FORCE_PALM, MOVE_METAL_CLAW, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AURA_SPHERE, MOVE_FORCE_PALM, MOVE_METAL_CLAW, MOVE_WORK_UP},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_EXTREME_SPEED, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_METEOR_MASH, MOVE_EXTREME_SPEED, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TEPIG,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_EMBER, MOVE_ARM_THRUST, MOVE_DEFENSE_CURL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_ARM_THRUST, MOVE_ASSURANCE, MOVE_BULK_UP},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_BRICK_BREAK, MOVE_WILD_CHARGE, MOVE_TRAILBLAZE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_WILD_CHARGE, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_FLAMIGO,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_DOUBLE_KICK, MOVE_WING_ATTACK, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_LOW_KICK, MOVE_FEINT, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DUAL_WINGBEAT, MOVE_CLOSE_COMBAT, MOVE_THROAT_CHOP, MOVE_U_TURN},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_THROAT_CHOP},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_HAWLUCHA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WING_ATTACK, MOVE_BRICK_BREAK, MOVE_DETECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLYING_PRESS, MOVE_AERIAL_ACE, MOVE_HONE_CLAWS, MOVE_U_TURN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ACROBATICS, MOVE_BRICK_BREAK, MOVE_SWORDS_DANCE, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CLOSE_COMBAT, MOVE_ACROBATICS, MOVE_SWORDS_DANCE, MOVE_STONE_EDGE},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - GYM LEADER: WATTSON

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sWattsonEncounters[] = {
    {21, 24}, // badge battle
    {36, 40}, // rematch
};

// - Normal Pool
static const enum Species sWattsonViableFamilies[] =
{
    SPECIES_CHINCHOU,       // 1
    SPECIES_JOLTIK,         // 2
    SPECIES_GEODUDE_ALOLA,  // 3
    SPECIES_PACHIRISU,      // 4
    SPECIES_TYNAMO,         // 5
    SPECIES_HELIOPTILE,     // 6
    SPECIES_EMOLGA,         // 7
    SPECIES_PAWMI,          // 8
    SPECIES_TOXEL,          // 9
    SPECIES_MAREEP,         // 10
    SPECIES_VOLTORB,        // 11
    SPECIES_YAMPER,         // 12
    SPECIES_TOGEDEMARU,     // 13
    SPECIES_WATTREL,        // 14
    SPECIES_PIKACHU,        // 15
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gWattsonBossPool =
{
    .encounters = sWattsonEncounters,
    .encounterCount = 2,
    .viableFamilies = sWattsonViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_ELECTRIKE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SPARK, MOVE_THUNDER_WAVE, MOVE_HOWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHOCK_WAVE, MOVE_BITE, MOVE_QUICK_ATTACK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_FLAMETHROWER, MOVE_SNARL},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_OVERHEAT, MOVE_SNARL},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MAGNEMITE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_THUNDER_SHOCK, MOVE_SUPERSONIC, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHOCK_WAVE, MOVE_MIRROR_SHOT, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_IRON_DEFENSE, MOVE_BODY_PRESS},
                .heldItem = ITEM_AIR_BALLOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ELECTABUZZ,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_THUNDER_SHOCK, MOVE_LOW_KICK, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDER_PUNCH, MOVE_LOW_KICK, MOVE_SWIFT, MOVE_LIGHT_SCREEN},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WILD_CHARGE, MOVE_ICE_PUNCH, MOVE_FIRE_PUNCH, MOVE_LOW_KICK},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WILD_CHARGE, MOVE_ICE_PUNCH, MOVE_EARTHQUAKE, MOVE_CROSS_CHOP},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_EEVEE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_QUICK_ATTACK, MOVE_SAND_ATTACK, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHOCK_WAVE, MOVE_QUICK_ATTACK, MOVE_DOUBLE_KICK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_SHADOW_BALL, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            },
            {
                .moves = {MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_SHADOW_BALL, MOVE_ALLURING_VOICE},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_JOLTEON,
            }
            },
        },
        {
            .family = SPECIES_TADBULB,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_THUNDER_SHOCK, MOVE_WATER_GUN, MOVE_CHARGE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHOCK_WAVE, MOVE_WATER_PULSE, MOVE_ACID_SPRAY, MOVE_MUD_SHOT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PARABOLIC_CHARGE, MOVE_MUDDY_WATER, MOVE_ACID_SPRAY, MOVE_SLACK_OFF},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PARABOLIC_CHARGE, MOVE_MUDDY_WATER, MOVE_ACID_SPRAY, MOVE_VOLT_SWITCH},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SHINX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_BITE, MOVE_SPARK, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_THUNDER_FANG, MOVE_BITE, MOVE_ICE_FANG, MOVE_HOWL},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WILD_CHARGE, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_TRAILBLAZE},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FACADE, MOVE_WILD_CHARGE, MOVE_CRUNCH, MOVE_ICE_FANG},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_BLITZLE,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_SHOCK_WAVE, MOVE_FLAME_CHARGE, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SPARK, MOVE_FLAME_CHARGE, MOVE_DOUBLE_KICK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_MAGNET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WILD_CHARGE, MOVE_FLAME_CHARGE, MOVE_HIGH_HORSEPOWER, MOVE_VOLT_SWITCH},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WILD_CHARGE, MOVE_OVERHEAT, MOVE_HIGH_HORSEPOWER, MOVE_VOLT_SWITCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_STUNFISK,
            .bands = {
            {
                .moves = {MOVE_MUD_SLAP, MOVE_THUNDER_SHOCK, MOVE_WATER_GUN, MOVE_ENDURE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MUD_BOMB, MOVE_SHOCK_WAVE, MOVE_THUNDER_WAVE, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_DISCHARGE, MOVE_YAWN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_DISCHARGE, MOVE_YAWN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - GYM LEADER: FLANNERY

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sFlanneryEncounters[] = {
    {25, 29}, // badge battle
    {36, 40}, // rematch
};

// - Normal Pool
static const enum Species sFlanneryViableFamilies[] =
{
    SPECIES_SALANDIT,    // 1
    SPECIES_NUMEL,       // 2
    SPECIES_DARUMAKA,    // 3
    SPECIES_FLETCHLING,  // 4
    SPECIES_SLUGMA,      // 5
    SPECIES_LITLEO,      // 6
    SPECIES_ROLYCOLY,    // 7
    SPECIES_LITWICK,     // 8
    SPECIES_HOUNDOUR,    // 9
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gFlanneryBossPool =
{
    .encounters = sFlanneryEncounters,
    .encounterCount = 2,
    .viableFamilies = sFlanneryViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_TORKOAL,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_SMOG, MOVE_RAPID_SPIN, MOVE_WITHDRAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_BODY_SLAM, MOVE_RAPID_SPIN, MOVE_YAWN},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_SOLAR_BEAM, MOVE_EARTH_POWER, MOVE_YAWN},
                .heldItem = ITEM_HEAT_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ERUPTION, MOVE_SOLAR_BEAM, MOVE_EARTH_POWER, MOVE_RAPID_SPIN},
                .heldItem = ITEM_HEAT_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_VULPIX,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_QUICK_ATTACK, MOVE_WILL_O_WISP, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_WILL_O_WISP, MOVE_HEX, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_SOLAR_BEAM, MOVE_SCORCHING_SANDS, MOVE_NASTY_PLOT},
                .heldItem = ITEM_HEAT_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_BLAST, MOVE_SOLAR_BEAM, MOVE_SCORCHING_SANDS, MOVE_NASTY_PLOT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MAGMAR,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_SMOG, MOVE_FEINT_ATTACK, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_BURST, MOVE_CLEAR_SMOG, MOVE_MACH_PUNCH, MOVE_WILL_O_WISP},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_THUNDERBOLT, MOVE_PSYCHIC, MOVE_FOCUS_BLAST},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_SCORCHING_SANDS, MOVE_FOCUS_BLAST},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_HEATMOR,
            .bands = {
            {
                .moves = {MOVE_INCINERATE, MOVE_LICK, MOVE_TACKLE, MOVE_HONE_CLAWS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_LASH, MOVE_BUG_BITE, MOVE_SUCKER_PUNCH, MOVE_HONE_CLAWS},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_LASH, MOVE_KNOCK_OFF, MOVE_THUNDER_PUNCH, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_KNOCK_OFF, MOVE_STOMPING_TANTRUM, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CYNDAQUIL,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_EMBER, MOVE_QUICK_ATTACK, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_QUICK_ATTACK, MOVE_ROLLOUT, MOVE_WILL_O_WISP},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_SCORCHING_SANDS, MOVE_EXTRASENSORY, MOVE_FOCUS_BLAST},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ERUPTION, MOVE_FLAMETHROWER, MOVE_SCORCHING_SANDS, MOVE_FOCUS_BLAST},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TURTONATOR,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_TACKLE, MOVE_SMOG, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_INCINERATE, MOVE_DRAGON_PULSE, MOVE_BODY_SLAM, MOVE_SHELL_TRAP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_DRAGON_PULSE, MOVE_SCORCHING_SANDS, MOVE_SHELL_TRAP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_FIRE_BLAST, MOVE_DRAGON_PULSE, MOVE_SCORCHING_SANDS},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CHARCADET,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_ASTONISH, MOVE_CLEAR_SMOG, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_PSYSHOCK, MOVE_CLEAR_SMOG, MOVE_WILL_O_WISP},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARMAROUGE,
            },
            {
                .moves = {MOVE_ARMOR_CANNON, MOVE_PSYSHOCK, MOVE_ENERGY_BALL, MOVE_AURA_SPHERE},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARMAROUGE,
            },
            {
                .moves = {MOVE_ARMOR_CANNON, MOVE_EXPANDING_FORCE, MOVE_AURA_SPHERE, MOVE_ENERGY_BALL},
                .heldItem = ITEM_WEAKNESS_POLICY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_ARMAROUGE,
            }
            },
        },
        {
            .family = SPECIES_CHARCADET,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_ASTONISH, MOVE_CLEAR_SMOG, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_SHADOW_SNEAK, MOVE_CLEAR_SMOG, MOVE_WILL_O_WISP},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CERULEDGE,
            },
            {
                .moves = {MOVE_BITTER_BLADE, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CERULEDGE,
            },
            {
                .moves = {MOVE_BITTER_BLADE, MOVE_POLTERGEIST, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_CERULEDGE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - GYM LEADER: NORMAN

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sNormanEncounters[] = {
    {28, 31}, // badge battle
    {42, 45}, // rematch
};

// - Normal Pool
static const enum Species sNormanViableFamilies[] =
{
    SPECIES_KECLEON,    // 1
    SPECIES_ORANGURU,   // 2
    SPECIES_TAUROS,     // 3
    SPECIES_BUNEARY,    // 4
    SPECIES_KOMALA,     // 5
    SPECIES_CHANSEY,    // 6
    SPECIES_DUNSPARCE,  // 7
    SPECIES_AIPOM,      // 8
    SPECIES_GIRAFARIG,  // 9
    SPECIES_WOOLOO,     // 10
    SPECIES_WHISMUR,    // 11
    SPECIES_SPINDA,     // 12
    SPECIES_DITTO,      // 13
    SPECIES_GLAMEOW,    // 14
    SPECIES_MINCCINO,   // 15
    SPECIES_SKWOVET,    // 16
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gNormanBossPool =
{
    .encounters = sNormanEncounters,
    .encounterCount = 2,
    .viableFamilies = sNormanViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_SLAKOTH,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_YAWN, MOVE_ENCORE, MOVE_SLACK_OFF},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLASH, MOVE_KNOCK_OFF, MOVE_YAWN, MOVE_SLACK_OFF},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FACADE, MOVE_SHADOW_CLAW, MOVE_HAMMER_ARM, MOVE_SLACK_OFF},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGA_IMPACT, MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_PLAY_ROUGH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_KANGASKHAN,
            .bands = {
            {
                .moves = {MOVE_COMET_PUNCH, MOVE_FAKE_OUT, MOVE_BITE, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FAKE_OUT, MOVE_BODY_SLAM, MOVE_BITE, MOVE_POWER_UP_PUNCH},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FAKE_OUT, MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FAKE_OUT, MOVE_DOUBLE_EDGE, MOVE_EARTHQUAKE, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SNORLAX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_LICK, MOVE_DEFENSE_CURL, MOVE_YAWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_CRUNCH, MOVE_YAWN, MOVE_REST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_CURSE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_CURSE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_BOUFFALANT,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_HORN_ATTACK, MOVE_FOCUS_ENERGY, MOVE_SCARY_FACE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEADBUTT, MOVE_REVENGE, MOVE_HORN_ATTACK, MOVE_SCARY_FACE},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEAD_CHARGE, MOVE_THROAT_CHOP, MOVE_HIGH_HORSEPOWER, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEAD_CHARGE, MOVE_EARTHQUAKE, MOVE_CLOSE_COMBAT, MOVE_THROAT_CHOP},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_LICKITUNG,
            .bands = {
            {
                .moves = {MOVE_LICK, MOVE_TACKLE, MOVE_ROLLOUT, MOVE_DEFENSE_CURL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_KNOCK_OFF, MOVE_POWER_WHIP, MOVE_SUPERSONIC},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_KNOCK_OFF, MOVE_POWER_WHIP, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE, MOVE_POWER_WHIP},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_PORYGON,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_PSYBEAM, MOVE_CONVERSION, MOVE_SHARPEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TRI_ATTACK, MOVE_PSYBEAM, MOVE_THUNDER_WAVE, MOVE_RECOVER},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TRI_ATTACK, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_RECOVER},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TRI_ATTACK, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_SHADOW_BALL},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TEDDIURSA,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_LICK, MOVE_FAKE_TEARS, MOVE_BABY_DOLL_EYES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLASH, MOVE_BULLDOZE, MOVE_BRICK_BREAK, MOVE_BULK_UP},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FACADE, MOVE_HEADLONG_RUSH, MOVE_CRUNCH, MOVE_DRAIN_PUNCH},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ZANGOOSE,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_QUICK_ATTACK, MOVE_FURY_CUTTER, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SLASH, MOVE_QUICK_ATTACK, MOVE_X_SCISSOR, MOVE_HONE_CLAWS},
                .heldItem = ITEM_SILK_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BODY_SLAM, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FACADE, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_TOXIC_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - GYM LEADER: WINONA

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sWinonaEncounters[] = {
    {30, 33}, // badge battle
    {38, 45}, // rematch
};

// - Normal Pool
static const enum Species sWinonaViableFamilies[] =
{
    SPECIES_TROPIUS,       // 1
    SPECIES_PIDGEY,        // 2
    SPECIES_STARLY,        // 3
    SPECIES_PIDOVE,        // 4
    SPECIES_WINGULL,       // 5
    SPECIES_SIGILYPH,      // 6
    SPECIES_TAILLOW,       // 7
    SPECIES_PIKIPEK,       // 8
    SPECIES_SQUAWKABILLY,  // 9
    SPECIES_NOIBAT,        // 10
    SPECIES_BOMBIRDIER,    // 11
    SPECIES_CHATOT,        // 12
    SPECIES_WOOBAT,        // 13
    SPECIES_SPEAROW,       // 14
    SPECIES_NATU,          // 15
    SPECIES_DELIBIRD,      // 16
    SPECIES_FARFETCHD,     // 17
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gWinonaBossPool =
{
    .encounters = sWinonaEncounters,
    .encounterCount = 2,
    .viableFamilies = sWinonaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_SWABLU,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_ASTONISH, MOVE_DISARMING_VOICE, MOVE_SING},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_PLUCK, MOVE_ROOST, MOVE_SAFEGUARD},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_DRAGON_CLAW, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ARCHEN,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_ROCK_THROW, MOVE_QUICK_ATTACK, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ACROBATICS, MOVE_ROCK_SLIDE, MOVE_U_TURN, MOVE_EARTHQUAKE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ACROBATICS, MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_U_TURN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_YANMA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_QUICK_ATTACK, MOVE_AIR_CUTTER, MOVE_DETECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AIR_CUTTER, MOVE_BUG_BITE, MOVE_QUICK_ATTACK, MOVE_DETECT},
                .heldItem = ITEM_SILVER_POWDER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUG_BUZZ, MOVE_AIR_SLASH, MOVE_ANCIENT_POWER, MOVE_DETECT},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BUG_BUZZ, MOVE_AIR_SLASH, MOVE_GIGA_DRAIN, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ROOKIDEE,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_POWER_TRIP, MOVE_HONE_CLAWS, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLUCK, MOVE_STEEL_WING, MOVE_HONE_CLAWS, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_IRON_HEAD, MOVE_U_TURN, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_BRAVE_BIRD, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_GLIGAR,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_QUICK_ATTACK, MOVE_SAND_ATTACK, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_BULLDOZE, MOVE_KNOCK_OFF, MOVE_ROOST},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_FACADE, MOVE_KNOCK_OFF, MOVE_PROTECT},
                .heldItem = ITEM_TOXIC_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_EARTHQUAKE, MOVE_FACADE, MOVE_PROTECT},
                .heldItem = ITEM_TOXIC_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MINIOR,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ROLLOUT, MOVE_SWIFT, MOVE_DEFENSE_CURL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POWER_GEM, MOVE_ACROBATICS, MOVE_ANCIENT_POWER, MOVE_ROLLOUT},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_ROCK_SLIDE, MOVE_ACROBATICS, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_ACROBATICS, MOVE_STONE_EDGE, MOVE_EARTHQUAKE},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SKARMORY,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_METAL_CLAW, MOVE_SAND_ATTACK, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STEEL_WING, MOVE_AIR_CUTTER, MOVE_STEALTH_ROCK, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_STEALTH_ROCK, MOVE_WHIRLWIND, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_SPIKES, MOVE_ROOST},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ORICORIO_SENSU,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_PECK, MOVE_AIR_CUTTER, MOVE_FEATHER_DANCE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AIR_CUTTER, MOVE_HEX, MOVE_ROOST, MOVE_TEETER_DANCE},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_REVELATION_DANCE, MOVE_AIR_SLASH, MOVE_CALM_MIND, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_QUIVER_DANCE, MOVE_REVELATION_DANCE, MOVE_HURRICANE, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - GYM LEADER: TATE AND LIZA

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sTateAndLizaEncounters[] = {
    {41, 42}, // badge battle
    {48, 50}, // rematch
};

// - Normal Pool
static const enum Species sTateAndLizaViableFamilies[] =
{
    SPECIES_JYNX,            // 1
    SPECIES_MR_MIME,         // 2
    SPECIES_MR_MIME_GALAR,   // 3
    SPECIES_PONYTA_GALAR,    // 4
    SPECIES_FLITTLE,         // 5
    SPECIES_SLOWPOKE,        // 6
    SPECIES_SLOWPOKE_GALAR,  // 7
    SPECIES_DROWZEE,         // 8
    SPECIES_EXEGGCUTE,       // 9
    SPECIES_BLIPBUG,         // 10
    SPECIES_HATENNA,         // 11
    SPECIES_SPOINK,          // 12
    SPECIES_INDEEDEE,        // 13
    SPECIES_VELUZA,          // 14
    SPECIES_ORICORIO_PAU,    // 15
    SPECIES_ELGYEM,          // 16
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gTateAndLizaBossPool =
{
    .encounters = sTateAndLizaEncounters,
    .encounterCount = 2,
    .viableFamilies = sTateAndLizaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_LUNATONE,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_ROCK_THROW, MOVE_HYPNOSIS, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYSHOCK, MOVE_POWER_GEM, MOVE_CALM_MIND, MOVE_MOONLIGHT},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_POWER_GEM, MOVE_EARTH_POWER, MOVE_CALM_MIND},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_METEOR_BEAM, MOVE_PSYCHIC, MOVE_EARTH_POWER, MOVE_MOONBLAST},
                .heldItem = ITEM_POWER_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SOLROCK,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_ROCK_THROW, MOVE_TACKLE, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_ZEN_HEADBUTT, MOVE_WILL_O_WISP, MOVE_MORNING_SUN},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_ZEN_HEADBUTT, MOVE_EARTHQUAKE, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_EARTHQUAKE, MOVE_FLARE_BLITZ, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ABRA,
            .bands = {
            {
                .moves = {MOVE_PSYBEAM, MOVE_DAZZLING_GLEAM, MOVE_THUNDER_WAVE, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_DAZZLING_GLEAM, MOVE_ENERGY_BALL, MOVE_RECOVER},
                .heldItem = ITEM_TWISTED_SPOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_DAZZLING_GLEAM, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_FOCUS_BLAST, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_RALTS,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_DRAINING_KISS, MOVE_LIFE_DEW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYSHOCK, MOVE_DRAINING_KISS, MOVE_CALM_MIND, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE, MOVE_PROTECT},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DAZZLING_GLEAM, MOVE_MOONBLAST, MOVE_PSYCHIC, MOVE_MYSTICAL_FIRE},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_BALTOY,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_MUD_SLAP, MOVE_RAPID_SPIN, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYBEAM, MOVE_BULLDOZE, MOVE_REFLECT, MOVE_LIGHT_SCREEN},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_PSYCHIC, MOVE_REFLECT, MOVE_LIGHT_SCREEN},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_ICE_BEAM, MOVE_REFLECT, MOVE_LIGHT_SCREEN},
                .heldItem = ITEM_LIGHT_CLAY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_BRONZOR,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_CONFUSION, MOVE_GYRO_BALL, MOVE_HYPNOSIS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GYRO_BALL, MOVE_PSYSHOCK, MOVE_TRICK_ROOM, MOVE_PROTECT},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GYRO_BALL, MOVE_BODY_PRESS, MOVE_TRICK_ROOM, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_HEAVY_SLAM, MOVE_TRICK_ROOM},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_STARYU,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_SWIFT, MOVE_RAPID_SPIN, MOVE_RECOVER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_PSYBEAM, MOVE_ICY_WIND, MOVE_RECOVER},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_PSYCHIC, MOVE_ICE_BEAM, MOVE_THUNDERBOLT},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_PSYCHIC, MOVE_ICE_BEAM, MOVE_THUNDERBOLT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MUNNA,
            .bands = {
            {
                .moves = {MOVE_PSYBEAM, MOVE_DEFENSE_CURL, MOVE_YAWN, MOVE_MOONLIGHT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYSHOCK, MOVE_YAWN, MOVE_MOONLIGHT, MOVE_HELPING_HAND},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_CALM_MIND, MOVE_MOONLIGHT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_TRICK_ROOM, MOVE_HELPING_HAND},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - GYM LEADER: JUAN

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sJuanEncounters[] = {
    {42, 46}, // badge battle
    {46, 51}, // rematch
};

// - Normal Pool
static const enum Species sJuanViableFamilies[] =
{
    SPECIES_TYMPOLE,     // 1
    SPECIES_DUCKLETT,    // 2
    SPECIES_ARROKUDA,    // 3
    SPECIES_CORSOLA,     // 4
    SPECIES_WOOPER,      // 5
    SPECIES_MARILL,      // 6
    SPECIES_GOLDEEN,     // 7
    SPECIES_SKRELP,      // 8
    SPECIES_FINIZEN,     // 9
    SPECIES_LOTAD,       // 10
    SPECIES_POPPLIO,     // 11
    SPECIES_WISHIWASHI,  // 12
    SPECIES_BUIZEL,      // 13
    SPECIES_HORSEA,      // 14
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gJuanBossPool =
{
    .encounters = sJuanEncounters,
    .encounterCount = 2,
    .viableFamilies = sJuanViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_HORSEA,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_TWISTER, MOVE_SMOKESCREEN, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_DRAGON_BREATH, MOVE_AGILITY, MOVE_RAIN_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_ICE_BEAM, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_HURRICANE, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CLAMPERL,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_WHIRLPOOL, MOVE_CLAMP, MOVE_IRON_DEFENSE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_BITE, MOVE_ICE_FANG, MOVE_RAIN_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HUNTAIL,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_CRUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HUNTAIL,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_HUNTAIL,
            }
            },
        },
        {
            .family = SPECIES_DRACOVISH,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_TACKLE, MOVE_BITE, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_PROTECT},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FISHIOUS_REND, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_OUTRAGE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FISHIOUS_REND, MOVE_OUTRAGE, MOVE_PSYCHIC_FANGS, MOVE_CRUNCH},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TOTODILE,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_WATER_GUN, MOVE_BITE, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_CRUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_CRUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_REMORAID,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_AURORA_BEAM, MOVE_LOCK_ON, MOVE_HELPING_HAND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_AURORA_BEAM, MOVE_BULLET_SEED, MOVE_ACID_SPRAY},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_ICE_BEAM, MOVE_FLAMETHROWER, MOVE_ENERGY_BALL},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_FIRE_BLAST, MOVE_ENERGY_BALL},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_RELICANTH,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_ROCK_TOMB, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_ROCK_SLIDE, MOVE_YAWN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_HEAD_SMASH, MOVE_EARTHQUAKE, MOVE_YAWN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEAD_SMASH, MOVE_LIQUIDATION, MOVE_EARTHQUAKE, MOVE_ZEN_HEADBUTT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_VELUZA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_AQUA_JET, MOVE_PLUCK, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_CUTTER, MOVE_PSYCHO_CUT, MOVE_ICE_FANG, MOVE_RECOVER},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_CUTTER, MOVE_PSYCHO_CUT, MOVE_NIGHT_SLASH, MOVE_AQUA_JET},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FILLET_AWAY, MOVE_AQUA_CUTTER, MOVE_PSYCHO_CUT, MOVE_NIGHT_SLASH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SHELLDER,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_ICICLE_SPEAR, MOVE_WITHDRAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_SPEAR, MOVE_RAZOR_SHELL, MOVE_ICE_SHARD, MOVE_PROTECT},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_ICE_SHARD},
                .heldItem = ITEM_KINGS_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_DRILL_RUN},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - ELITE FOUR: SIDNEY

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sSidneyEncounters[] = {
    {47, 49}, // first league
    {47, 49}, // rematch
};

// - Normal Pool
static const enum Species sSidneyViableFamilies[] =
{
    SPECIES_SEEDOT,         // 1
    SPECIES_MEOWTH_ALOLA,   // 2
    SPECIES_SKORUPI,        // 3
    SPECIES_STUNKY,         // 4
    SPECIES_VULLABY,        // 5
    SPECIES_MORPEKO,        // 6
    SPECIES_IMPIDIMP,       // 7
    SPECIES_MASCHIFF,       // 8
    SPECIES_PANCHAM,        // 9
    SPECIES_CACNEA,         // 10
    SPECIES_PURRLOIN,       // 11
    SPECIES_RATTATA_ALOLA,  // 12
    SPECIES_SABLEYE,        // 13
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gSidneyBossPool =
{
    .encounters = sSidneyEncounters,
    .encounterCount = 2,
    .viableFamilies = sSidneyViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_ABSOL,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_BITE, MOVE_SLASH, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SLASH, MOVE_PSYCHO_CUT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH, MOVE_PLAY_ROUGH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH, MOVE_CLOSE_COMBAT, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_EEVEE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_QUICK_ATTACK, MOVE_SAND_ATTACK, MOVE_BABY_DOLL_EYES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_MOONLIGHT, MOVE_CONFUSE_RAY, MOVE_TOXIC},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_TOXIC, MOVE_MOONLIGHT, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_WISH, MOVE_PROTECT, MOVE_TOXIC},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DEINO,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_BITE, MOVE_DRAGON_BREATH, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_DRAGON_PULSE, MOVE_WORK_UP, MOVE_ROAR},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DARK_PULSE, MOVE_DRACO_METEOR, MOVE_FLAMETHROWER, MOVE_U_TURN},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DARK_PULSE, MOVE_DRACO_METEOR, MOVE_FLASH_CANNON, MOVE_FLAMETHROWER},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_QWILFISH_HISUI,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_BITE, MOVE_TACKLE, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BARB_BARRAGE, MOVE_BITE, MOVE_TOXIC_SPIKES, MOVE_AQUA_JET},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BARB_BARRAGE, MOVE_CRUNCH, MOVE_LIQUIDATION, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GUNK_SHOT, MOVE_CRUNCH, MOVE_LIQUIDATION, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_PAWNIARD,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_METAL_CLAW, MOVE_FURY_CUTTER, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SLASH, MOVE_IRON_HEAD, MOVE_LOW_SWEEP, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_KOWTOW_CLEAVE, MOVE_IRON_HEAD, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_KOWTOW_CLEAVE, MOVE_SUCKER_PUNCH, MOVE_IRON_HEAD, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ZORUA,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_KNOCK_OFF, MOVE_FAKE_TEARS, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_DAZE, MOVE_EXTRASENSORY, MOVE_U_TURN, MOVE_NASTY_PLOT},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DARK_PULSE, MOVE_FLAMETHROWER, MOVE_SLUDGE_BOMB, MOVE_NASTY_PLOT},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_DARK_PULSE, MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SANDILE,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_SAND_TOMB, MOVE_MUD_SLAP, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_BULLDOZE, MOVE_ROCK_TOMB, MOVE_HONE_CLAWS},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_STONE_EDGE, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_KNOCK_OFF, MOVE_CLOSE_COMBAT, MOVE_STONE_EDGE},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MURKROW,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_ASTONISH, MOVE_WING_ATTACK, MOVE_HAZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WING_ATTACK, MOVE_SUCKER_PUNCH, MOVE_NIGHT_SHADE, MOVE_ROOST},
                .heldItem = ITEM_SHARP_BEAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_SUCKER_PUNCH, MOVE_NIGHT_SLASH, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRAVE_BIRD, MOVE_SUCKER_PUNCH, MOVE_SUPERPOWER, MOVE_HEAT_WAVE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - ELITE FOUR: PHOEBE

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sPhoebeEncounters[] = {
    {49, 51}, // first league
    {49, 51}, // rematch
};

// - Normal Pool
static const enum Species sPhoebeViableFamilies[] =
{
    SPECIES_SHUPPET,          // 1
    SPECIES_GOLETT,           // 2
    SPECIES_PHANTUMP,         // 3
    SPECIES_SANDYGAST,        // 4
    SPECIES_GREAVARD,         // 5
    SPECIES_DRIFLOON,         // 6
    SPECIES_YAMASK,           // 7
    SPECIES_PUMPKABOO_SUPER,  // 8
    SPECIES_SABLEYE,          // 9
    SPECIES_ZORUA_HISUI,      // 10
    SPECIES_LITWICK,          // 11
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gPhoebeBossPool =
{
    .encounters = sPhoebeEncounters,
    .encounterCount = 2,
    .viableFamilies = sPhoebeViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_DUSKULL,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_SHADOW_SNEAK, MOVE_DISABLE, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_WILL_O_WISP, MOVE_SHADOW_SNEAK, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_SHADOW_SNEAK, MOVE_EARTHQUAKE, MOVE_WILL_O_WISP},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_SHADOW_SNEAK, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SPIRITOMB,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_SHADOW_SNEAK, MOVE_CONFUSE_RAY, MOVE_SPITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_SUCKER_PUNCH, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOUL_PLAY, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CALM_MIND, MOVE_DARK_PULSE, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MIMIKYU,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_SHADOW_SNEAK, MOVE_COPYCAT, MOVE_BABY_DOLL_EYES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_PLAY_ROUGH, MOVE_HONE_CLAWS},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_PLAY_ROUGH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MISDREAVUS,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_PSYBEAM, MOVE_CONFUSE_RAY, MOVE_GROWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEX, MOVE_MYSTICAL_FIRE, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE, MOVE_NASTY_PLOT},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_SHADOW_BALL, MOVE_DAZZLING_GLEAM, MOVE_MYSTICAL_FIRE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_GIMMIGHOUL,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_TACKLE, MOVE_NIGHT_SHADE, MOVE_CONFUSE_RAY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_POWER_GEM, MOVE_THUNDER_WAVE, MOVE_RECOVER},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MAKE_IT_RAIN, MOVE_SHADOW_BALL, MOVE_RECOVER, MOVE_NASTY_PLOT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_MAKE_IT_RAIN, MOVE_SHADOW_BALL, MOVE_RECOVER},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CORSOLA_GALAR,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ASTONISH, MOVE_DISABLE, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_WILL_O_WISP, MOVE_STRENGTH_SAP, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_WILL_O_WISP, MOVE_STRENGTH_SAP, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NIGHT_SHADE, MOVE_WILL_O_WISP, MOVE_STRENGTH_SAP, MOVE_HAZE},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DHELMISE,
            .bands = {
            {
                .moves = {MOVE_ABSORB, MOVE_ASTONISH, MOVE_RAPID_SPIN, MOVE_GROWTH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGA_DRAIN, MOVE_SHADOW_CLAW, MOVE_ANCHOR_SHOT, MOVE_RAPID_SPIN},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_POWER_WHIP, MOVE_ANCHOR_SHOT, MOVE_RAPID_SPIN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POLTERGEIST, MOVE_POWER_WHIP, MOVE_ANCHOR_SHOT, MOVE_EARTHQUAKE},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SINISTEA,
            .bands = {
            {
                .moves = {MOVE_ASTONISH, MOVE_MEGA_DRAIN, MOVE_AROMATIC_MIST, MOVE_WITHDRAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHADOW_BALL, MOVE_GIGA_DRAIN, MOVE_WILL_O_WISP, MOVE_STRENGTH_SAP},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_SHADOW_BALL, MOVE_GIGA_DRAIN, MOVE_STORED_POWER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_SHADOW_BALL, MOVE_GIGA_DRAIN, MOVE_STORED_POWER},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - ELITE FOUR: GLACIA

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sGlaciaEncounters[] = {
    {51, 53}, // first league
    {51, 53}, // rematch
};

// - Normal Pool
static const enum Species sGlaciaViableFamilies[] =
{
    SPECIES_SANDSHREW_ALOLA,  // 1
    SPECIES_SNOVER,           // 2
    SPECIES_AMAURA,           // 3
    SPECIES_SNOM,             // 4
    SPECIES_SWINUB,           // 5
    SPECIES_SNORUNT,          // 6
    SPECIES_VANILLITE,        // 7
    SPECIES_EISCUE,           // 8
    SPECIES_ARCTOZOLT,        // 9
    SPECIES_BERGMITE,         // 10
    SPECIES_JYNX,             // 11
    SPECIES_ROTOM_FROST,      // 12
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gGlaciaBossPool =
{
    .encounters = sGlaciaEncounters,
    .encounterCount = 2,
    .viableFamilies = sGlaciaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_SPHEAL,
            .bands = {
            {
                .moves = {MOVE_POWDER_SNOW, MOVE_WATER_GUN, MOVE_DEFENSE_CURL, MOVE_ROLLOUT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AURORA_BEAM, MOVE_BRINE, MOVE_ENCORE, MOVE_SNOWSCAPE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_BEAM, MOVE_SURF, MOVE_YAWN, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_BEAM, MOVE_SURF, MOVE_ENCORE, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_EEVEE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_QUICK_ATTACK, MOVE_SAND_ATTACK, MOVE_BABY_DOLL_EYES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICY_WIND, MOVE_FREEZE_DRY, MOVE_SHADOW_BALL, MOVE_SNOWSCAPE},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLACEON,
            },
            {
                .moves = {MOVE_BLIZZARD, MOVE_FREEZE_DRY, MOVE_SHADOW_BALL, MOVE_CALM_MIND},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLACEON,
            },
            {
                .moves = {MOVE_BLIZZARD, MOVE_FREEZE_DRY, MOVE_SHADOW_BALL, MOVE_WATER_PULSE},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLACEON,
            }
            },
        },
        {
            .family = SPECIES_BERGMITE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POWDER_SNOW, MOVE_RAPID_SPIN, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AVALANCHE, MOVE_BITE, MOVE_RAPID_SPIN, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AVALANCHE, MOVE_BODY_PRESS, MOVE_RAPID_SPIN, MOVE_RECOVER},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_AVALANCHE, MOVE_RECOVER},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CRYOGONAL,
            .bands = {
            {
                .moves = {MOVE_ICE_SHARD, MOVE_RAPID_SPIN, MOVE_BIND, MOVE_MIST},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FREEZE_DRY, MOVE_RAPID_SPIN, MOVE_RECOVER, MOVE_REFLECT},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FREEZE_DRY, MOVE_FLASH_CANNON, MOVE_RAPID_SPIN, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FREEZE_DRY, MOVE_FLASH_CANNON, MOVE_RAPID_SPIN, MOVE_RECOVER},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CETODDLE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_POWDER_SNOW, MOVE_ICE_SHARD, MOVE_DEFENSE_CURL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_SPINNER, MOVE_BODY_SLAM, MOVE_ICE_SHARD, MOVE_SNOWSCAPE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_SPINNER, MOVE_EARTHQUAKE, MOVE_LIQUIDATION, MOVE_ICE_SHARD},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BELLY_DRUM, MOVE_ICE_SPINNER, MOVE_EARTHQUAKE, MOVE_ICE_SHARD},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CUBCHOO,
            .bands = {
            {
                .moves = {MOVE_POWDER_SNOW, MOVE_FURY_SWIPES, MOVE_ENDURE, MOVE_GROWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_AQUA_JET, MOVE_PLAY_ROUGH, MOVE_SNOWSCAPE},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_CRASH, MOVE_CLOSE_COMBAT, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_ICICLE_CRASH, MOVE_EARTHQUAKE, MOVE_AQUA_JET},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SNEASEL,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_QUICK_ATTACK, MOVE_ICE_SHARD, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICE_SHARD, MOVE_ICE_PUNCH, MOVE_THROAT_CHOP, MOVE_HONE_CLAWS},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_TRIPLE_AXEL, MOVE_KNOCK_OFF, MOVE_ICE_SHARD, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_TRIPLE_AXEL, MOVE_KNOCK_OFF, MOVE_ICE_SHARD},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ARCTOVISH,
            .bands = {
            {
                .moves = {MOVE_POWDER_SNOW, MOVE_WATER_GUN, MOVE_TACKLE, MOVE_PROTECT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AURORA_BEAM, MOVE_WATER_PULSE, MOVE_FREEZE_DRY, MOVE_BITE},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FISHIOUS_REND, MOVE_ICICLE_CRASH, MOVE_FREEZE_DRY, MOVE_PSYCHIC_FANGS},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FISHIOUS_REND, MOVE_ICICLE_CRASH, MOVE_FREEZE_DRY, MOVE_CRUNCH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - ELITE FOUR: DRAKE

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sDrakeEncounters[] = {
    {53, 53}, // first league
    {53, 53}, // rematch
};

// - Normal Pool
static const enum Species sDrakeViableFamilies[] =
{
    SPECIES_MAGIKARP,  // 1
    SPECIES_DRAMPA,    // 2
    SPECIES_APPLIN,    // 3
    SPECIES_SKRELP,    // 4
    SPECIES_TYRUNT,    // 5
    SPECIES_NOIBAT,    // 6
    SPECIES_JANGMO_O,  // 7
    SPECIES_CYCLIZAR,  // 8
    SPECIES_DRATINI,   // 9
    SPECIES_TRAPINCH,  // 10
    SPECIES_AXEW,      // 11
    SPECIES_SWABLU,    // 12
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gDrakeBossPool =
{
    .encounters = sDrakeEncounters,
    .encounterCount = 2,
    .viableFamilies = sDrakeViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_BAGON,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_BITE, MOVE_HEADBUTT, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_CRUNCH, MOVE_AERIAL_ACE, MOVE_PROTECT},
                .heldItem = ITEM_DRAGON_FANG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_DRAGON_CLAW, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_OUTRAGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_GOOMY,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_ABSORB, MOVE_DRAGON_BREATH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_PULSE, MOVE_MUDDY_WATER, MOVE_ACID_SPRAY, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRACO_METEOR, MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_MUDDY_WATER},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRACO_METEOR, MOVE_FLAMETHROWER, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DREEPY,
            .bands = {
            {
                .moves = {MOVE_QUICK_ATTACK, MOVE_ASTONISH, MOVE_BITE, MOVE_INFESTATION},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_BREATH, MOVE_HEX, MOVE_QUICK_ATTACK, MOVE_WILL_O_WISP},
                .heldItem = ITEM_SPELL_TAG,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DARTS, MOVE_PHANTOM_FORCE, MOVE_U_TURN, MOVE_FLAMETHROWER},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRACO_METEOR, MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DRATINI,
            .bands = {
            {
                .moves = {MOVE_WRAP, MOVE_TWISTER, MOVE_AQUA_JET, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_TAIL, MOVE_AQUA_JET, MOVE_WING_ATTACK, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_EXTREME_SPEED},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_EXTREME_SPEED, MOVE_EARTHQUAKE, MOVE_FIRE_PUNCH},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_GIBLE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SAND_TOMB, MOVE_DRAGON_BREATH, MOVE_SAND_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_BULLDOZE, MOVE_ROCK_TOMB, MOVE_SANDSTORM},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_SCALE_SHOT, MOVE_EARTHQUAKE, MOVE_FIRE_FANG},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DRUDDIGON,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_BITE, MOVE_HONE_CLAWS, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_CRUNCH, MOVE_THUNDER_PUNCH, MOVE_GLARE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_SUCKER_PUNCH, MOVE_GLARE},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_GLARE, MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_FRIGIBAX,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_DRAGON_TAIL, MOVE_ICY_WIND, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_CLAW, MOVE_ICICLE_SPEAR, MOVE_ICE_SHARD, MOVE_BITE},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_GLAIVE_RUSH, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_ICICLE_SPEAR, MOVE_GLAIVE_RUSH, MOVE_EARTHQUAKE},
                .heldItem = ITEM_LOADED_DICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CHARMANDER,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_EMBER, MOVE_DRAGON_BREATH, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_AIR_CUTTER, MOVE_DRAGON_BREATH, MOVE_WILL_O_WISP},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_FOCUS_BLAST},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_BLAST, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - CHAMPION: WALLACE

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sWallaceEncounters[] = {
    {56, 58}, // first league
    {56, 58}, // rematch
};

// - Normal Pool
static const enum Species sWallaceViableFamilies[] =
{
    SPECIES_SHELLDER,   // 1
    SPECIES_STARYU,     // 2
    SPECIES_WAILMER,    // 3
    SPECIES_BARBOACH,   // 4
    SPECIES_SHELLOS,    // 5
    SPECIES_CLAUNCHER,  // 6
    SPECIES_CHEWTLE,    // 7
    SPECIES_KABUTO,     // 8
    SPECIES_WOOPER,     // 9
    SPECIES_BIDOOF,     // 10
    SPECIES_KRABBY,     // 11
    SPECIES_PYUKUMUKU,  // 12
    SPECIES_SQUIRTLE,   // 13
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gWallaceBossPool =
{
    .encounters = sWallaceEncounters,
    .encounterCount = 2,
    .viableFamilies = sWallaceViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_FEEBAS,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_PULSE, MOVE_WRAP, MOVE_HYPNOSIS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_HAZE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_HAZE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RECOVER, MOVE_HAZE},
                .heldItem = ITEM_FLAME_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DONDOZO,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_SUPERSONIC, MOVE_TICKLE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_BODY_PRESS, MOVE_YAWN, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_EARTHQUAKE, MOVE_YAWN, MOVE_CURSE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CURSE, MOVE_WAVE_CRASH, MOVE_BODY_PRESS, MOVE_REST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CRAMORANT,
            .bands = {
            {
                .moves = {MOVE_PECK, MOVE_WATER_GUN, MOVE_STOCKPILE, MOVE_SWALLOW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_DIVE, MOVE_AIR_SLASH, MOVE_ROOST},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_HURRICANE, MOVE_ICE_BEAM, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_HURRICANE, MOVE_ICE_BEAM, MOVE_ROOST},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_EEVEE,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_QUICK_ATTACK, MOVE_SAND_ATTACK, MOVE_BABY_DOLL_EYES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_AURORA_BEAM, MOVE_WISH, MOVE_PROTECT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VAPOREON,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_WISH, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VAPOREON,
            },
            {
                .moves = {MOVE_SCALD, MOVE_FLIP_TURN, MOVE_WISH, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_VAPOREON,
            }
            },
        },
        {
            .family = SPECIES_MAGIKARP,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_FLAIL, MOVE_SPLASH, MOVE_BOUNCE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_DRAGON_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAGON_DANCE, MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_BASCULIN_WHITE_STRIPED,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_AQUA_JET, MOVE_BITE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_AQUA_JET, MOVE_CRUNCH, MOVE_BITE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BASCULEGION,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_PHANTOM_FORCE, MOVE_AQUA_JET, MOVE_PSYCHIC_FANGS},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BASCULEGION,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_LAST_RESPECTS, MOVE_AQUA_JET, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_BASCULEGION,
            }
            },
        },
        {
            .family = SPECIES_SOBBLE,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_WATER_GUN, MOVE_U_TURN, MOVE_BIND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SNIPE_SHOT, MOVE_AIR_SLASH, MOVE_U_TURN, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SNIPE_SHOT, MOVE_ICE_BEAM, MOVE_AIR_SLASH, MOVE_FOCUS_ENERGY},
                .heldItem = ITEM_SCOPE_LENS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_DARK_PULSE, MOVE_U_TURN},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MAREANIE,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_PECK, MOVE_BITE, MOVE_PIN_MISSILE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_TOXIC_SPIKES, MOVE_BANEFUL_BUNKER, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_TOXIC, MOVE_HAZE, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_TOXIC, MOVE_HAZE, MOVE_RECOVER},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - RIVAL: BRENDAN / MAY (3 starters)

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sRivalEncounters[] = {
    {4, 5},   // Route 103
    {13, 15}, // Rustboro
    {18, 20}, // Route 110
    {29, 31}, // Route 119
    {31, 34}, // Lilycove
};

// - Normal Pool
static const enum Species sRivalViableFamilies[] =
{
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gRivalBossPool =
{
    .encounters = sRivalEncounters,
    .encounterCount = 5,
    .viableFamilies = sRivalViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_TREECKO,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_LEAFAGE, MOVE_QUICK_ATTACK, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LEAF_BLADE, MOVE_AERIAL_ACE, MOVE_X_SCISSOR, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_MIRACLE_SEED,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ENERGY_BALL, MOVE_DRAGON_PULSE, MOVE_FOCUS_BLAST, MOVE_GIGA_DRAIN},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LEAF_STORM, MOVE_DRAGON_PULSE, MOVE_FOCUS_BLAST, MOVE_GIGA_DRAIN},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TORCHIC,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_EMBER, MOVE_DOUBLE_KICK, MOVE_QUICK_ATTACK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_DOUBLE_KICK, MOVE_AERIAL_ACE, MOVE_PROTECT},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_THUNDER_PUNCH, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_MUDKIP,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_MUD_SLAP, MOVE_ROCK_SMASH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_BULLDOZE, MOVE_ICE_PUNCH, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - RIVAL: WALLY

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sWallyEncounters[] = {
    {16, 16}, // Mauville
    {43, 45}, // Victory Road
    {44, 48}, // Victory Road rematch
};

// - Normal Pool
static const enum Species sWallyViableFamilies[] =
{
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gWallyBossPool =
{
    .encounters = sWallyEncounters,
    .encounterCount = 3,
    .viableFamilies = sWallyViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_RALTS,
            .bands = {
            {
                .moves = {MOVE_CONFUSION, MOVE_DISARMING_VOICE, MOVE_DRAINING_KISS, MOVE_LIFE_DEW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYSHOCK, MOVE_DRAINING_KISS, MOVE_MYSTICAL_FIRE, MOVE_CALM_MIND},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_MYSTICAL_FIRE, MOVE_CALM_MIND},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_MOONBLAST, MOVE_PSYCHIC, MOVE_MYSTICAL_FIRE, MOVE_SHADOW_BALL},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - TEAM AQUA: ARCHIE

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sArchieEncounters[] = {
    {41, 43}, // Archie
};

// - Normal Pool
static const enum Species sArchieViableFamilies[] =
{
    SPECIES_POOCHYENA,        // 1
    SPECIES_INKAY,            // 2
    SPECIES_ZIGZAGOON_GALAR,  // 3
    SPECIES_MASCHIFF,         // 4
    SPECIES_DEWPIDER,         // 5
    SPECIES_WIGLETT,          // 6
    SPECIES_MANTINE,          // 7
    SPECIES_BINACLE,          // 8
    SPECIES_CHEWTLE,          // 9
    SPECIES_RELICANTH,        // 10
    SPECIES_MAREANIE,         // 11
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gArchieBossPool =
{
    .encounters = sArchieEncounters,
    .encounterCount = 1,
    .viableFamilies = sArchieViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_CARVANHA,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_AQUA_JET, MOVE_POISON_FANG, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_LIQUIDATION, MOVE_ICE_FANG, MOVE_PROTECT},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_CLOSE_COMBAT, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CORPHISH,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_KNOCK_OFF, MOVE_VICE_GRIP, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_POLIWAG,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_MUD_SHOT, MOVE_HYPNOSIS, MOVE_POUND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_BRICK_BREAK, MOVE_ICE_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_DRAIN_PUNCH, MOVE_ICE_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_DRAIN_PUNCH, MOVE_ICE_PUNCH, MOVE_EARTHQUAKE},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TAUROS_PALDEA_AQUA,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_AQUA_JET, MOVE_DOUBLE_KICK, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAGING_BULL, MOVE_AQUA_JET, MOVE_CLOSE_COMBAT, MOVE_TRAILBLAZE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAGING_BULL, MOVE_CLOSE_COMBAT, MOVE_EARTHQUAKE, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_CLOSE_COMBAT, MOVE_RAGING_BULL, MOVE_EARTHQUAKE},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CLOBBOPUS,
            .bands = {
            {
                .moves = {MOVE_ROCK_SMASH, MOVE_BIND, MOVE_DETECT, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRICK_BREAK, MOVE_LIQUIDATION, MOVE_OCTOLOCK, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_OCTOLOCK, MOVE_DRAIN_PUNCH, MOVE_LIQUIDATION, MOVE_PROTECT},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_OSHAWOTT,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_RAZOR_SHELL, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_RAZOR_SHELL, MOVE_AQUA_JET, MOVE_AERIAL_ACE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_SACRED_SWORD, MOVE_KNOCK_OFF, MOVE_AQUA_JET},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_LIQUIDATION, MOVE_SACRED_SWORD, MOVE_AQUA_JET},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_BUIZEL,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_QUICK_ATTACK, MOVE_AQUA_JET, MOVE_GROWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_AQUA_JET, MOVE_CRUNCH, MOVE_ICE_FANG},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_ICE_SPINNER, MOVE_CRUNCH, MOVE_AQUA_JET},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_AQUA_JET, MOVE_ICE_SPINNER, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_FROAKIE,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_WATER_GUN, MOVE_QUICK_ATTACK, MOVE_SMOKESCREEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_SHURIKEN, MOVE_DARK_PULSE, MOVE_ICE_BEAM, MOVE_U_TURN},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_DARK_PULSE, MOVE_ICE_BEAM, MOVE_U_TURN},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_DARK_PULSE, MOVE_ICE_BEAM, MOVE_GUNK_SHOT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - TEAM MAGMA: MAXIE

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sMaxieEncounters[] = {
    {24, 25}, // Mt. Chimney
    {37, 39}, // Magma Hideout
    {42, 44}, // Mossdeep
};

// - Normal Pool
static const enum Species sMaxieViableFamilies[] =
{
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gMaxieBossPool =
{
    .encounters = sMaxieEncounters,
    .encounterCount = 3,
    .viableFamilies = sMaxieViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_NUMEL,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_MUD_SLAP, MOVE_TACKLE, MOVE_YAWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_YAWN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_YAWN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ERUPTION, MOVE_EARTH_POWER, MOVE_FIRE_BLAST, MOVE_FLASH_CANNON},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_GROWLITHE,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_BITE, MOVE_FLAME_WHEEL, MOVE_ROAR},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_CRUNCH, MOVE_WILL_O_WISP},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_MORNING_SUN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_CLOSE_COMBAT, MOVE_MORNING_SUN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_GROWLITHE_HISUI,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_ROCK_THROW, MOVE_BITE, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_ROCK_SLIDE, MOVE_EXTREME_SPEED, MOVE_CRUNCH},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_HEAD_SMASH, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_HEAD_SMASH, MOVE_EXTREME_SPEED, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SIZZLIPEDE,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_BITE, MOVE_BUG_BITE, MOVE_WRAP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_LASH, MOVE_LEECH_LIFE, MOVE_KNOCK_OFF, MOVE_COIL},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRE_LASH, MOVE_LEECH_LIFE, MOVE_KNOCK_OFF, MOVE_COIL},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_COIL, MOVE_FIRE_LASH, MOVE_LEECH_LIFE, MOVE_POWER_WHIP},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_ROLYCOLY,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SMACK_DOWN, MOVE_RAPID_SPIN, MOVE_INCINERATE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_POWER_GEM, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_POWER_GEM, MOVE_SPIKES, MOVE_RAPID_SPIN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WILL_O_WISP, MOVE_POWER_GEM, MOVE_SPIKES, MOVE_RAPID_SPIN},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_HIPPOPOTAS,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_BITE, MOVE_YAWN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_YAWN, MOVE_STEALTH_ROCK, MOVE_SLACK_OFF},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_WHIRLWIND, MOVE_STEALTH_ROCK, MOVE_SLACK_OFF},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK, MOVE_WHIRLWIND, MOVE_SLACK_OFF},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SLUGMA,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_SMOG, MOVE_ROCK_THROW, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_POWER_GEM, MOVE_YAWN, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_FLAMETHROWER, MOVE_POWER_GEM, MOVE_EARTH_POWER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_FIRE_BLAST, MOVE_POWER_GEM, MOVE_EARTH_POWER},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_FENNEKIN,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_EMBER, MOVE_PSYBEAM, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_PSYSHOCK, MOVE_WILL_O_WISP, MOVE_CALM_MIND},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_PSYSHOCK, MOVE_DAZZLING_GLEAM, MOVE_NASTY_PLOT},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_FIRE_BLAST, MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - TEAM AQUA: MATT

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sMattEncounters[] = {
    {34, 34}, // Matt
};

// - Normal Pool
static const enum Species sMattViableFamilies[] =
{
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gMattBossPool =
{
    .encounters = sMattEncounters,
    .encounterCount = 1,
    .viableFamilies = sMattViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_CARVANHA,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_AQUA_JET, MOVE_POISON_FANG, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_AQUA_JET},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_PSYCHIC_FANGS, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_PSYCHIC_FANGS, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_WAILMER,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_ROLLOUT, MOVE_ASTONISH, MOVE_GROWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_BRINE, MOVE_BODY_SLAM, MOVE_REST},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_SPOUT, MOVE_SURF, MOVE_ICE_BEAM, MOVE_EARTHQUAKE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_SPOUT, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_SELF_DESTRUCT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CLAUNCHER,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_VICE_GRIP, MOVE_SMACK_DOWN, MOVE_AQUA_JET},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_AURA_SPHERE, MOVE_DARK_PULSE, MOVE_U_TURN},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_AURA_SPHERE, MOVE_DARK_PULSE, MOVE_DRAGON_PULSE},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_AURA_SPHERE, MOVE_DARK_PULSE, MOVE_DRAGON_PULSE},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_KRABBY,
            .bands = {
            {
                .moves = {MOVE_VICE_GRIP, MOVE_WATER_GUN, MOVE_MUD_SHOT, MOVE_HARDEN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_METAL_CLAW, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_SUPERPOWER, MOVE_AGILITY},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_KNOCK_OFF, MOVE_SUPERPOWER, MOVE_AGILITY},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_WIMPOD,
            .bands = {
            {
                .moves = {MOVE_STRUGGLE_BUG, MOVE_AQUA_JET, MOVE_SAND_ATTACK, MOVE_DEFENSE_CURL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_RAZOR_SHELL, MOVE_AQUA_JET, MOVE_BUG_BITE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_LIQUIDATION, MOVE_LEECH_LIFE, MOVE_AQUA_JET},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_LIQUIDATION, MOVE_LEECH_LIFE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_FRILLISH,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_ABSORB, MOVE_NIGHT_SHADE, MOVE_POISON_STING},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HEX, MOVE_WILL_O_WISP, MOVE_RECOVER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_HEX, MOVE_WILL_O_WISP, MOVE_RECOVER},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_RECOVER},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_BRUXISH,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_ASTONISH, MOVE_BITE, MOVE_DISABLE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_PSYCHIC_FANGS, MOVE_CRUNCH, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_PSYCHIC_FANGS, MOVE_CRUNCH, MOVE_AQUA_JET},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WAVE_CRASH, MOVE_PSYCHIC_FANGS, MOVE_CRUNCH, MOVE_FLIP_TURN},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_QUAXLY,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_WATER_GUN, MOVE_WING_ATTACK, MOVE_WORK_UP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_JET, MOVE_LOW_SWEEP, MOVE_AERIAL_ACE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_STEP, MOVE_CLOSE_COMBAT, MOVE_BRAVE_BIRD, MOVE_ICE_SPINNER},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_AQUA_STEP, MOVE_CLOSE_COMBAT, MOVE_ICE_SPINNER, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - TEAM AQUA: SHELLY

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sShellyEncounters[] = {
    {28, 28}, // Weather Institute
    {37, 37}, // Seafloor Cavern
};

// - Normal Pool
static const enum Species sShellyViableFamilies[] =
{
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gShellyBossPool =
{
    .encounters = sShellyEncounters,
    .encounterCount = 2,
    .viableFamilies = sShellyViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_CARVANHA,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_AQUA_JET, MOVE_POISON_FANG, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_DARK_PULSE, MOVE_ICE_FANG, MOVE_PROTECT},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_DARK_PULSE, MOVE_ICE_BEAM, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HYDRO_PUMP, MOVE_DARK_PULSE, MOVE_ICE_BEAM, MOVE_PROTECT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CLOBBOPUS,
            .bands = {
            {
                .moves = {MOVE_ROCK_SMASH, MOVE_BIND, MOVE_DETECT, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BRICK_BREAK, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_BULK_UP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_DRAIN_PUNCH, MOVE_CLOSE_COMBAT, MOVE_ICE_PUNCH, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TENTACOOL,
            .bands = {
            {
                .moves = {MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_ACID, MOVE_SUPERSONIC},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ACID_SPRAY, MOVE_TOXIC_SPIKES, MOVE_RAPID_SPIN},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_SLUDGE_BOMB, MOVE_TOXIC_SPIKES, MOVE_RAPID_SPIN},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_TOXIC_SPIKES},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SHELLDER,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_WATER_GUN, MOVE_ICICLE_SPEAR, MOVE_WITHDRAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ICICLE_SPEAR, MOVE_RAZOR_SHELL, MOVE_ICE_SHARD, MOVE_PROTECT},
                .heldItem = ITEM_NEVER_MELT_ICE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_ICE_SHARD},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_LIQUIDATION},
                .heldItem = ITEM_KINGS_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_REMORAID,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_AURORA_BEAM, MOVE_LOCK_ON, MOVE_HELPING_HAND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_AURORA_BEAM, MOVE_ENERGY_BALL, MOVE_ACID_SPRAY},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_SPOUT, MOVE_ICE_BEAM, MOVE_FLAMETHROWER, MOVE_ENERGY_BALL},
                .heldItem = ITEM_WISE_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_SPOUT, MOVE_ICE_BEAM, MOVE_FIRE_BLAST, MOVE_ENERGY_BALL},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TOTODILE,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_WATER_GUN, MOVE_BITE, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_AQUA_JET},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_LIQUIDATION, MOVE_CRUNCH, MOVE_AQUA_JET},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_LIQUIDATION, MOVE_ICE_PUNCH, MOVE_AQUA_JET},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CLAMPERL,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_WHIRLPOOL, MOVE_CONFUSION, MOVE_IRON_DEFENSE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_ICE_BEAM, MOVE_DRAINING_KISS, MOVE_RAIN_DANCE},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_SURF, MOVE_ICE_BEAM, MOVE_PSYCHIC},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHELL_SMASH, MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_SHADOW_BALL},
                .heldItem = ITEM_WHITE_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_POLIWAG,
            .bands = {
            {
                .moves = {MOVE_WATER_GUN, MOVE_MUD_SHOT, MOVE_HYPNOSIS, MOVE_POUND},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ICY_WIND, MOVE_HYPNOSIS, MOVE_ENCORE},
                .heldItem = ITEM_DAMP_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WEATHER_BALL, MOVE_ICE_BEAM, MOVE_EARTH_POWER, MOVE_ENCORE},
                .heldItem = ITEM_DAMP_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SCALD, MOVE_ICE_BEAM, MOVE_ENCORE, MOVE_REST},
                .heldItem = ITEM_DAMP_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - TEAM MAGMA: TABITHA

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sTabithaEncounters[] = {
    {20, 22}, // Mt. Chimney
    {26, 33}, // Magma Hideout
    {36, 40}, // Mossdeep
};

// - Normal Pool
static const enum Species sTabithaViableFamilies[] =
{
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gTabithaBossPool =
{
    .encounters = sTabithaEncounters,
    .encounterCount = 3,
    .viableFamilies = sTabithaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_ROLYCOLY,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_SMACK_DOWN, MOVE_INCINERATE, MOVE_RAPID_SPIN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_CHARGE, MOVE_ROCK_SLIDE, MOVE_RAPID_SPIN, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_HARD_STONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_METEOR_BEAM, MOVE_FLAMETHROWER, MOVE_EARTH_POWER, MOVE_RAPID_SPIN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_METEOR_BEAM, MOVE_FIRE_BLAST, MOVE_EARTH_POWER, MOVE_RAPID_SPIN},
                .heldItem = ITEM_POWER_HERB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_GROWLITHE,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_BITE, MOVE_FLAME_WHEEL, MOVE_ROAR},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_CRUNCH, MOVE_WILD_CHARGE},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_CLOSE_COMBAT, MOVE_WILD_CHARGE},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SCORBUNNY,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_QUICK_ATTACK, MOVE_EMBER, MOVE_DOUBLE_KICK},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PYRO_BALL, MOVE_DOUBLE_KICK, MOVE_U_TURN, MOVE_ACROBATICS},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PYRO_BALL, MOVE_HIGH_JUMP_KICK, MOVE_U_TURN, MOVE_SUCKER_PUNCH},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PYRO_BALL, MOVE_HIGH_JUMP_KICK, MOVE_U_TURN, MOVE_GUNK_SHOT},
                .heldItem = ITEM_HEAVY_DUTY_BOOTS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CHIMCHAR,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_EMBER, MOVE_MACH_PUNCH, MOVE_FAKE_OUT},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAME_WHEEL, MOVE_MACH_PUNCH, MOVE_CLOSE_COMBAT, MOVE_U_TURN},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_MACH_PUNCH, MOVE_U_TURN},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_FLARE_BLITZ, MOVE_CLOSE_COMBAT, MOVE_MACH_PUNCH},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_HOUNDOUR,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_BITE, MOVE_SMOG, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_DARK_PULSE, MOVE_SNARL, MOVE_NASTY_PLOT},
                .heldItem = ITEM_BLACK_GLASSES,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_FLAMETHROWER, MOVE_DARK_PULSE, MOVE_SLUDGE_BOMB},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_FIRE_BLAST, MOVE_DARK_PULSE, MOVE_SLUDGE_BOMB},
                .heldItem = ITEM_LIFE_ORB,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SALANDIT,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_EMBER, MOVE_SMOG, MOVE_POISON_GAS},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_SLUDGE_BOMB, MOVE_TOXIC, MOVE_FAKE_OUT},
                .heldItem = ITEM_BLACK_SLUDGE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_FLAMETHROWER, MOVE_SLUDGE_WAVE, MOVE_TOXIC},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NASTY_PLOT, MOVE_FIRE_BLAST, MOVE_SLUDGE_WAVE, MOVE_DRAGON_PULSE},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TORKOAL,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_SMOG, MOVE_RAPID_SPIN, MOVE_WITHDRAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_LAVA_PLUME, MOVE_BODY_PRESS, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_LAVA_PLUME, MOVE_RAPID_SPIN},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_DEFENSE, MOVE_BODY_PRESS, MOVE_LAVA_PLUME, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_VULPIX,
            .bands = {
            {
                .moves = {MOVE_EMBER, MOVE_QUICK_ATTACK, MOVE_WILL_O_WISP, MOVE_TAIL_WHIP},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_HEX, MOVE_WILL_O_WISP, MOVE_ENERGY_BALL},
                .heldItem = ITEM_CHARCOAL,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLAMETHROWER, MOVE_SOLAR_BEAM, MOVE_SCORCHING_SANDS, MOVE_WILL_O_WISP},
                .heldItem = ITEM_HEAT_ROCK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_OVERHEAT, MOVE_WEATHER_BALL, MOVE_SOLAR_BEAM, MOVE_SCORCHING_SANDS},
                .heldItem = ITEM_CHOICE_SPECS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};

// - KKKK - Boss Roster - STEVEN

// - Target Levels - {Normal, Ace}
static const struct BossEncounterLevel sStevenEncounters[] = {
    {76, 78}, // Steven
};

// - Normal Pool
static const enum Species sStevenViableFamilies[] =
{
    SPECIES_MAWILE,         // 1
    SPECIES_FERROSEED,      // 2
    SPECIES_VAROOM,         // 3
    SPECIES_SHIELDON,       // 4
    SPECIES_DIGLETT_ALOLA,  // 5
    SPECIES_PINECO,         // 6
    SPECIES_ARON,           // 7
    SPECIES_KARRABLAST,     // 8
    SPECIES_HONEDGE,        // 9
    SPECIES_ORTHWORM,       // 10
    SPECIES_GOOMY,          // 11
    SPECIES_GLIMMET,        // 12
    SPECIES_CARBINK,        // 13
    SPECIES_STONJOURNER,    // 14
    SPECIES_NONE,
};

// - Ace Pool
const struct BossRosterPool gStevenBossPool =
{
    .encounters = sStevenEncounters,
    .encounterCount = 1,
    .viableFamilies = sStevenViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_BELDUM,
            .bands = {
            {
                .moves = {MOVE_TAKE_DOWN, MOVE_METAL_CLAW, MOVE_CONFUSION, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BULLET_PUNCH, MOVE_ZEN_HEADBUTT, MOVE_IRON_HEAD, MOVE_HAMMER_ARM},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_METEOR_MASH, MOVE_PSYCHIC_FANGS, MOVE_EARTHQUAKE, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_METEOR_MASH, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_BULLET_PUNCH},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_PIPLUP,
            .bands = {
            {
                .moves = {MOVE_POUND, MOVE_WATER_GUN, MOVE_PECK, MOVE_METAL_CLAW},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_WATER_PULSE, MOVE_FLASH_CANNON, MOVE_ICY_WIND, MOVE_ROOST},
                .heldItem = ITEM_MYSTIC_WATER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_FLASH_CANNON, MOVE_ICE_BEAM, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SURF, MOVE_FLASH_CANNON, MOVE_ICE_BEAM, MOVE_ROOST},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DURALUDON,
            .bands = {
            {
                .moves = {MOVE_METAL_CLAW, MOVE_BREAKING_SWIPE, MOVE_THUNDER_WAVE, MOVE_LEER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLASH_CANNON, MOVE_DRAGON_PULSE, MOVE_THUNDERBOLT, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FLASH_CANNON, MOVE_DRACO_METEOR, MOVE_BODY_PRESS, MOVE_THUNDERBOLT},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ELECTRO_SHOT, MOVE_FLASH_CANNON, MOVE_DRACO_METEOR, MOVE_BODY_PRESS},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_KLINK,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_GEAR_GRIND, MOVE_THUNDER_SHOCK, MOVE_CHARGE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GEAR_GRIND, MOVE_WILD_CHARGE, MOVE_SHIFT_GEAR, MOVE_PROTECT},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHIFT_GEAR, MOVE_GEAR_GRIND, MOVE_WILD_CHARGE, MOVE_SUBSTITUTE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SHIFT_GEAR, MOVE_GEAR_GRIND, MOVE_WILD_CHARGE, MOVE_SUBSTITUTE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CUFANT,
            .bands = {
            {
                .moves = {MOVE_TACKLE, MOVE_ROLLOUT, MOVE_ROCK_SMASH, MOVE_GROWL},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_HEAD, MOVE_BULLDOZE, MOVE_ROCK_SLIDE, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_METAL_COAT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_HEAD, MOVE_EARTHQUAKE, MOVE_PLAY_ROUGH, MOVE_POWER_WHIP},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEAVY_SLAM, MOVE_EARTHQUAKE, MOVE_POWER_WHIP, MOVE_KNOCK_OFF},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DRILBUR,
            .bands = {
            {
                .moves = {MOVE_SCRATCH, MOVE_MUD_SLAP, MOVE_METAL_CLAW, MOVE_RAPID_SPIN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_RAPID_SPIN},
                .heldItem = ITEM_SOFT_SAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTHQUAKE, MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_SWORDS_DANCE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_SWORDS_DANCE, MOVE_EARTHQUAKE, MOVE_IRON_HEAD, MOVE_RAPID_SPIN},
                .heldItem = ITEM_FOCUS_SASH,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_DURANT,
            .bands = {
            {
                .moves = {MOVE_FURY_CUTTER, MOVE_METAL_CLAW, MOVE_BITE, MOVE_AGILITY},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_X_SCISSOR, MOVE_IRON_HEAD, MOVE_CRUNCH, MOVE_HONE_CLAWS},
                .heldItem = ITEM_SILVER_POWDER,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_HEAD, MOVE_FIRST_IMPRESSION, MOVE_SUPERPOWER, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_WIDE_LENS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FIRST_IMPRESSION, MOVE_IRON_HEAD, MOVE_SUPERPOWER, MOVE_CRUNCH},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_TINKATINK,
            .bands = {
            {
                .moves = {MOVE_FAIRY_WIND, MOVE_ASTONISH, MOVE_METAL_CLAW, MOVE_BABY_DOLL_EYES},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_PLAY_ROUGH, MOVE_KNOCK_OFF, MOVE_FAKE_OUT, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGATON_HAMMER, MOVE_PLAY_ROUGH, MOVE_KNOCK_OFF, MOVE_THUNDER_WAVE},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_GIGATON_HAMMER, MOVE_PLAY_ROUGH, MOVE_KNOCK_OFF, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_AIR_BALLOON,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - GYM LEADER: BROCK

static const struct BossEncounterLevel sBrockEncounters[] = {
    {12, 15}, // badge battle
};

static const enum Species sBrockViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gBrockBossPool =
{
    .encounters = sBrockEncounters,
    .encounterCount = 1,
    .viableFamilies = sBrockViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_ONIX,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - GYM LEADER: MISTY

static const struct BossEncounterLevel sMistyEncounters[] = {
    {18, 21}, // badge battle
};

static const enum Species sMistyViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gMistyBossPool =
{
    .encounters = sMistyEncounters,
    .encounterCount = 1,
    .viableFamilies = sMistyViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_STARYU,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - GYM LEADER: LT. SURGE

static const struct BossEncounterLevel sLtSurgeEncounters[] = {
    {21, 24}, // badge battle
};

static const enum Species sLtSurgeViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gLtSurgeBossPool =
{
    .encounters = sLtSurgeEncounters,
    .encounterCount = 1,
    .viableFamilies = sLtSurgeViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_PIKACHU,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - GYM LEADER: ERIKA

static const struct BossEncounterLevel sErikaEncounters[] = {
    {24, 27}, // badge battle
};

static const enum Species sErikaViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gErikaBossPool =
{
    .encounters = sErikaEncounters,
    .encounterCount = 1,
    .viableFamilies = sErikaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_VILEPLUME,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - GYM LEADER: KOGA

static const struct BossEncounterLevel sKogaEncounters[] = {
    {30, 33}, // badge battle
};

static const enum Species sKogaViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gKogaBossPool =
{
    .encounters = sKogaEncounters,
    .encounterCount = 1,
    .viableFamilies = sKogaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_WEEZING,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - GYM LEADER: SABRINA

static const struct BossEncounterLevel sSabrinaEncounters[] = {
    {33, 36}, // badge battle
};

static const enum Species sSabrinaViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gSabrinaBossPool =
{
    .encounters = sSabrinaEncounters,
    .encounterCount = 1,
    .viableFamilies = sSabrinaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_ALAKAZAM,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - GYM LEADER: BLAINE

static const struct BossEncounterLevel sBlaineEncounters[] = {
    {36, 39}, // badge battle
};

static const enum Species sBlaineViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gBlaineBossPool =
{
    .encounters = sBlaineEncounters,
    .encounterCount = 1,
    .viableFamilies = sBlaineViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_ARCANINE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - GIOVANNI

static const struct BossEncounterLevel sGiovanniEncounters[] = {
    {24, 29}, // Rocket Hideout
    {35, 41}, // Silph Co.
    {42, 50}, // Viridian Gym
};

static const enum Species sGiovanniViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gGiovanniBossPool =
{
    .encounters = sGiovanniEncounters,
    .encounterCount = 3,
    .viableFamilies = sGiovanniViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_RHYHORN,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - ELITE FOUR: LORELEI

static const struct BossEncounterLevel sLoreleiEncounters[] = {
    {48, 52}, // first league
    {63, 66}, // rematch
};

static const enum Species sLoreleiViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gLoreleiBossPool =
{
    .encounters = sLoreleiEncounters,
    .encounterCount = 2,
    .viableFamilies = sLoreleiViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_LAPRAS,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - ELITE FOUR: BRUNO

static const struct BossEncounterLevel sBrunoKantoEncounters[] = {
    {48, 52}, // first league
    {65, 68}, // rematch
};

static const enum Species sBrunoKantoViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gBrunoKantoBossPool =
{
    .encounters = sBrunoKantoEncounters,
    .encounterCount = 2,
    .viableFamilies = sBrunoKantoViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_MACHAMP,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - ELITE FOUR: AGATHA

static const struct BossEncounterLevel sAgathaEncounters[] = {
    {50, 54}, // first league
    {65, 70}, // rematch
};

static const enum Species sAgathaViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gAgathaBossPool =
{
    .encounters = sAgathaEncounters,
    .encounterCount = 2,
    .viableFamilies = sAgathaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_GENGAR,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - ELITE FOUR: LANCE

static const struct BossEncounterLevel sLanceKantoEncounters[] = {
    {52, 56}, // first league
    {66, 72}, // rematch
};

static const enum Species sLanceKantoViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gLanceKantoBossPool =
{
    .encounters = sLanceKantoEncounters,
    .encounterCount = 2,
    .viableFamilies = sLanceKantoViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_DRAGONITE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_NONE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        }
    },
};


// - KKKK - Boss Roster - RIVAL: BLUE (3 starters)

// Rival Blue and Champion Blue share this list and the rival ace pool.
static const struct BossEncounterLevel sRivalKantoEncounters[] = {
    {5, 5},   // Oak's Lab
    {9, 9},   // Route 22
    {15, 18}, // Cerulean
    {16, 20}, // S.S. Anne
    {20, 25}, // Pokemon Tower
    {35, 40}, // Silph Co.
    {45, 53}, // Route 22 late
    {50, 55}, // Champion
    {72, 75}, // Champion rematch
};

static const enum Species sRivalKantoViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gRivalKantoBossPool =
{
    .encounters = sRivalKantoEncounters,
    .encounterCount = 9,
    .viableFamilies = sRivalKantoViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_BULBASAUR,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_CHARMANDER,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
        {
            .family = SPECIES_SQUIRTLE,
            .bands = {
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
                .heldItem = ITEM_NONE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            }
            },
        },
    },
};
