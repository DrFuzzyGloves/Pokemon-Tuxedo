/* Slim boss roster pools — included from boss_roster.c */
/* Per-band: moves, item, abilityNum, forcedSpecies (NONE = family + evo). */
/* Includes below help VS Code IntelliSense when editing this file alone. */

#include "boss_roster.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/items.h"

// - KKKK - Boss Roster - GYM LEADER: ROXANNE

// Hoenn gyms: badge battle, then rematch. Later rematch tiers share the rematch row.
static const struct BossEncounterLevel sRoxanneEncounters[] = {
    {12, 15}, // badge battle
    {32, 37}, // rematch
};

static const enum Species sRoxanneViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_ROCK_TOMB, MOVE_THUNDER_WAVE, MOVE_HARDEN, MOVE_SAND_TOMB},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_POWER_GEM, MOVE_SPARK, MOVE_BULLDOZE},
                .heldItem = ITEM_LUM_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_EARTH_POWER, MOVE_DISCHARGE, MOVE_SANDSTORM, MOVE_POWER_GEM},
                .heldItem = ITEM_EVIOLITE,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ZAP_CANNON, MOVE_LOCK_ON, MOVE_FLASH_CANNON, MOVE_METEOR_BEAM},
                .heldItem = ITEM_ASSAULT_VEST,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_PROBOPASS,
            }
            },
        },
        {
            .family = SPECIES_AERODACTYL,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_WING_ATTACK, MOVE_SUPERSONIC, MOVE_ANCIENT_POWER},
                .heldItem = ITEM_FOCUS_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_WING_ATTACK, MOVE_BITE, MOVE_THUNDER_FANG},
                .heldItem = ITEM_METRONOME,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_IRON_HEAD, MOVE_BULLDOZE},
                .heldItem = ITEM_CLEAR_AMULET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_IRON_TAIL, MOVE_THUNDER_FANG},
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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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
                .forcedSpecies = SPECIES_PUPITAR,
            },
            {
                .moves = {MOVE_STONE_EDGE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE},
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
                .moves = {MOVE_FOCUS_ENERGY, MOVE_ROCK_TOMB, MOVE_HEADBUTT, MOVE_ROCK_SMASH},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_FOCUS_ENERGY, MOVE_TAKE_DOWN, MOVE_ROCK_TOMB, MOVE_BULLDOZE},
                .heldItem = ITEM_SITRUS_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_IRON_HEAD, MOVE_ASSURANCE, MOVE_ZEN_HEADBUTT, MOVE_ROCK_SLIDE},
                .heldItem = ITEM_EXPERT_BELT,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_HEAD_SMASH, MOVE_IRON_HEAD, MOVE_EARTHQUAKE, MOVE_FIRE_PUNCH},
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
                .moves = {MOVE_BITE, MOVE_ROCK_TOMB, MOVE_TAIL_WHIP, MOVE_THUNDER_FANG},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_THUNDER_FANG, MOVE_ROCK_SLIDE, MOVE_DRAGON_TAIL},
                .heldItem = ITEM_MUSCLE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_ROCK_SLIDE, MOVE_FIRE_FANG, MOVE_DRAGON_CLAW},
                .heldItem = ITEM_COVERT_CLOAK,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_PSYCHIC_FANGS, MOVE_ICE_FANG, MOVE_STONE_EDGE},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_TYRANTRUM,
            }
            },
        },
        {
            .family = SPECIES_GLIMMET,
            .bands = {
            {
                .moves = {MOVE_SMACK_DOWN, MOVE_HARDEN, MOVE_ACID_SPRAY, MOVE_ANCIENT_POWER},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ANCIENTPOWER, MOVE_VENOSHOCK, MOVE_TOXIC_SPIKES, MOVE_STEALTH_ROCK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_POWER_GEM, MOVE_DAZZLING_GLEAM, MOVE_SLUDGE_BOMB, MOVE_SELF_DESTRUCT},
                .heldItem = ITEM_CHOICE_SCARF,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_STEALTH_ROCK, MOVE_SLUDGE_WAVE, MOVE_REFLECT, MOVE_METEOR_BEAM},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_GLIMMORA,
            }
            },
        },
        {
            .family = SPECIES_ROCKRUFF,
            .bands = {
            {
                .moves = {MOVE_SAND_ATTACK, MOVE_ROCK_TOMB, MOVE_DOUBLE_TEAM, MOVE_TRAILBLAZE},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_ROCK_TOMB, MOVE_BULLDOZE, MOVE_TAUNT},
                .heldItem = ITEM_MUSCLE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_ROCK_SLIDE, MOVE_THUNDER_FANG, MOVE_PSYCHIC_FANGS, MOVE_SHADOW_CLAW},
                .heldItem = ITEM_METRONOME,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_LYCANROC_MIDNIGHT,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_STONE_EDGE, MOVE_FIRE_FANG, MOVE_OUTRAGE},
                .heldItem = ITEM_CHOICE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_LYCANROC_DUSK,
            }
            },
        },
        {
            .family = SPECIES_CHEWTLE,
            .bands = {
            {
                .moves = {MOVE_BITE, MOVE_ROCK_TOMB, MOVE_PROTECT, MOVE_WATER_GUN},
                .heldItem = ITEM_ORAN_BERRY,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_NONE,
            },
            {
                .moves = {MOVE_BITE, MOVE_RAZOR_SHELL, MOVE_HEADBUTT, MOVE_ROCK_POLISH},
                .heldItem = ITEM_MUSCLE_BAND,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DREDNAW,
            },
            {
                .moves = {MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_REST, MOVE_SLEEP_TALK},
                .heldItem = ITEM_LEFTOVERS,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DREDNAW,
            },
            {
                .moves = {MOVE_LIQUIDATION, MOVE_JAW_LOCK, MOVE_HEAD_SMASH, MOVE_PROTECT},
                .heldItem = ITEM_ROCKY_HELMET,
                .abilityNum = 0,
                .forcedSpecies = SPECIES_DREDNAW,
            }
            },
        }
    },
};


// - KKKK24 - Boss Roster - GYM LEADER: BRAWLY

static const struct BossEncounterLevel sBrawlyEncounters[] = {
    {16, 19}, // badge battle
    {33, 37}, // rematch
};

static const enum Species sBrawlyViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK25 - Boss Roster - GYM LEADER: WATTSON

static const struct BossEncounterLevel sWattsonEncounters[] = {
    {21, 24}, // badge battle
    {36, 40}, // rematch
};

static const enum Species sWattsonViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - GYM LEADER: FLANNERY

static const struct BossEncounterLevel sFlanneryEncounters[] = {
    {25, 29}, // badge battle
    {36, 40}, // rematch
};

static const enum Species sFlanneryViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - GYM LEADER: NORMAN

static const struct BossEncounterLevel sNormanEncounters[] = {
    {28, 31}, // badge battle
    {42, 45}, // rematch
};

static const enum Species sNormanViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - GYM LEADER: WINONA

static const struct BossEncounterLevel sWinonaEncounters[] = {
    {30, 33}, // badge battle
    {38, 45}, // rematch
};

static const enum Species sWinonaViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - GYM LEADER: TATE AND LIZA

static const struct BossEncounterLevel sTateAndLizaEncounters[] = {
    {41, 42}, // badge battle
    {48, 50}, // rematch
};

static const enum Species sTateAndLizaViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - GYM LEADER: JUAN

static const struct BossEncounterLevel sJuanEncounters[] = {
    {42, 46}, // badge battle
    {46, 51}, // rematch
};

static const enum Species sJuanViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gJuanBossPool =
{
    .encounters = sJuanEncounters,
    .encounterCount = 2,
    .viableFamilies = sJuanViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_KINGDRA,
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


// - KKKK - Boss Roster - ELITE FOUR: SIDNEY

static const struct BossEncounterLevel sSidneyEncounters[] = {
    {47, 49}, // first league
    {47, 49}, // rematch
};

static const enum Species sSidneyViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - ELITE FOUR: PHOEBE

static const struct BossEncounterLevel sPhoebeEncounters[] = {
    {49, 51}, // first league
    {49, 51}, // rematch
};

static const enum Species sPhoebeViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - ELITE FOUR: GLACIA

static const struct BossEncounterLevel sGlaciaEncounters[] = {
    {51, 53}, // first league
    {51, 53}, // rematch
};

static const enum Species sGlaciaViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - ELITE FOUR: DRAKE

static const struct BossEncounterLevel sDrakeEncounters[] = {
    {53, 53}, // first league
    {53, 53}, // rematch
};

static const enum Species sDrakeViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gDrakeBossPool =
{
    .encounters = sDrakeEncounters,
    .encounterCount = 2,
    .viableFamilies = sDrakeViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_SHELGON,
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


// - KKKK - Boss Roster - CHAMPION: WALLACE

static const struct BossEncounterLevel sWallaceEncounters[] = {
    {56, 58}, // first league
    {56, 58}, // rematch
};

static const enum Species sWallaceViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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

// - KKKK - Boss Roster - RIVAL: BRENDAN / MAY (3 starters)

static const struct BossEncounterLevel sRivalEncounters[] = {
    {4, 5},   // Route 103
    {13, 15}, // Rustboro
    {18, 20}, // Route 110
    {29, 31}, // Route 119
    {31, 34}, // Lilycove
};

static const enum Species sRivalViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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
            .family = SPECIES_TORCHIC,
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
            .family = SPECIES_MUDKIP,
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


// - KKKK - Boss Roster - RIVAL: WALLY

static const struct BossEncounterLevel sWallyEncounters[] = {
    {16, 16}, // Mauville
    {43, 45}, // Victory Road
    {44, 48}, // Victory Road rematch
};

static const enum Species sWallyViableFamilies[] =
{
    SPECIES_NONE,
};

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
                .moves = {MOVE_NONE, MOVE_NONE, MOVE_NONE, MOVE_NONE},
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


// - KKKK - Boss Roster - TEAM AQUA: ARCHIE

static const struct BossEncounterLevel sArchieEncounters[] = {
    {41, 43}, // Archie
};

static const enum Species sArchieViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gArchieBossPool =
{
    .encounters = sArchieEncounters,
    .encounterCount = 1,
    .viableFamilies = sArchieViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_SHARPEDO,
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


// - KKKK - Boss Roster - TEAM MAGMA: MAXIE

static const struct BossEncounterLevel sMaxieEncounters[] = {
    {24, 25}, // Mt. Chimney
    {37, 39}, // Magma Hideout
    {42, 44}, // Mossdeep
};

static const enum Species sMaxieViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gMaxieBossPool =
{
    .encounters = sMaxieEncounters,
    .encounterCount = 3,
    .viableFamilies = sMaxieViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_CAMERUPT,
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


// - KKKK - Boss Roster - TEAM AQUA: MATT

static const struct BossEncounterLevel sMattEncounters[] = {
    {34, 34}, // Matt
};

static const enum Species sMattViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gMattBossPool =
{
    .encounters = sMattEncounters,
    .encounterCount = 1,
    .viableFamilies = sMattViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_SHARPEDO,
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


// - KKKK - Boss Roster - TEAM AQUA: SHELLY

static const struct BossEncounterLevel sShellyEncounters[] = {
    {28, 28}, // Weather Institute
    {37, 37}, // Seafloor Cavern
};

static const enum Species sShellyViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gShellyBossPool =
{
    .encounters = sShellyEncounters,
    .encounterCount = 2,
    .viableFamilies = sShellyViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_SHARPEDO,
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


// - KKKK - Boss Roster - TEAM MAGMA: TABITHA

static const struct BossEncounterLevel sTabithaEncounters[] = {
    {20, 22}, // Mt. Chimney
    {26, 33}, // Magma Hideout
    {36, 40}, // Mossdeep
};

static const enum Species sTabithaViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gTabithaBossPool =
{
    .encounters = sTabithaEncounters,
    .encounterCount = 3,
    .viableFamilies = sTabithaViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_CAMERUPT,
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


// - KKKK - Boss Roster - STEVEN

static const struct BossEncounterLevel sStevenEncounters[] = {
    {76, 78}, // Steven
};

static const enum Species sStevenViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gStevenBossPool =
{
    .encounters = sStevenEncounters,
    .encounterCount = 1,
    .viableFamilies = sStevenViableFamilies,
    .aces =
    {
        {
            .family = SPECIES_METAGROSS,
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
