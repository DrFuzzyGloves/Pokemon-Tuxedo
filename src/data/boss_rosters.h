/* Slim boss roster pools — included from boss_roster.c */
/* Per-band: moves, item, abilityNum, forcedSpecies (NONE = family + evo). */
/* Includes below help VS Code IntelliSense when editing this file alone. */

#include "boss_roster.h"
#include "constants/species.h"
#include "constants/moves.h"
#include "constants/items.h"
#include "constants/wild_families.h"

// Encounter levels. Edit these rows. A fight with no row uses the pool levels.
// Hoenn gyms: badge battle, then rematch. Later rematch tiers share the rematch row.
static const struct BossEncounterLevel sRoxanneEncounters[] = {
    {12, 15}, // badge battle
    {32, 37}, // rematch
};
static const struct BossEncounterLevel sBrawlyEncounters[] = {
    {16, 19}, // badge battle
    {33, 37}, // rematch
};
static const struct BossEncounterLevel sWattsonEncounters[] = {
    {21, 24}, // badge battle
    {36, 40}, // rematch
};
static const struct BossEncounterLevel sFlanneryEncounters[] = {
    {25, 29}, // badge battle
    {36, 40}, // rematch
};
static const struct BossEncounterLevel sNormanEncounters[] = {
    {28, 31}, // badge battle
    {42, 45}, // rematch
};
static const struct BossEncounterLevel sWinonaEncounters[] = {
    {30, 33}, // badge battle
    {38, 45}, // rematch
};
static const struct BossEncounterLevel sTateAndLizaEncounters[] = {
    {41, 42}, // badge battle
    {48, 50}, // rematch
};
static const struct BossEncounterLevel sJuanEncounters[] = {
    {42, 46}, // badge battle
    {46, 51}, // rematch
};
static const struct BossEncounterLevel sSidneyEncounters[] = {
    {47, 49}, // first league
    {47, 49}, // rematch
};
static const struct BossEncounterLevel sPhoebeEncounters[] = {
    {49, 51}, // first league
    {49, 51}, // rematch
};
static const struct BossEncounterLevel sGlaciaEncounters[] = {
    {51, 53}, // first league
    {51, 53}, // rematch
};
static const struct BossEncounterLevel sDrakeEncounters[] = {
    {53, 53}, // first league
    {53, 53}, // rematch
};
static const struct BossEncounterLevel sWallaceEncounters[] = {
    {56, 58}, // first league
    {56, 58}, // rematch
};
static const struct BossEncounterLevel sRivalEncounters[] = {
    {4, 5},   // Route 103
    {13, 15}, // Rustboro
    {18, 20}, // Route 110
    {29, 31}, // Route 119
    {31, 34}, // Lilycove
};
static const struct BossEncounterLevel sWallyEncounters[] = {
    {16, 16}, // Mauville
    {43, 45}, // Victory Road
    {44, 48}, // Victory Road rematch
};
static const struct BossEncounterLevel sMaxieEncounters[] = {
    {24, 25}, // Mt. Chimney
    {37, 39}, // Magma Hideout
    {42, 44}, // Mossdeep
};
static const struct BossEncounterLevel sShellyEncounters[] = {
    {28, 28}, // Weather Institute
    {37, 37}, // Seafloor Cavern
};
static const struct BossEncounterLevel sTabithaEncounters[] = {
    {20, 22}, // Mt. Chimney
    {26, 33}, // Magma Hideout
    {36, 40}, // Mossdeep
};
static const struct BossEncounterLevel sGiovanniEncounters[] = {
    {24, 29}, // Rocket Hideout
    {35, 41}, // Silph Co.
    {42, 50}, // Viridian Gym
};
static const struct BossEncounterLevel sLoreleiEncounters[] = {
    {48, 52}, // first league
    {63, 66}, // rematch
};
static const struct BossEncounterLevel sBrunoKantoEncounters[] = {
    {48, 52}, // first league
    {65, 68}, // rematch
};
static const struct BossEncounterLevel sAgathaEncounters[] = {
    {50, 54}, // first league
    {65, 70}, // rematch
};
static const struct BossEncounterLevel sLanceKantoEncounters[] = {
    {52, 56}, // first league
    {66, 72}, // rematch
};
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


// - KKKK - Boss Roster - GYM LEADER: ROXANNE
const struct BossRosterPool gRoxanneBossPool =
{
    .normalLevel = 12,
    .aceLevel = 15,
    .encounters = sRoxanneEncounters,
    .encounterCount = 2,
    .viableTypes = F_ROCK,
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
const struct BossRosterPool gBrawlyBossPool =
{
    .normalLevel = 16,
    .aceLevel = 19,
    .encounters = sBrawlyEncounters,
    .encounterCount = 2,
    .viableTypes = F_FIGHTING,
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
const struct BossRosterPool gWattsonBossPool =
{
    .normalLevel = 21,
    .aceLevel = 24,
    .encounters = sWattsonEncounters,
    .encounterCount = 2,
    .viableTypes = F_ELECTRIC,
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
const struct BossRosterPool gFlanneryBossPool =
{
    .normalLevel = 25,
    .aceLevel = 29,
    .encounters = sFlanneryEncounters,
    .encounterCount = 2,
    .viableTypes = F_FIRE,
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
const struct BossRosterPool gNormanBossPool =
{
    .normalLevel = 28,
    .aceLevel = 31,
    .encounters = sNormanEncounters,
    .encounterCount = 2,
    .viableTypes = F_NORMAL,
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
const struct BossRosterPool gWinonaBossPool =
{
    .normalLevel = 30,
    .aceLevel = 33,
    .encounters = sWinonaEncounters,
    .encounterCount = 2,
    .viableTypes = F_FLYING,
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
const struct BossRosterPool gTateAndLizaBossPool =
{
    .normalLevel = 41,
    .aceLevel = 42,
    .encounters = sTateAndLizaEncounters,
    .encounterCount = 2,
    .viableTypes = F_PSYCHIC,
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
const struct BossRosterPool gJuanBossPool =
{
    .normalLevel = 42,
    .aceLevel = 46,
    .encounters = sJuanEncounters,
    .encounterCount = 2,
    .viableTypes = F_WATER,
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
const struct BossRosterPool gSidneyBossPool =
{
    .normalLevel = 47,
    .aceLevel = 49,
    .encounters = sSidneyEncounters,
    .encounterCount = 2,
    .viableTypes = F_DARK,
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
const struct BossRosterPool gPhoebeBossPool =
{
    .normalLevel = 49,
    .aceLevel = 51,
    .encounters = sPhoebeEncounters,
    .encounterCount = 2,
    .viableTypes = F_GHOST,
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
const struct BossRosterPool gGlaciaBossPool =
{
    .normalLevel = 51,
    .aceLevel = 53,
    .encounters = sGlaciaEncounters,
    .encounterCount = 2,
    .viableTypes = F_ICE,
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
const struct BossRosterPool gDrakeBossPool =
{
    .normalLevel = 53,
    .aceLevel = 53,
    .encounters = sDrakeEncounters,
    .encounterCount = 2,
    .viableTypes = F_DRAGON,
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
const struct BossRosterPool gWallaceBossPool =
{
    .normalLevel = 56,
    .aceLevel = 58,
    .encounters = sWallaceEncounters,
    .encounterCount = 2,
    .viableTypes = F_WATER,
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

static const enum Species sRivalViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gRivalBossPool =
{
    .normalLevel = 18,
    .aceLevel = 20,
    .encounters = sRivalEncounters,
    .encounterCount = 5,
    .viableTypes = F_GRASS | F_FIRE | F_WATER,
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

static const enum Species sWallyViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gWallyBossPool =
{
    .normalLevel = 43,
    .aceLevel = 45,
    .encounters = sWallyEncounters,
    .encounterCount = 3,
    .viableTypes = F_PSYCHIC | F_FIGHTING | F_FAIRY,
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
const struct BossRosterPool gArchieBossPool =
{
    .normalLevel = 41,
    .aceLevel = 43,
    .viableTypes = F_WATER | F_DARK | F_FIGHTING,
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
const struct BossRosterPool gMaxieBossPool =
{
    .normalLevel = 24,
    .aceLevel = 25,
    .encounters = sMaxieEncounters,
    .encounterCount = 3,
    .viableTypes = F_FIRE | F_GROUND,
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
const struct BossRosterPool gMattBossPool =
{
    .normalLevel = 34,
    .aceLevel = 34,
    .viableTypes = F_WATER | F_DARK,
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
const struct BossRosterPool gShellyBossPool =
{
    .normalLevel = 28,
    .aceLevel = 28,
    .encounters = sShellyEncounters,
    .encounterCount = 2,
    .viableTypes = F_WATER | F_DARK,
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
const struct BossRosterPool gTabithaBossPool =
{
    .normalLevel = 20,
    .aceLevel = 22,
    .encounters = sTabithaEncounters,
    .encounterCount = 3,
    .viableTypes = F_FIRE | F_GROUND,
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
const struct BossRosterPool gStevenBossPool =
{
    .normalLevel = 76,
    .aceLevel = 78,
    .viableTypes = F_STEEL | F_ROCK,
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
const struct BossRosterPool gBrockBossPool =
{
    .normalLevel = 12,
    .aceLevel = 15,
    .viableTypes = F_ROCK,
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
const struct BossRosterPool gMistyBossPool =
{
    .normalLevel = 18,
    .aceLevel = 21,
    .viableTypes = F_WATER,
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
const struct BossRosterPool gLtSurgeBossPool =
{
    .normalLevel = 21,
    .aceLevel = 24,
    .viableTypes = F_ELECTRIC,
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
const struct BossRosterPool gErikaBossPool =
{
    .normalLevel = 24,
    .aceLevel = 27,
    .viableTypes = F_GRASS,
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
const struct BossRosterPool gKogaBossPool =
{
    .normalLevel = 30,
    .aceLevel = 33,
    .viableTypes = F_POISON,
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
const struct BossRosterPool gSabrinaBossPool =
{
    .normalLevel = 33,
    .aceLevel = 36,
    .viableTypes = F_PSYCHIC,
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
const struct BossRosterPool gBlaineBossPool =
{
    .normalLevel = 36,
    .aceLevel = 39,
    .viableTypes = F_FIRE,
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
const struct BossRosterPool gGiovanniBossPool =
{
    .normalLevel = 30,
    .aceLevel = 35,
    .encounters = sGiovanniEncounters,
    .encounterCount = 3,
    .viableTypes = F_GROUND,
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
const struct BossRosterPool gLoreleiBossPool =
{
    .normalLevel = 48,
    .aceLevel = 52,
    .encounters = sLoreleiEncounters,
    .encounterCount = 2,
    .viableTypes = F_ICE,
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
const struct BossRosterPool gBrunoKantoBossPool =
{
    .normalLevel = 48,
    .aceLevel = 52,
    .encounters = sBrunoKantoEncounters,
    .encounterCount = 2,
    .viableTypes = F_FIGHTING,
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
const struct BossRosterPool gAgathaBossPool =
{
    .normalLevel = 50,
    .aceLevel = 54,
    .encounters = sAgathaEncounters,
    .encounterCount = 2,
    .viableTypes = F_GHOST,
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
const struct BossRosterPool gLanceKantoBossPool =
{
    .normalLevel = 52,
    .aceLevel = 56,
    .encounters = sLanceKantoEncounters,
    .encounterCount = 2,
    .viableTypes = F_DRAGON,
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
static const enum Species sRivalKantoViableFamilies[] =
{
    SPECIES_NONE,
};

const struct BossRosterPool gRivalKantoBossPool =
{
    .normalLevel = 18,
    .aceLevel = 20,
    .encounters = sRivalKantoEncounters,
    .encounterCount = 9,
    .viableTypes = F_GRASS | F_FIRE | F_WATER,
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
