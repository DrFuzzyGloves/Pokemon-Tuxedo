/* Kanto boss roster pools — included from boss_roster.c */

  //=====================//
 // Reference Table     //
//=====================// 
/*
    HARDY      // 0    +Atk   / -Atk   (Neutral)
    LONELY     // 1    +Atk   / -Def
    BRAVE      // 2    +Atk   / -Speed
    ADAMANT    // 3    +Atk   / -SpAtk
    NAUGHTY    // 4    +Atk   / -SpDef
    
    BOLD       // 5    +Def   / -Atk
    DOCILE     // 6    +Def   / -Def   (Neutral)
    RELAXED    // 7    +Def   / -Speed
    IMPISH     // 8    +Def   / -SpAtk
    LAX        // 9    +Def   / -SpDef

    TIMID      // 10   +Speed / -Atk
    HASTY      // 11   +Speed / -Def
    SERIOUS    // 12   +Speed / -Speed (Neutral)
    JOLLY      // 13   +Speed / -SpAtk
    NAIVE      // 14   +Speed / -SpDef

    MODEST     // 15   +SpAtk / -Atk
    MILD       // 16   +SpAtk / -Def
    QUIET      // 17   +SpAtk / -Speed
    BASHFUL    // 18   +SpAtk / -SpAtk (Neutral)
    RASH       // 19   +SpAtk / -SpDef

    CALM       // 20   +SpDef / -Atk
    GENTLE     // 21   +SpDef / -Def
    SASSY      // 22   +SpDef / -Speed
    CAREFUL    // 23   +SpDef / -SpAtk
    QUIRKY     // 24   +SpDef / -SpDef (Neutral)

    evs: 
    HP------0
    Atk-----1
    Def-----2
    SpAtk---3
    SpDef---4
    Spe-----5
    OSplit--6
    DSplit--7

    moves: PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_DEFENSE_CURL, MOVE_ROCK_THROW, MOVE_ROCK_TOMB)
    item:  .heldItem = ITEM_ORAN_BERRY
           Given only with the mid and high sets (level 21+). Low leaves the hand empty.
           ITEM_NONE until a real item is filled in.
*/

  // ======================================================//
 // - KKKK44 - Boss Battles - GYM LEADER: BROCK
// ======================================================//
const struct BossRosterPool gBrockBossPool = {
    .pool = {
        // 1. Geodude -> Golem. Sturdy slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GEODUDE,
                12, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ROCKY_HELMET,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_ROCK_THROW, MOVE_DEFENSE_CURL, MOVE_ROLLOUT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_BULLDOZE, MOVE_STEALTH_ROCK, MOVE_EXPLOSION),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_EXPLOSION, MOVE_STEALTH_ROCK)
        },
        // 2. Onix -> Steelix. Sturdy slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ONIX,
                12, // Level
                8, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BIND, MOVE_ROCK_THROW, MOVE_HARDEN, MOVE_SCREECH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_BULLDOZE, MOVE_DRAGON_BREATH, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HEAVY_SLAM, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_STEALTH_ROCK)
        },
        // 3. Rhyhorn -> Rhyperior. Solid Rock slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RHYHORN,
                12, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HORN_ATTACK, MOVE_ROCK_THROW, MOVE_STOMP, MOVE_BULLDOZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_BLAST, MOVE_DRILL_RUN, MOVE_MEGAHORN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_MEGAHORN, MOVE_ICE_PUNCH)
        },
        // 4. Omanyte -> Omastar. Swift Swim slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_OMANYTE,
                12, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_ROLLOUT, MOVE_BITE, MOVE_ANCIENT_POWER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ANCIENT_POWER, MOVE_ICE_BEAM, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_EARTH_POWER, MOVE_SHELL_SMASH)
        },
        // 5. Kabuto -> Kabutops. Swift Swim slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KABUTO,
                12, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_AQUA_JET, MOVE_ROCK_THROW, MOVE_MUD_SHOT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ROCK_SLIDE, MOVE_LEECH_LIFE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_STONE_EDGE, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE)
        },
        // 6. Larvitar filler. Sand Stream on Tyranitar.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LARVITAR,
                12, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ROCK_THROW, MOVE_SCARY_FACE, MOVE_SANDSTORM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_BULLDOZE, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // 7. Cranidos -> Rampardos. Mold Breaker slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CRANIDOS,
                12, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HEADBUTT, MOVE_ROCK_TOMB, MOVE_LEER, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_ZEN_HEADBUTT, MOVE_BULLDOZE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_FIRE_PUNCH)
        },
        // 8. Shieldon -> Bastiodon. Sturdy slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHIELDON,
                12, // Level
                8, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_PROTECT, MOVE_ROCK_TOMB, MOVE_METAL_SOUND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_IRON_HEAD, MOVE_STEALTH_ROCK, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HEAVY_SLAM, MOVE_STONE_EDGE, MOVE_STEALTH_ROCK, MOVE_TOXIC)
        },
        // 9. Aron -> Aggron. Sturdy slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ARON,
                12, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ROCKY_HELMET,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_HARDEN, MOVE_MUD_SLAP, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_IRON_HEAD, MOVE_ROCK_SLIDE, MOVE_BULLDOZE, MOVE_PROTECT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HEAVY_SLAM, MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_HEAD_SMASH)
        },
        // 10. Nosepass -> Probopass. Sturdy slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NOSEPASS,
                12, // Level
                5, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_HARDEN, MOVE_ROCK_THROW, MOVE_BLOCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POWER_GEM, MOVE_THUNDER_WAVE, MOVE_STEALTH_ROCK, MOVE_EARTH_POWER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POWER_GEM, MOVE_EARTH_POWER, MOVE_VOLT_SWITCH, MOVE_STEALTH_ROCK)
        },
        // 11. Sudowoodo. Sturdy slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SUDOWOODO,
                12, // Level
                3, // Nature
                1, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ROCK_THROW, MOVE_FLAIL, MOVE_LOW_KICK, MOVE_MIMIC),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_SUCKER_PUNCH, MOVE_WOOD_HAMMER, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_WOOD_HAMMER, MOVE_EARTHQUAKE, MOVE_SUCKER_PUNCH)
        },
        // 12. Anorith -> Armaldo. Battle Armor slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ANORITH,
                12, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_HARDEN, MOVE_MUD_SPORT, MOVE_WATER_GUN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_X_SCISSOR, MOVE_AQUA_JET, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_X_SCISSOR, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE)
        },
        // ACE Aerodactyl. Rock Head slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_AERODACTYL,
                15, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WING_ATTACK, MOVE_BITE, MOVE_SCARY_FACE, MOVE_ROCK_THROW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_AERIAL_ACE, MOVE_CRUNCH, MOVE_EARTHQUAKE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_ROOST)
        },
        // ACE Tyranitar. Sand Stream slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LARVITAR,
                15, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_SMOOTH_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ROCK_THROW, MOVE_LEER, MOVE_SANDSTORM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ROCK_SLIDE, MOVE_CRUNCH, MOVE_ICE_PUNCH, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE)
        },
        // ACE Kabutops. Swift Swim slot 0.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KABUTO,
                15, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_AQUA_JET, MOVE_LEER, MOVE_ROCK_THROW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ROCK_SLIDE, MOVE_AQUA_JET, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LIQUIDATION, MOVE_STONE_EDGE, MOVE_AQUA_JET, MOVE_SWORDS_DANCE)
        },
        // ACE Steelix. Sturdy slot 1.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ONIX,
                15, // Level
                8, // Nature
                1, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BIND, MOVE_ROCK_TOMB, MOVE_HARDEN, MOVE_DRAGON_BREATH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_IRON_TAIL, MOVE_ROCK_SLIDE, MOVE_BULLDOZE, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HEAVY_SLAM, MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_CURSE)
        }
    }
};

  // ======================================================//
 // - KKKK45 - Boss Battles - GYM LEADER: MISTY
// ======================================================//
const struct BossRosterPool gMistyBossPool = {
    .pool = {
        // 1. Staryu -> Starmie.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_STARYU,
                18, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_RAPID_SPIN, MOVE_HARDEN, MOVE_PSYWAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_PSYCHIC, MOVE_THUNDERBOLT, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_PSYCHIC, MOVE_THUNDERBOLT, MOVE_ICE_BEAM)
        },
        // 2. Psyduck -> Golduck.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PSYDUCK,
                18, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_SCRATCH, MOVE_CONFUSION, MOVE_DISABLE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_PSYCHIC, MOVE_ICE_BEAM, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_PSYCHIC, MOVE_ICE_BEAM, MOVE_FOCUS_BLAST)
        },
        // 3. Slowpoke -> Slowbro.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLOWPOKE,
                18, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_CURSE, MOVE_YAWN, MOVE_TACKLE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_THUNDER_WAVE)
        },
        // 4. Seel -> Dewgong.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SEEL,
                18, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HEADBUTT, MOVE_GROWL, MOVE_WATER_GUN, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_REST, MOVE_SLEEP_TALK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_ENCORE, MOVE_REST)
        },
        // 5. Horsea -> Kingdra.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HORSEA,
                18, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_SMOKESCREEN, MOVE_LEER, MOVE_TWISTER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_DRAGON_PULSE, MOVE_ICE_BEAM, MOVE_RAIN_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_ICE_BEAM, MOVE_RAIN_DANCE)
        },
        // 6. Magikarp -> Gyarados.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGIKARP,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SPLASH, MOVE_TACKLE, MOVE_FLAIL, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_DRAGON_DANCE)
        },
        // 7. Tentacool -> Tentacruel.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TENTACOOL,
                18, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_WATER_GUN, MOVE_ACID, MOVE_WRAP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_TOXIC_SPIKES, MOVE_KNOCK_OFF),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SLUDGE_BOMB, MOVE_TOXIC_SPIKES, MOVE_RAPID_SPIN)
        },
        // 8. Chinchou -> Lanturn.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CHINCHOU,
                18, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_THUNDER_SHOCK, MOVE_SUPERSONIC, MOVE_BUBBLE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_THUNDERBOLT, MOVE_ICE_BEAM, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_THUNDERBOLT, MOVE_ICE_BEAM, MOVE_VOLT_SWITCH)
        },
        // 9. Shellder -> Cloyster.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHELLDER,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ICICLE_SPEAR, MOVE_SUPERSONIC),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_RAZOR_SHELL, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_HYDRO_PUMP, MOVE_SHELL_SMASH)
        },
        // 10. Remoraid -> Octillery.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_REMORAID,
                18, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_LOCK_ON, MOVE_PSYBEAM, MOVE_AURORA_BEAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_ENERGY_BALL, MOVE_FIRE_BLAST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_ENERGY_BALL, MOVE_FIRE_BLAST)
        },
        // 11. Corphish -> Crawdaunt.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CORPHISH,
                18, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_HARDEN, MOVE_VICE_GRIP, MOVE_LEER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CRABHAMMER, MOVE_KNOCK_OFF, MOVE_AQUA_JET, MOVE_SWORDS_DANCE)
        },
        // 12. Wingull -> Pelipper.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_WINGULL,
                18, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_DAMP_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_GROWL, MOVE_SUPERSONIC, MOVE_WING_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_HURRICANE, MOVE_U_TURN, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_HURRICANE, MOVE_U_TURN, MOVE_ROOST)
        },
        // ACE Starmie.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_STARYU,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_RAPID_SPIN, MOVE_CAMOUFLAGE, MOVE_PSYWAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_PSYCHIC, MOVE_THUNDERBOLT, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_PSYCHIC, MOVE_THUNDERBOLT, MOVE_ICE_BEAM)
        },
        // ACE Lapras.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LAPRAS,
                21, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_GROWL, MOVE_SING, MOVE_MIST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_FREEZE_DRY)
        },
        // ACE Vaporeon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VAPOREON,
                21, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK, MOVE_WATER_GUN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_WISH, MOVE_PROTECT, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_WISH, MOVE_PROTECT, MOVE_ICE_BEAM)
        },
        // ACE Cloyster.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHELLDER,
                21, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ICICLE_SPEAR, MOVE_LEER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_RAZOR_SHELL, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_HYDRO_PUMP, MOVE_SHELL_SMASH)
        }
    }
};

  // ======================================================//
 // - KKKK46 - Boss Battles - GYM LEADER: LT SURGE
// ======================================================//
const struct BossRosterPool gLtSurgeBossPool = {
    .pool = {
        // 1. Pikachu -> Raichu.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PIKACHU,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_QUICK_ATTACK, MOVE_TAIL_WHIP, MOVE_GROWL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_GRASS_KNOT, MOVE_FAKE_OUT, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_GRASS_KNOT, MOVE_NASTY_PLOT)
        },
        // 2. Voltorb -> Electrode.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VOLTORB,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_THUNDER_SHOCK, MOVE_SCREECH, MOVE_SONIC_BOOM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_EXPLOSION, MOVE_LIGHT_SCREEN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_VOLT_SWITCH, MOVE_EXPLOSION, MOVE_TAUNT)
        },
        // 3. Magnemite -> Magnezone.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGNEMITE,
                21, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_SUPERSONIC, MOVE_THUNDER_WAVE, MOVE_TACKLE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_BODY_PRESS)
        },
        // 4. Electabuzz -> Electivire.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ELECTABUZZ,
                21, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_LOW_KICK, MOVE_QUICK_ATTACK, MOVE_LEER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDER_PUNCH, MOVE_ICE_PUNCH, MOVE_CROSS_CHOP, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_ICE_PUNCH, MOVE_CROSS_CHOP, MOVE_EARTHQUAKE)
        },
        // 5. Mareep -> Ampharos.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAREEP,
                21, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_GROWL, MOVE_THUNDER_WAVE, MOVE_COTTON_SPORE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_DRAGON_PULSE, MOVE_FOCUS_BLAST, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_DRAGON_PULSE, MOVE_FOCUS_BLAST, MOVE_VOLT_SWITCH)
        },
        // 6. Elekid -> Electivire.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ELEKID,
                21, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_EXPERT_BELT,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_QUICK_ATTACK, MOVE_LEER, MOVE_LOW_KICK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDER_PUNCH, MOVE_FIRE_PUNCH, MOVE_ICE_PUNCH, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_FLARE_BLITZ, MOVE_ICE_PUNCH, MOVE_EARTHQUAKE)
        },
        // 7. Shinx -> Luxray.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHINX,
                21, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_LEER, MOVE_THUNDER_SHOCK, MOVE_CHARGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_CRUNCH, MOVE_ICE_FANG, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_CRUNCH, MOVE_PLAY_ROUGH, MOVE_VOLT_SWITCH)
        },
        // 8. Rotom.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROTOM,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_CONFUSE_RAY, MOVE_CHARGE, MOVE_THUNDER_WAVE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SHADOW_BALL, MOVE_VOLT_SWITCH, MOVE_WILL_O_WISP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SHADOW_BALL, MOVE_VOLT_SWITCH, MOVE_WILL_O_WISP)
        },
        // 9. Electrike -> Manectric.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ELECTRIKE,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_THUNDER_WAVE, MOVE_LEER, MOVE_HOWL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLAMETHROWER, MOVE_VOLT_SWITCH, MOVE_OVERHEAT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLAMETHROWER, MOVE_VOLT_SWITCH, MOVE_SWITCHEROO)
        },
        // 10. Jolteon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_JOLTEON,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK, MOVE_THUNDER_SHOCK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SHADOW_BALL, MOVE_VOLT_SWITCH, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SHADOW_BALL, MOVE_VOLT_SWITCH, MOVE_SUBSTITUTE)
        },
        // 11. Plusle.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PLUSLE,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_GROWL, MOVE_QUICK_ATTACK, MOVE_HELPING_HAND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_GRASS_KNOT, MOVE_NASTY_PLOT, MOVE_ENCORE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_GRASS_KNOT, MOVE_NASTY_PLOT, MOVE_SUBSTITUTE)
        },
        // 12. Minun.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MINUN,
                21, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_GROWL, MOVE_QUICK_ATTACK, MOVE_HELPING_HAND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_ENCORE, MOVE_LIGHT_SCREEN, MOVE_WISH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_ENCORE, MOVE_PROTECT, MOVE_WISH)
        },
        // ACE Raichu.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PIKACHU,
                24, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_QUICK_ATTACK, MOVE_DOUBLE_TEAM, MOVE_GROWL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_SURF, MOVE_GRASS_KNOT, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_SURF, MOVE_NASTY_PLOT)
        },
        // ACE Magnezone.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGNEMITE,
                24, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_SONIC_BOOM, MOVE_THUNDER_WAVE, MOVE_SUPERSONIC),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_VOLT_SWITCH, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_FLASH_CANNON, MOVE_BODY_PRESS, MOVE_VOLT_SWITCH)
        },
        // ACE Electivire.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ELEKID,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_LOW_KICK, MOVE_QUICK_ATTACK, MOVE_LEER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDER_PUNCH, MOVE_ICE_PUNCH, MOVE_CROSS_CHOP, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_CROSS_CHOP)
        },
        // ACE Zapdos.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZAPDOS,
                24, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_THUNDER_SHOCK, MOVE_PECK, MOVE_FLASH, MOVE_AGILITY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_HURRICANE, MOVE_HEAT_WAVE, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_THUNDERBOLT, MOVE_HURRICANE, MOVE_HEAT_WAVE, MOVE_ROOST)
        }
    }
};

  // ======================================================//
 // - KKKK47 - Boss Battles - GYM LEADER: ERIKA
// ======================================================//
const struct BossRosterPool gErikaBossPool = {
    .pool = {
        // 1. Oddish -> Vileplume.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ODDISH,
                24, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_ACID, MOVE_STUN_SPORE, MOVE_SLEEP_POWDER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_MOONLIGHT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_STRENGTH_SAP, MOVE_SLEEP_POWDER)
        },
        // 2. Bellsprout -> Victreebel.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BELLSPROUT,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_VINE_WHIP, MOVE_GROWTH, MOVE_WRAP, MOVE_SLEEP_POWDER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LEAF_BLADE, MOVE_POISON_JAB, MOVE_SLEEP_POWDER, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POWER_WHIP, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 3. Tangela -> Tangrowth.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TANGELA,
                24, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_ROCKY_HELMET,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_BIND, MOVE_STUN_SPORE, MOVE_VINE_WHIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_KNOCK_OFF, MOVE_SLEEP_POWDER, MOVE_LEECH_SEED),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_KNOCK_OFF, MOVE_SLEEP_POWDER, MOVE_LEECH_SEED)
        },
        // 4. Exeggcute -> Exeggutor.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_EXEGGCUTE,
                24, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BARRAGE, MOVE_HYPNOSIS, MOVE_REFLECT, MOVE_LEECH_SEED),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_GIGA_DRAIN, MOVE_SLEEP_POWDER, MOVE_LEECH_SEED),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_LEAF_STORM, MOVE_SLEEP_POWDER, MOVE_TRICK_ROOM)
        },
        // 5. Hoppip -> Jumpluff.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HOPPIP,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_SPLASH, MOVE_SYNTHESIS, MOVE_TACKLE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_U_TURN, MOVE_SLEEP_POWDER, MOVE_LEECH_SEED),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ENERGY_BALL, MOVE_U_TURN, MOVE_SLEEP_POWDER, MOVE_STRENGTH_SAP)
        },
        // 6. Sunkern -> Sunflora.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SUNKERN,
                24, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_GROWTH, MOVE_MEGA_DRAIN, MOVE_INGRAIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_EARTH_POWER, MOVE_SLUDGE_BOMB, MOVE_SUNNY_DAY),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SOLAR_BEAM, MOVE_EARTH_POWER, MOVE_SLUDGE_BOMB, MOVE_SUNNY_DAY)
        },
        // 7. Seedot -> Shiftry.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SEEDOT,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BIDE, MOVE_HARDEN, MOVE_GROWTH, MOVE_NATURE_POWER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LEAF_BLADE, MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LEAF_BLADE, MOVE_KNOCK_OFF, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 8. Shroomish -> Breloom.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHROOMISH,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_TOXIC_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_TACKLE, MOVE_STUN_SPORE, MOVE_LEECH_SEED),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_MACH_PUNCH, MOVE_BULLET_SEED, MOVE_SPORE, MOVE_ROCK_TOMB),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_MACH_PUNCH, MOVE_BULLET_SEED, MOVE_SPORE, MOVE_SWORDS_DANCE)
        },
        // 9. Roselia -> Roserade.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROSELIA,
                24, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_POISON_STING, MOVE_STUN_SPORE, MOVE_GROWTH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LEAF_STORM, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_SPIKES)
        },
        // 10. Cacnea -> Cacturne.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CACNEA,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_LEER, MOVE_ABSORB, MOVE_GROWTH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SEED_BOMB, MOVE_SUCKER_PUNCH, MOVE_SPIKES, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SEED_BOMB, MOVE_SUCKER_PUNCH, MOVE_DRAIN_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 11. Tropius.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TROPIUS,
                24, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEER, MOVE_GUST, MOVE_GROWTH, MOVE_RAZOR_LEAF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_AIR_SLASH, MOVE_LEECH_SEED, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LEAF_STORM, MOVE_AIR_SLASH, MOVE_DRAGON_PULSE, MOVE_ROOST)
        },
        // 12. Leafeon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LEAFEON,
                24, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK, MOVE_RAZOR_LEAF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LEAF_BLADE, MOVE_KNOCK_OFF, MOVE_X_SCISSOR, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LEAF_BLADE, MOVE_KNOCK_OFF, MOVE_X_SCISSOR, MOVE_SWORDS_DANCE)
        },
        // ACE Vileplume.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ODDISH,
                27, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_ACID, MOVE_POISON_POWDER, MOVE_STUN_SPORE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_STRENGTH_SAP, MOVE_SLEEP_POWDER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_STRENGTH_SAP, MOVE_MOONBLAST)
        },
        // ACE Tangrowth.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TANGELA,
                27, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_ROCKY_HELMET,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_BIND, MOVE_SLEEP_POWDER, MOVE_VINE_WHIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_KNOCK_OFF, MOVE_SLEEP_POWDER, MOVE_LEECH_SEED),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POWER_WHIP, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE, MOVE_SLEEP_POWDER)
        },
        // ACE Roserade.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ROSELIA,
                27, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ABSORB, MOVE_GROWTH, MOVE_POISON_STING, MOVE_STUN_SPORE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_SYNTHESIS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_LEAF_STORM, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_HIDDEN_POWER)
        },
        // ACE Victreebel.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BELLSPROUT,
                27, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_VINE_WHIP, MOVE_GROWTH, MOVE_SLEEP_POWDER, MOVE_ACID),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LEAF_BLADE, MOVE_POISON_JAB, MOVE_SLEEP_POWDER, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POWER_WHIP, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK48 - Boss Battles - GYM LEADER: KOGA
// ======================================================//
const struct BossRosterPool gKogaBossPool = {
    .pool = {
        // 1. Koffing -> Weezing.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KOFFING,
                30, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_GAS, MOVE_TACKLE, MOVE_SMOG, MOVE_SMOKESCREEN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_TOXIC_SPIKES)
        },
        // 2. Grimer -> Muk.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GRIMER,
                30, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_POISON_GAS, MOVE_HARDEN, MOVE_DISABLE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_SHADOW_SNEAK, MOVE_FIRE_PUNCH, MOVE_CURSE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_SHADOW_SNEAK, MOVE_FIRE_PUNCH, MOVE_CURSE)
        },
        // 3. Zubat -> Crobat.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZUBAT,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEECH_LIFE, MOVE_SUPERSONIC, MOVE_BITE, MOVE_WING_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_CROSS_POISON, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_CROSS_POISON, MOVE_ROOST)
        },
        // 4. Venonat -> Venomoth.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VENONAT,
                30, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_DISABLE, MOVE_SUPERSONIC, MOVE_CONFUSION),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BUG_BUZZ, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_QUIVER_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BUG_BUZZ, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_QUIVER_DANCE)
        },
        // 5. Nidoran-M -> Nidoking.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NIDORAN_M,
                30, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEER, MOVE_POISON_STING, MOVE_HORN_ATTACK, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_THUNDERBOLT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_FLAMETHROWER)
        },
        // 6. Nidoran-F -> Nidoqueen.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NIDORAN_F,
                30, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_GROWL, MOVE_TACKLE, MOVE_POISON_STING, MOVE_SCRATCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_STEALTH_ROCK)
        },
        // 7. Croagunk -> Toxicroak.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CROAGUNK,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_MUD_SLAP, MOVE_POISON_STING, MOVE_TAUNT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POISON_JAB, MOVE_DRAIN_PUNCH, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_DRAIN_PUNCH, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // 8. Spinarak -> Ariados.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPINARAK,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_STRING_SHOT, MOVE_SCARY_FACE, MOVE_CONSTRICT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_MEGAHORN, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH, MOVE_STICKY_WEB),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_MEGAHORN, MOVE_POISON_JAB, MOVE_SUCKER_PUNCH, MOVE_STICKY_WEB)
        },
        // 9. Gulpin -> Swalot.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GULPIN,
                30, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_YAWN, MOVE_POISON_GAS, MOVE_SLUDGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SLUDGE_BOMB, MOVE_EARTHQUAKE, MOVE_TOXIC, MOVE_STOCKPILE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_EARTHQUAKE, MOVE_TOXIC, MOVE_PAIN_SPLIT)
        },
        // 10. Seviper.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SEVIPER,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WRAP, MOVE_LICK, MOVE_BITE, MOVE_POISON_TAIL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POISON_JAB, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_CRUNCH, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE)
        },
        // 11. Skorupi -> Drapion.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SKORUPI,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_POISON_STING, MOVE_LEER, MOVE_KNOCK_OFF),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POISON_JAB, MOVE_KNOCK_OFF, MOVE_AQUA_TAIL, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POISON_JAB, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE, MOVE_SWORDS_DANCE)
        },
        // 12. Trubbish -> Garbodor.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TRUBBISH,
                30, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_POISON_GAS, MOVE_RECYCLE, MOVE_TOXIC_SPIKES),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_DRAIN_PUNCH, MOVE_SPIKES, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_DRAIN_PUNCH, MOVE_SPIKES, MOVE_EXPLOSION)
        },
        // ACE Weezing.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KOFFING,
                33, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_GAS, MOVE_SMOG, MOVE_SMOKESCREEN, MOVE_ASSURANCE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SLUDGE_BOMB, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SLUDGE_BOMB, MOVE_FLAMETHROWER, MOVE_PAIN_SPLIT, MOVE_TOXIC_SPIKES)
        },
        // ACE Crobat.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ZUBAT,
                33, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEECH_LIFE, MOVE_BITE, MOVE_WING_ATTACK, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_CROSS_POISON, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_CROSS_POISON, MOVE_ROOST)
        },
        // ACE Toxicroak.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CROAGUNK,
                33, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_POISON_STING, MOVE_MUD_BOMB, MOVE_TAUNT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_POISON_JAB, MOVE_DRAIN_PUNCH, MOVE_SUCKER_PUNCH, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_CLOSE_COMBAT, MOVE_SUCKER_PUNCH, MOVE_SWORDS_DANCE)
        },
        // ACE Muk.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GRIMER,
                33, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_HARDEN, MOVE_MUD_SLAP, MOVE_POISON_GAS),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_SHADOW_SNEAK, MOVE_ICE_PUNCH, MOVE_FIRE_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GUNK_SHOT, MOVE_SHADOW_SNEAK, MOVE_ICE_PUNCH, MOVE_FIRE_PUNCH)
        }
    }
};

  // ======================================================//
 // - KKKK49 - Boss Battles - GYM LEADER: SABRINA
// ======================================================//
const struct BossRosterPool gSabrinaBossPool = {
    .pool = {
        // 1. Abra -> Alakazam.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABRA,
                33, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TELEPORT, MOVE_CONFUSION, MOVE_HIDDEN_POWER, MOVE_FLASH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_ENERGY_BALL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_ENERGY_BALL)
        },
        // 2. Drowzee -> Hypno.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DROWZEE,
                33, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_HYPNOSIS, MOVE_DISABLE, MOVE_CONFUSION),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_FOUL_PLAY, MOVE_THUNDER_WAVE, MOVE_WISH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_FOUL_PLAY, MOVE_THUNDER_WAVE, MOVE_PROTECT)
        },
        // 3. Mr. Mime.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MR_MIME,
                33, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BARRIER, MOVE_CONFUSION, MOVE_COPYCAT, MOVE_MEDITATE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_THUNDERBOLT, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_DAZZLING_GLEAM, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT)
        },
        // 4. Slowpoke -> Slowking.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLOWPOKE,
                33, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CURSE, MOVE_YAWN, MOVE_TACKLE, MOVE_WATER_GUN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_TOXIC)
        },
        // 5. Ralts -> Gallade.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RALTS,
                33, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_GROWL, MOVE_CONFUSION, MOVE_DOUBLE_TEAM, MOVE_TELEPORT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_PSYCHO_CUT, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_PSYCHO_CUT, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE)
        },
        // 6. Ralts -> Gardevoir.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KIRLIA,
                33, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_GROWL, MOVE_CONFUSION, MOVE_DOUBLE_TEAM, MOVE_TELEPORT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_SHADOW_BALL, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_MOONBLAST, MOVE_FOCUS_BLAST, MOVE_CALM_MIND)
        },
        // 7. Meditite -> Medicham.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MEDITITE,
                33, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BIDE, MOVE_MEDITATE, MOVE_CONFUSION, MOVE_DETECT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_ZEN_HEADBUTT, MOVE_ICE_PUNCH, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_ZEN_HEADBUTT, MOVE_ICE_PUNCH, MOVE_FAKE_OUT)
        },
        // 8. Spoink -> Grumpig.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPOINK,
                33, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SPLASH, MOVE_PSYWAVE, MOVE_ODOR_SLEUTH, MOVE_PSYBEAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_FOCUS_BLAST, MOVE_SHADOW_BALL, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_FOCUS_BLAST, MOVE_SHADOW_BALL, MOVE_CALM_MIND)
        },
        // 9. Chingling -> Chimecho.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CHINGLING,
                33, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WRAP, MOVE_GROWL, MOVE_ASTONISH, MOVE_CONFUSION),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_HEAL_BELL, MOVE_WISH, MOVE_PROTECT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_HEAL_BELL, MOVE_WISH, MOVE_PROTECT)
        },
        // 10. Bronzor -> Bronzong.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BRONZOR,
                33, // Level
                23, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_CONFUSION, MOVE_HYPNOSIS, MOVE_IMPRISON),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GYRO_BALL, MOVE_PSYCHIC, MOVE_STEALTH_ROCK, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GYRO_BALL, MOVE_EARTHQUAKE, MOVE_STEALTH_ROCK, MOVE_TOXIC)
        },
        // 11. Solosis -> Reuniclus.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SOLOSIS,
                33, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_PSYWAVE, MOVE_REFLECT, MOVE_ROLLOUT, MOVE_SNATCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_TRICK_ROOM)
        },
        // 12. Beldum -> Metagross.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BELDUM,
                33, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TAKE_DOWN, MOVE_IRON_DEFENSE, MOVE_ZEN_HEADBUTT, MOVE_MAGNET_RISE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_METEOR_MASH, MOVE_ZEN_HEADBUTT, MOVE_EARTHQUAKE, MOVE_BULLET_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_METEOR_MASH, MOVE_EARTHQUAKE, MOVE_ZEN_HEADBUTT, MOVE_BULLET_PUNCH)
        },
        // ACE Alakazam.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABRA,
                36, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TELEPORT, MOVE_CONFUSION, MOVE_KINESIS, MOVE_HIDDEN_POWER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_ENERGY_BALL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_DAZZLING_GLEAM)
        },
        // ACE Gallade.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RALTS,
                36, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CONFUSION, MOVE_DOUBLE_TEAM, MOVE_TELEPORT, MOVE_DRAINING_KISS),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_PSYCHO_CUT, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_PSYCHO_CUT, MOVE_KNOCK_OFF, MOVE_SHADOW_SNEAK)
        },
        // ACE Slowking.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLOWPOKE,
                36, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CURSE, MOVE_WATER_GUN, MOVE_YAWN, MOVE_CONFUSION),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_FLAMETHROWER)
        },
        // ACE Metagross.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BELDUM,
                36, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TAKE_DOWN, MOVE_METAL_CLAW, MOVE_ZEN_HEADBUTT, MOVE_SCARY_FACE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_METEOR_MASH, MOVE_ZEN_HEADBUTT, MOVE_EARTHQUAKE, MOVE_BULLET_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_METEOR_MASH, MOVE_EARTHQUAKE, MOVE_ICE_PUNCH, MOVE_BULLET_PUNCH)
        }
    }
};

  // ======================================================//
 // - KKKK50 - Boss Battles - GYM LEADER: BLAINE
// ======================================================//
const struct BossRosterPool gBlaineBossPool = {
    .pool = {
        // 1. Growlithe -> Arcanine.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GROWLITHE,
                36, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_LEER, MOVE_ROAR),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT)
        },
        // 2. Ponyta -> Rapidash.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PONYTA,
                36, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_TAIL_WHIP, MOVE_GROWL, MOVE_STOMP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_WILD_CHARGE, MOVE_HIGH_HORSEPOWER, MOVE_MORNING_SUN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_WILD_CHARGE, MOVE_HIGH_HORSEPOWER, MOVE_SWORDS_DANCE)
        },
        // 3. Magmar -> Magmortar.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGMAR,
                36, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_LEER, MOVE_SMOG, MOVE_FIRE_SPIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_PSYCHIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_PSYCHIC)
        },
        // 4. Vulpix -> Ninetales.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VULPIX,
                36, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK, MOVE_WILL_O_WISP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLAMETHROWER, MOVE_ENERGY_BALL, MOVE_WILL_O_WISP, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_SOLAR_BEAM, MOVE_WILL_O_WISP, MOVE_NASTY_PLOT)
        },
        // 5. Numel -> Camerupt.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NUMEL,
                36, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_TACKLE, MOVE_GROWL, MOVE_MAGNITUDE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_LAVA_PLUME, MOVE_ROCK_SLIDE, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_FIRE_BLAST, MOVE_STONE_EDGE, MOVE_STEALTH_ROCK)
        },
        // 6. Slugma -> Magcargo.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLUGMA,
                36, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_YAWN, MOVE_SMOG, MOVE_EMBER, MOVE_ROCK_THROW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK, MOVE_RECOVER)
        },
        // 7. Torkoal.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TORKOAL,
                36, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_HEAT_ROCK,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_SMOG, MOVE_WITHDRAW, MOVE_RAPID_SPIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_LAVA_PLUME, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ERUPTION, MOVE_SOLAR_BEAM, MOVE_EARTH_POWER, MOVE_STEALTH_ROCK)
        },
        // 8. Houndour -> Houndoom.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HOUNDOUR,
                36, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEER, MOVE_EMBER, MOVE_HOWL, MOVE_SMOG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_FLAMETHROWER, MOVE_SLUDGE_BOMB, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_FIRE_BLAST, MOVE_SLUDGE_BOMB, MOVE_NASTY_PLOT)
        },
        // 9. Magby -> Magmortar.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGBY,
                36, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_LEER, MOVE_SMOKESCREEN, MOVE_FAINT_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_HIDDEN_POWER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_PSYCHIC)
        },
        // 10. Flareon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FLAREON,
                36, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_TOXIC_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_FACADE, MOVE_SUPERPOWER, MOVE_QUICK_ATTACK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_FACADE, MOVE_SUPERPOWER, MOVE_QUICK_ATTACK)
        },
        // 11. Darumaka -> Darmanitan.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DARUMAKA,
                36, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_ROLLOUT, MOVE_INCINERATE, MOVE_RAGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_ROCK_SLIDE, MOVE_U_TURN, MOVE_EARTHQUAKE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_ROCK_SLIDE, MOVE_U_TURN, MOVE_EARTHQUAKE)
        },
        // 12. Litwick -> Chandelure.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LITWICK,
                36, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_ASTONISH, MOVE_MINIMIZE, MOVE_SMOG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_ENERGY_BALL, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FIRE_BLAST, MOVE_ENERGY_BALL, MOVE_TRICK)
        },
        // ACE Arcanine.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GROWLITHE,
                39, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_ODOR_SLEUTH, MOVE_ROAR),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_MORNING_SUN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT)
        },
        // ACE Magmortar.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGBY,
                39, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_LEER, MOVE_SMOG, MOVE_SMOKESCREEN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_PSYCHIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FIRE_BLAST, MOVE_THUNDERBOLT, MOVE_FOCUS_BLAST, MOVE_PSYCHIC)
        },
        // ACE Rapidash.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PONYTA,
                39, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_GROWL, MOVE_TAIL_WHIP, MOVE_FLAME_WHEEL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_WILD_CHARGE, MOVE_DRILL_RUN, MOVE_MORNING_SUN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_WILD_CHARGE, MOVE_HIGH_HORSEPOWER, MOVE_SWORDS_DANCE)
        },
        // ACE Camerupt.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NUMEL,
                39, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_MAGNITUDE, MOVE_FOCUS_ENERGY, MOVE_TAKE_DOWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_LAVA_PLUME, MOVE_ROCK_SLIDE, MOVE_YAWN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_FIRE_BLAST, MOVE_STONE_EDGE, MOVE_YAWN)
        }
    }
};

  // ======================================================//
 // - KKKK51 - Boss Battles - TEAM BOSS: GIOVANNI
// ======================================================//
const struct BossRosterPool gGiovanniBossPool = {
    .pool = {
        // 1. Rhyhorn -> Rhyperior.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RHYHORN,
                30, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HORN_ATTACK, MOVE_STOMP, MOVE_FURY_ATTACK, MOVE_SCARY_FACE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRILL_RUN, MOVE_ROCK_BLAST, MOVE_MEGAHORN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_MEGAHORN, MOVE_ICE_PUNCH)
        },
        // 2. Nidoran-M -> Nidoking.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NIDORAN_M,
                30, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEER, MOVE_POISON_STING, MOVE_DOUBLE_KICK, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_THUNDERBOLT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_FLAMETHROWER)
        },
        // 3. Nidoran-F -> Nidoqueen.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NIDORAN_F,
                30, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_BLACK_SLUDGE,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_GROWL, MOVE_SCRATCH, MOVE_TAIL_WHIP, MOVE_DOUBLE_KICK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_BOMB, MOVE_ICE_BEAM, MOVE_STEALTH_ROCK)
        },
        // 4. Diglett -> Dugtrio.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DIGLETT,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_SAND_ATTACK, MOVE_GROWL, MOVE_ASTONISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_SUCKER_PUNCH, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_SUCKER_PUNCH, MOVE_AERIAL_ACE)
        },
        // 5. Cubone -> Marowak.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CUBONE,
                30, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_THICK_CLUB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BONE_CLUB, MOVE_GROWL, MOVE_TAIL_WHIP, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BONEMERANG, MOVE_ROCK_SLIDE, MOVE_KNOCK_OFF, MOVE_FIRE_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_KNOCK_OFF, MOVE_FIRE_PUNCH)
        },
        // 6. Sandshrew -> Sandslash.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SANDSHREW,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_DEFENSE_CURL, MOVE_SAND_ATTACK, MOVE_POISON_STING),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE)
        },
        // 7. Phanpy -> Donphan.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PHANPY,
                30, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_GROWL, MOVE_DEFENSE_CURL, MOVE_FLAIL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_KNOCK_OFF, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_KNOCK_OFF, MOVE_RAPID_SPIN)
        },
        // 8. Trapinch -> Flygon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TRAPINCH,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_SAND_ATTACK, MOVE_FAINT_ATTACK, MOVE_BIDE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_U_TURN, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_U_TURN, MOVE_DRAGON_DANCE)
        },
        // 9. Gible -> Garchomp.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GIBLE,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_DRAGON_RAGE, MOVE_SANDSTORM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE)
        },
        // 10. Kangaskhan.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KANGASKHAN,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_COMET_PUNCH, MOVE_LEER, MOVE_BITE, MOVE_TAIL_WHIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_SUCKER_PUNCH, MOVE_EARTHQUAKE, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DOUBLE_EDGE, MOVE_SUCKER_PUNCH, MOVE_EARTHQUAKE, MOVE_FAKE_OUT)
        },
        // 11. Meowth -> Persian.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MEOWTH,
                30, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_GROWL, MOVE_BITE, MOVE_PAY_DAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FAKE_OUT, MOVE_KNOCK_OFF, MOVE_U_TURN, MOVE_PLAY_ROUGH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FAKE_OUT, MOVE_KNOCK_OFF, MOVE_U_TURN, MOVE_PLAY_ROUGH)
        },
        // 12. Hippopotas -> Hippowdon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HIPPOPOTAS,
                30, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_BITE, MOVE_YAWN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_SLACK_OFF, MOVE_STEALTH_ROCK, MOVE_WHIRLWIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_SLACK_OFF, MOVE_STEALTH_ROCK, MOVE_TOXIC)
        },
        // ACE Rhyperior.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RHYHORN,
                35, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HORN_ATTACK, MOVE_STOMP, MOVE_ROCK_BLAST, MOVE_SCARY_FACE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRILL_RUN, MOVE_ROCK_BLAST, MOVE_MEGAHORN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_MEGAHORN, MOVE_ICE_PUNCH)
        },
        // ACE Nidoking.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NIDORAN_M,
                35, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POISON_STING, MOVE_DOUBLE_KICK, MOVE_HORN_ATTACK, MOVE_HELPING_HAND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_THUNDERBOLT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_FLAMETHROWER)
        },
        // ACE Kangaskhan.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_KANGASKHAN,
                35, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_COMET_PUNCH, MOVE_RAGE, MOVE_BITE, MOVE_TAIL_WHIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FAKE_OUT, MOVE_DOUBLE_EDGE, MOVE_SUCKER_PUNCH, MOVE_EARTHQUAKE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FAKE_OUT, MOVE_DOUBLE_EDGE, MOVE_SUCKER_PUNCH, MOVE_POWER_UP_PUNCH)
        },
        // ACE Garchomp.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GIBLE,
                35, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_TAKE_DOWN, MOVE_SANDSTORM, MOVE_SAND_TOMB),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_DRAGON_CLAW, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK52 - Boss Battles - ELITE FOUR: LORELEI
// ======================================================//
const struct BossRosterPool gLoreleiBossPool = {
    .pool = {
        // 1. Seel -> Dewgong.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SEEL,
                48, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HEADBUTT, MOVE_GROWL, MOVE_WATER_GUN, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_REST, MOVE_SLEEP_TALK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_ENCORE, MOVE_REST)
        },
        // 2. Shellder -> Cloyster.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHELLDER,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ICICLE_SPEAR, MOVE_SUPERSONIC),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_RAZOR_SHELL, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_HYDRO_PUMP, MOVE_SHELL_SMASH)
        },
        // 3. Slowpoke -> Slowbro.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLOWPOKE,
                48, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CURSE, MOVE_YAWN, MOVE_WATER_GUN, MOVE_CONFUSION),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_SLACK_OFF, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_SLACK_OFF, MOVE_PSYCHIC)
        },
        // 4. Jynx.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_JYNX,
                48, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_LICK, MOVE_LOVELY_KISS, MOVE_POWDER_SNOW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_PSYCHIC, MOVE_FOCUS_BLAST, MOVE_LOVELY_KISS),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_PSYCHIC, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT)
        },
        // 5. Lapras.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LAPRAS,
                48, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_GROWL, MOVE_SING, MOVE_MIST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_FREEZE_DRY, MOVE_THUNDERBOLT, MOVE_TOXIC)
        },
        // 6. Sneasel -> Weavile.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SNEASEL,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_LEER, MOVE_TAUNT, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_SWORDS_DANCE)
        },
        // 7. Swinub -> Mamoswine.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SWINUB,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_ODOR_SLEUTH, MOVE_MUD_SPORT, MOVE_POWDER_SNOW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_ROCK_SLIDE, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_STONE_EDGE)
        },
        // 8. Spheal -> Walrein.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPHEAL,
                48, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_GROWL, MOVE_WATER_GUN, MOVE_ROLLOUT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_TOXIC, MOVE_PROTECT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_TOXIC, MOVE_PROTECT)
        },
        // 9. Snorunt -> Froslass.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SNORUNT,
                48, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_LEER, MOVE_DOUBLE_TEAM, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_SHADOW_BALL, MOVE_THUNDER_WAVE, MOVE_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_SPIKES)
        },
        // 10. Vanillite -> Vanilluxe.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_VANILLITE,
                48, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_HARDEN, MOVE_ASTONISH, MOVE_UPROAR),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_FREEZE_DRY, MOVE_FLASH_CANNON, MOVE_AUTOTOMIZE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BLIZZARD, MOVE_FREEZE_DRY, MOVE_FLASH_CANNON, MOVE_AUTOTOMIZE)
        },
        // 11. Cubchoo -> Beartic.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CUBCHOO,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POWDER_SNOW, MOVE_GROWL, MOVE_BIDE, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_SUPERPOWER, MOVE_AQUA_JET, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_CRASH, MOVE_CLOSE_COMBAT, MOVE_AQUA_JET, MOVE_SWORDS_DANCE)
        },
        // 12. Glaceon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GLACEON,
                48, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK, MOVE_ICY_WIND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_SHADOW_BALL, MOVE_FREEZE_DRY, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICE_BEAM, MOVE_SHADOW_BALL, MOVE_FREEZE_DRY, MOVE_WISH)
        },
        // ACE Cloyster.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHELLDER,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_WITHDRAW, MOVE_ICICLE_SPEAR, MOVE_LEER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_RAZOR_SHELL, MOVE_SHELL_SMASH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ICICLE_SPEAR, MOVE_ROCK_BLAST, MOVE_HYDRO_PUMP, MOVE_SHELL_SMASH)
        },
        // ACE Lapras.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LAPRAS,
                52, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WATER_GUN, MOVE_GROWL, MOVE_SING, MOVE_BODY_SLAM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SURF, MOVE_ICE_BEAM, MOVE_THUNDERBOLT, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_FREEZE_DRY, MOVE_THUNDERBOLT, MOVE_SHEER_COLD)
        },
        // ACE Weavile.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SNEASEL,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_LEER, MOVE_QUICK_ATTACK, MOVE_FAINT_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_LOW_KICK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_SWORDS_DANCE)
        },
        // ACE Mamoswine.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SWINUB,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_MUD_SLAP, MOVE_POWDER_SNOW, MOVE_ENDURE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ICE_SHARD, MOVE_ROCK_SLIDE, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_ICICLE_CRASH, MOVE_ICE_SHARD, MOVE_STONE_EDGE)
        }
    }
};

  // ======================================================//
 // - KKKK53 - Boss Battles - ELITE FOUR: BRUNO
// ======================================================//
const struct BossRosterPool gBrunoKantoBossPool = {
    .pool = {
        // 1. Machop -> Machamp.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MACHOP,
                48, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LOW_KICK, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_KARATE_CHOP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DYNAMIC_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_STONE_EDGE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_STONE_EDGE)
        },
        // 2. Hitmonlee.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HITMONLEE,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_DOUBLE_KICK, MOVE_MEDITATE, MOVE_ROLLING_KICK, MOVE_JUMP_KICK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_RAPID_SPIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_RAPID_SPIN)
        },
        // 3. Hitmonchan.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HITMONCHAN,
                48, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_COMET_PUNCH, MOVE_AGILITY, MOVE_PURSUIT, MOVE_MACH_PUNCH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_ICE_PUNCH, MOVE_THUNDER_PUNCH, MOVE_MACH_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_ICE_PUNCH, MOVE_THUNDER_PUNCH, MOVE_MACH_PUNCH)
        },
        // 4. Onix -> Steelix.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ONIX,
                48, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BIND, MOVE_SCREECH, MOVE_ROCK_THROW, MOVE_HARDEN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM, MOVE_STEALTH_ROCK, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_HEAVY_SLAM, MOVE_STONE_EDGE, MOVE_CURSE)
        },
        // 5. Tyrogue -> Hitmontop.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TYROGUE,
                48, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_HELPING_HAND, MOVE_FAKE_OUT, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_SUCKER_PUNCH, MOVE_RAPID_SPIN, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_SUCKER_PUNCH, MOVE_RAPID_SPIN, MOVE_TRIPLE_AXEL)
        },
        // 6. Makuhita -> Hariyama.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAKUHITA,
                48, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_FOCUS_ENERGY, MOVE_SAND_ATTACK, MOVE_ARM_THRUST),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_STONE_EDGE)
        },
        // 7. Meditite -> Medicham.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MEDITITE,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BIDE, MOVE_MEDITATE, MOVE_CONFUSION, MOVE_DETECT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_ZEN_HEADBUTT, MOVE_ICE_PUNCH, MOVE_FAKE_OUT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_ZEN_HEADBUTT, MOVE_ICE_PUNCH, MOVE_FAKE_OUT)
        },
        // 8. Timburr -> Conkeldurr.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TIMBURR,
                48, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_BIDE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_MACH_PUNCH, MOVE_KNOCK_OFF, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_MACH_PUNCH, MOVE_KNOCK_OFF, MOVE_ICE_PUNCH)
        },
        // 9. Scraggy -> Scrafty.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SCRAGGY,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEER, MOVE_HEADBUTT, MOVE_SAND_ATTACK, MOVE_FAINT_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_POISON_JAB, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_IRON_HEAD, MOVE_DRAGON_DANCE)
        },
        // 10. Mienfoo -> Mienshao.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MIENFOO,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_MEDITATE, MOVE_DETECT, MOVE_FAKE_OUT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_STONE_EDGE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_STONE_EDGE)
        },
        // 11. Passimian.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PASSIMIAN,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_LEER, MOVE_ROCK_SMASH, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_EARTHQUAKE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_GUNK_SHOT)
        },
        // 12. Hawlucha.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HAWLUCHA,
                48, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_DETECT, MOVE_TACKLE, MOVE_HONE_CLAWS, MOVE_KARATE_CHOP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_ACROBATICS, MOVE_HIGH_JUMP_KICK, MOVE_ROOST, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_ACROBATICS, MOVE_CLOSE_COMBAT, MOVE_ROOST, MOVE_SWORDS_DANCE)
        },
        // ACE Machamp.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MACHOP,
                52, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LOW_KICK, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_SEISMIC_TOSS),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DYNAMIC_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_ICE_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_STONE_EDGE)
        },
        // ACE Hitmonlee.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HITMONLEE,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_DOUBLE_KICK, MOVE_MEDITATE, MOVE_JUMP_KICK, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_POISON_JAB),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HIGH_JUMP_KICK, MOVE_KNOCK_OFF, MOVE_STONE_EDGE, MOVE_RAPID_SPIN)
        },
        // ACE Conkeldurr.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TIMBURR,
                52, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_POUND, MOVE_LEER, MOVE_LOW_KICK, MOVE_ROCK_THROW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_MACH_PUNCH, MOVE_KNOCK_OFF, MOVE_BULK_UP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRAIN_PUNCH, MOVE_MACH_PUNCH, MOVE_KNOCK_OFF, MOVE_STONE_EDGE)
        },
        // ACE Lucario.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RIOLU,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_FORESIGHT, MOVE_ENDURE, MOVE_COUNTER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_EXTREME_SPEED, MOVE_BULLET_PUNCH, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_EXTREME_SPEED, MOVE_METEOR_MASH, MOVE_SWORDS_DANCE)
        }
    }
};

  // ======================================================//
 // - KKKK54 - Boss Battles - ELITE FOUR: AGATHA
// ======================================================//
const struct BossRosterPool gAgathaBossPool = {
    .pool = {
        // 1. Gastly -> Gengar.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GASTLY,
                50, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LICK, MOVE_SPITE, MOVE_MEAN_LOOK, MOVE_CURSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_FOCUS_BLAST, MOVE_WILL_O_WISP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_SLUDGE_WAVE, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT)
        },
        // 2. Misdreavus -> Mismagius.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MISDREAVUS,
                50, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_GROWL, MOVE_PSYWAVE, MOVE_SPITE, MOVE_ASTONISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_MOONBLAST, MOVE_THUNDERBOLT, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_MOONBLAST, MOVE_THUNDERBOLT, MOVE_NASTY_PLOT)
        },
        // 3. Duskull -> Dusknoir.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DUSKULL,
                50, // Level
                8, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEER, MOVE_NIGHT_SHADE, MOVE_DISABLE, MOVE_ASTONISH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_SNEAK, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POLTERGEIST, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_EARTHQUAKE)
        },
        // 4. Shuppet -> Banette.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SHUPPET,
                50, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_SCREECH, MOVE_NIGHT_SHADE, MOVE_CURSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_CLAW, MOVE_KNOCK_OFF, MOVE_WILL_O_WISP, MOVE_SUCKER_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_POLTERGEIST, MOVE_KNOCK_OFF, MOVE_WILL_O_WISP, MOVE_DESTINY_BOND)
        },
        // 5. Sableye.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SABLEYE,
                50, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEER, MOVE_SCRATCH, MOVE_FORESIGHT, MOVE_NIGHT_SHADE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_WILL_O_WISP, MOVE_RECOVER, MOVE_PROTECT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_KNOCK_OFF, MOVE_WILL_O_WISP, MOVE_RECOVER, MOVE_FOUL_PLAY)
        },
        // 6. Spiritomb.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SPIRITOMB,
                50, // Level
                20, // Nature
                0, // Ability
                0, // 1st EV
                4), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CURSE, MOVE_PURSUIT, MOVE_CONFUSE_RAY, MOVE_SPITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_DARK_PULSE, MOVE_WILL_O_WISP, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_DARK_PULSE, MOVE_WILL_O_WISP, MOVE_FOUL_PLAY)
        },
        // 7. Litwick -> Chandelure.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LITWICK,
                50, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_ASTONISH, MOVE_MINIMIZE, MOVE_SMOG),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_ENERGY_BALL, MOVE_CALM_MIND),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FIRE_BLAST, MOVE_ENERGY_BALL, MOVE_TRICK)
        },
        // 8. Frillish -> Jellicent.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_FRILLISH,
                50, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_WATER_SPORT, MOVE_ABSORB, MOVE_NIGHT_SHADE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_RECOVER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_RECOVER)
        },
        // 9. Yamask -> Cofagrigus.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_YAMASK,
                50, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_PROTECT, MOVE_DISABLE, MOVE_HAZE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_TOXIC_SPIKES),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_WILL_O_WISP, MOVE_PAIN_SPLIT, MOVE_HEX)
        },
        // 10. Phantump -> Trevenant.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PHANTUMP,
                50, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_CONFUSE_RAY, MOVE_ASTONISH, MOVE_GROWTH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WOOD_HAMMER, MOVE_SHADOW_CLAW, MOVE_HORN_LEECH, MOVE_WILL_O_WISP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WOOD_HAMMER, MOVE_POLTERGEIST, MOVE_HORN_LEECH, MOVE_ROCK_SLIDE)
        },
        // 11. Honedge -> Aegislash.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HONEDGE,
                50, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SWORDS_DANCE, MOVE_FURY_CUTTER, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_SNEAK, MOVE_SACRED_SWORD, MOVE_IRON_HEAD, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_SNEAK, MOVE_SACRED_SWORD, MOVE_IRON_HEAD, MOVE_KINGS_SHIELD)
        },
        // 12. Mimikyu.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MIMIKYU,
                50, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SPLASH, MOVE_SCRATCH, MOVE_ASTONISH, MOVE_COPYCAT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PLAY_ROUGH, MOVE_SHADOW_CLAW, MOVE_SHADOW_SNEAK, MOVE_SWORDS_DANCE)
        },
        // ACE Gengar.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GASTLY,
                54, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LICK, MOVE_HYPNOSIS, MOVE_MEAN_LOOK, MOVE_CURSE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_SLUDGE_BOMB, MOVE_FOCUS_BLAST, MOVE_THUNDERBOLT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_SLUDGE_WAVE, MOVE_FOCUS_BLAST, MOVE_NASTY_PLOT)
        },
        // ACE Mismagius.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MISDREAVUS,
                54, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_GROWL, MOVE_PSYWAVE, MOVE_ASTONISH, MOVE_CONFUSE_RAY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_MOONBLAST, MOVE_THUNDERBOLT, MOVE_NASTY_PLOT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_MOONBLAST, MOVE_ENERGY_BALL, MOVE_NASTY_PLOT)
        },
        // ACE Chandelure.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_LITWICK,
                54, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_ASTONISH, MOVE_SMOG, MOVE_FIRE_SPIN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLAMETHROWER, MOVE_ENERGY_BALL, MOVE_WILL_O_WISP),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FIRE_BLAST, MOVE_ENERGY_BALL, MOVE_TRICK)
        },
        // ACE Aegislash.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HONEDGE,
                54, // Level
                17, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SWORDS_DANCE, MOVE_FURY_CUTTER, MOVE_METAL_SOUND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLASH_CANNON, MOVE_KINGS_SHIELD, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_FLASH_CANNON, MOVE_KINGS_SHIELD, MOVE_SUBSTITUTE)
        }
    }
};

  // ======================================================//
 // - KKKK55 - Boss Battles - ELITE FOUR: LANCE
// ======================================================//
const struct BossRosterPool gLanceKantoBossPool = {
    .pool = {
        // 1. Dratini -> Dragonite.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DRATINI,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WRAP, MOVE_LEER, MOVE_THUNDER_WAVE, MOVE_TWISTER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE)
        },
        // 2. Horsea -> Kingdra.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_HORSEA,
                52, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BUBBLE, MOVE_SMOKESCREEN, MOVE_LEER, MOVE_WATER_GUN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_ICE_BEAM, MOVE_RAIN_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_DRACO_METEOR, MOVE_ICE_BEAM, MOVE_HURRICANE)
        },
        // 3. Magikarp -> Gyarados.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGIKARP,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SPLASH, MOVE_TACKLE, MOVE_FLAIL, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG, MOVE_DRAGON_DANCE)
        },
        // 4. Aerodactyl.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_AERODACTYL,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WING_ATTACK, MOVE_AGILITY, MOVE_BITE, MOVE_SUPERSONIC),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_DUAL_WINGBEAT, MOVE_EARTHQUAKE, MOVE_ROOST)
        },
        // 5. Bagon -> Salamence.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BAGON,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_RAGE, MOVE_BITE, MOVE_LEER, MOVE_HEADBUTT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_DUAL_WINGBEAT, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_FIRE_FANG, MOVE_DRAGON_DANCE)
        },
        // 6. Trapinch -> Flygon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_TRAPINCH,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_SAND_ATTACK, MOVE_FAINT_ATTACK, MOVE_BIDE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_U_TURN, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_U_TURN, MOVE_STONE_EDGE)
        },
        // 7. Gible -> Garchomp.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GIBLE,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_DRAGON_RAGE, MOVE_SANDSTORM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE)
        },
        // 8. Axew -> Haxorus.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_AXEW,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_LEER, MOVE_ASSURANCE, MOVE_DRAGON_RAGE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_POISON_JAB, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_POISON_JAB, MOVE_DRAGON_DANCE)
        },
        // 9. Deino -> Hydreigon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DEINO,
                52, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_DRAGON_RAGE, MOVE_FOCUS_ENERGY, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_DRACO_METEOR, MOVE_FLAMETHROWER, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_DRACO_METEOR, MOVE_FLAMETHROWER, MOVE_FLASH_CANNON)
        },
        // 10. Goomy -> Goodra.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GOOMY,
                52, // Level
                15, // Nature
                0, // Ability
                0, // 1st EV
                3), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_BUBBLE, MOVE_ABSORB, MOVE_PROTECT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRACO_METEOR, MOVE_SLUDGE_BOMB, MOVE_FIRE_BLAST, MOVE_THUNDERBOLT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DRACO_METEOR, MOVE_SLUDGE_BOMB, MOVE_FIRE_BLAST, MOVE_THUNDERBOLT)
        },
        // 11. Jangmo-o -> Kommo-o.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_JANGMO_O,
                52, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_LEER, MOVE_BIDE, MOVE_SKY_UPPERCUT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_OUTRAGE, MOVE_POISON_JAB, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_CLANGING_SCALES, MOVE_POISON_JAB, MOVE_DRAGON_DANCE)
        },
        // 12. Dreepy -> Dragapult.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DREEPY,
                52, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_SCARF,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_ASTONISH, MOVE_INFESTATION, MOVE_QUICK_ATTACK, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_DRACO_METEOR, MOVE_U_TURN, MOVE_FLAMETHROWER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SHADOW_BALL, MOVE_DRACO_METEOR, MOVE_U_TURN, MOVE_FLAMETHROWER)
        },
        // ACE Dragonite.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DRATINI,
                56, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_WRAP, MOVE_LEER, MOVE_THUNDER_WAVE, MOVE_TWISTER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_EXTREME_SPEED, MOVE_FIRE_PUNCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_EXTREME_SPEED, MOVE_DRAGON_DANCE)
        },
        // ACE Salamence.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BAGON,
                56, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_RAGE, MOVE_BITE, MOVE_LEER, MOVE_EMBER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_DUAL_WINGBEAT, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_OUTRAGE, MOVE_EARTHQUAKE, MOVE_FLARE_BLITZ, MOVE_DRAGON_DANCE)
        },
        // ACE Garchomp.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GIBLE,
                56, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_TAKE_DOWN, MOVE_SANDSTORM),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_OUTRAGE, MOVE_STONE_EDGE, MOVE_SWORDS_DANCE)
        },
        // ACE Hydreigon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_DEINO,
                56, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_DRAGON_RAGE, MOVE_FOCUS_ENERGY, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_DRACO_METEOR, MOVE_FLAMETHROWER, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_DARK_PULSE, MOVE_DRACO_METEOR, MOVE_FIRE_BLAST, MOVE_FLASH_CANNON)
        }
    }
};

  // ======================================================//
 // - KKKK56 - Boss Battles - RIVAL: BLUE
// ======================================================//
const struct BossRosterPool gRivalKantoBossPool = {
    .pool = {
        // 1. Pidgey -> Pidgeot.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PIDGEY,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_GUST, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_HEAT_WAVE, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BRAVE_BIRD, MOVE_U_TURN, MOVE_HEAT_WAVE, MOVE_ROOST)
        },
        // 2. Rattata -> Raticate.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RATTATA,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_QUICK_ATTACK, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FACADE, MOVE_SUCKER_PUNCH, MOVE_U_TURN, MOVE_QUICK_ATTACK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FACADE, MOVE_SUCKER_PUNCH, MOVE_U_TURN, MOVE_ENDEAVOR)
        },
        // 3. Abra -> Alakazam.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABRA,
                18, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TELEPORT, MOVE_CONFUSION, MOVE_HIDDEN_POWER, MOVE_FLASH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_ENERGY_BALL, MOVE_DAZZLING_GLEAM),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_ENERGY_BALL)
        },
        // 4. Growlithe -> Arcanine.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GROWLITHE,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ROAR, MOVE_EMBER, MOVE_LEER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_MORNING_SUN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT)
        },
        // 5. Exeggcute -> Exeggutor.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_EXEGGCUTE,
                18, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BARRAGE, MOVE_HYPNOSIS, MOVE_REFLECT, MOVE_LEECH_SEED),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_GIGA_DRAIN, MOVE_SLEEP_POWDER, MOVE_LEECH_SEED),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_LEAF_STORM, MOVE_SLEEP_POWDER, MOVE_TRICK_ROOM)
        },
        // 6. Magikarp -> Gyarados.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGIKARP,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SPLASH, MOVE_TACKLE, MOVE_FLAIL, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_ICE_FANG, MOVE_CRUNCH, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_DRAGON_DANCE)
        },
        // 7. Munchlax -> Snorlax.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MUNCHLAX,
                18, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_METRONOME, MOVE_ODOR_SLEUTH, MOVE_TACKLE, MOVE_DEFENSE_CURL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_REST, MOVE_SLEEP_TALK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_CURSE, MOVE_REST)
        },
        // 8. Kadabra line (Alakazam).
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABRA,
                18, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_FOCUS_SASH,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TELEPORT, MOVE_CONFUSION, MOVE_KINESIS, MOVE_HIDDEN_POWER),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_ENERGY_BALL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_DAZZLING_GLEAM)
        },
        // 9. Rhyhorn -> Rhydon.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RHYHORN,
                18, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HORN_ATTACK, MOVE_STOMP, MOVE_TAIL_WHIP, MOVE_FURY_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DRILL_RUN, MOVE_ROCK_BLAST, MOVE_MEGAHORN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_MEGAHORN, MOVE_ICE_PUNCH)
        },
        // 10. Arcanine line.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GROWLITHE,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_CHOICE_BAND,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_EMBER, MOVE_BITE, MOVE_ODOR_SLEUTH, MOVE_HELPING_HAND),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_CRUNCH, MOVE_CLOSE_COMBAT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT)
        },
        // 11. Scyther -> Scizor.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SCYTHER,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_U_TURN, MOVE_AERIAL_ACE, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BULLET_PUNCH, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE)
        },
        // 12. Electabuzz -> Electivire.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ELECTABUZZ,
                18, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_LEER, MOVE_THUNDER_SHOCK, MOVE_LOW_KICK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_THUNDER_PUNCH, MOVE_ICE_PUNCH, MOVE_CROSS_CHOP, MOVE_VOLT_SWITCH),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_ICE_PUNCH, MOVE_EARTHQUAKE, MOVE_CROSS_CHOP)
        },
        // 13. Machop -> Machamp.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MACHOP,
                18, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LOW_KICK, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_KARATE_CHOP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DYNAMIC_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_ROCK_SLIDE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_STONE_EDGE)
        },
        // ACE Bulbasaur line. Slot 13.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BULBASAUR,
                20, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_GROWL, MOVE_LEECH_SEED, MOVE_VINE_WHIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_SLEEP_POWDER, MOVE_LEECH_SEED),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_EARTHQUAKE, MOVE_SYNTHESIS)
        },
        // ACE Charmander line. Slot 14.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CHARMANDER,
                20, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_GROWL, MOVE_EMBER, MOVE_SMOKESCREEN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_DRAGON_DANCE, MOVE_EARTHQUAKE, MOVE_ROOST)
        },
        // ACE Squirtle line. Slot 15.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SQUIRTLE,
                20, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_WATER_GUN, MOVE_WITHDRAW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RAPID_SPIN, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_RAPID_SPIN, MOVE_SHELL_SMASH)
        }
    }
};

  // ======================================================//
 // - KKKK57 - Boss Battles - CHAMPION: BLUE
// ======================================================//
const struct BossRosterPool gChampionKantoBossPool = {
    .pool = {
        // 1. Pidgey -> Pidgeot.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_PIDGEY,
                50, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_SAND_ATTACK, MOVE_GUST, MOVE_QUICK_ATTACK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_HEAT_WAVE, MOVE_U_TURN, MOVE_ROOST),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HURRICANE, MOVE_HEAT_WAVE, MOVE_U_TURN, MOVE_ROOST)
        },
        // 2. Abra -> Alakazam.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ABRA,
                50, // Level
                10, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TELEPORT, MOVE_CONFUSION, MOVE_HIDDEN_POWER, MOVE_FLASH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_ENERGY_BALL),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_SHADOW_BALL, MOVE_FOCUS_BLAST, MOVE_DAZZLING_GLEAM)
        },
        // 3. Rhyhorn -> Rhydon/Rhyperior.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_RHYHORN,
                50, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_WEAKNESS_POLICY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_HORN_ATTACK, MOVE_STOMP, MOVE_FURY_ATTACK, MOVE_SCARY_FACE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_MEGAHORN, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTHQUAKE, MOVE_STONE_EDGE, MOVE_MEGAHORN, MOVE_ICE_PUNCH)
        },
        // 4. Magikarp -> Gyarados.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MAGIKARP,
                50, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SPLASH, MOVE_TACKLE, MOVE_FLAIL, MOVE_BITE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WATERFALL, MOVE_EARTHQUAKE, MOVE_ICE_FANG, MOVE_DRAGON_DANCE)
        },
        // 5. Growlithe -> Arcanine.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GROWLITHE,
                50, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BITE, MOVE_ROAR, MOVE_EMBER, MOVE_ODOR_SLEUTH),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_EXTREME_SPEED, MOVE_WILD_CHARGE, MOVE_CLOSE_COMBAT)
        },
        // 6. Exeggcute -> Exeggutor.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_EXEGGCUTE,
                50, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_CHOICE_SPECS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_BARRAGE, MOVE_HYPNOSIS, MOVE_REFLECT, MOVE_LEECH_SEED),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_LEAF_STORM, MOVE_SLEEP_POWDER, MOVE_GIGA_DRAIN),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_PSYCHIC, MOVE_LEAF_STORM, MOVE_SLEEP_POWDER, MOVE_TRICK_ROOM)
        },
        // 7. Machop -> Machamp.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MACHOP,
                50, // Level
                3, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_ASSAULT_VEST,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LOW_KICK, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_KARATE_CHOP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_DYNAMIC_PUNCH, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_STONE_EDGE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_CLOSE_COMBAT, MOVE_KNOCK_OFF, MOVE_BULLET_PUNCH, MOVE_STONE_EDGE)
        },
        // 8. Munchlax -> Snorlax.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_MUNCHLAX,
                50, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_METRONOME, MOVE_ODOR_SLEUTH, MOVE_TACKLE, MOVE_DEFENSE_CURL),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_REST, MOVE_CURSE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BODY_SLAM, MOVE_EARTHQUAKE, MOVE_FIRE_PUNCH, MOVE_CURSE)
        },
        // 9. Scyther -> Scizor.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SCYTHER,
                50, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_LEER, MOVE_FOCUS_ENERGY, MOVE_PURSUIT),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_BULLET_PUNCH, MOVE_U_TURN, MOVE_ROOST, MOVE_SWORDS_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_BULLET_PUNCH, MOVE_U_TURN, MOVE_KNOCK_OFF, MOVE_SWORDS_DANCE)
        },
        // 10. Electabuzz -> Electivire.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_ELEKID,
                50, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_QUICK_ATTACK, MOVE_LEER, MOVE_THUNDER_SHOCK, MOVE_LOW_KICK),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_ICE_PUNCH, MOVE_CROSS_CHOP, MOVE_EARTHQUAKE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_WILD_CHARGE, MOVE_ICE_PUNCH, MOVE_EARTHQUAKE, MOVE_CROSS_CHOP)
        },
        // 11. Slowpoke -> Slowbro.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SLOWPOKE,
                50, // Level
                5, // Nature
                0, // Ability
                0, // 1st EV
                2), // 2nd EV
            .heldItem = ITEM_LEFTOVERS,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_CURSE, MOVE_YAWN, MOVE_TACKLE, MOVE_WATER_GUN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_THUNDER_WAVE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_PSYCHIC, MOVE_SLACK_OFF, MOVE_ICE_BEAM)
        },
        // 12. Geodude -> Golem.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_GEODUDE,
                50, // Level
                3, // Nature
                0, // Ability
                0, // 1st EV
                1), // 2nd EV
            .heldItem = ITEM_CUSTAP_BERRY,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_DEFENSE_CURL, MOVE_ROCK_THROW, MOVE_MAGNITUDE),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_EXPLOSION, MOVE_STEALTH_ROCK),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_STONE_EDGE, MOVE_EARTHQUAKE, MOVE_EXPLOSION, MOVE_STEALTH_ROCK)
        },
        // 13. Nidoran-M -> Nidoking.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_NIDORAN_M,
                50, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_LEER, MOVE_POISON_STING, MOVE_DOUBLE_KICK, MOVE_FOCUS_ENERGY),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_THUNDERBOLT),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_EARTH_POWER, MOVE_SLUDGE_WAVE, MOVE_ICE_BEAM, MOVE_FLAMETHROWER)
        },
        // ACE Bulbasaur line. Slot 13.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_BULBASAUR,
                55, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_GROWL, MOVE_LEECH_SEED, MOVE_VINE_WHIP),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_EARTHQUAKE, MOVE_SLEEP_POWDER),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_GIGA_DRAIN, MOVE_SLUDGE_BOMB, MOVE_EARTHQUAKE, MOVE_SYNTHESIS)
        },
        // ACE Charmander line. Slot 14.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_CHARMANDER,
                55, // Level
                13, // Nature
                0, // Ability
                1, // 1st EV
                5), // 2nd EV
            .heldItem = ITEM_LIFE_ORB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_SCRATCH, MOVE_GROWL, MOVE_EMBER, MOVE_SMOKESCREEN),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_DRAGON_CLAW, MOVE_EARTHQUAKE, MOVE_DRAGON_DANCE),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_FLARE_BLITZ, MOVE_DRAGON_DANCE, MOVE_EARTHQUAKE, MOVE_ROOST)
        },
        // ACE Squirtle line. Slot 15.
        {
            .coreData = PACK_BOSS_CORE(SPECIES_SQUIRTLE,
                55, // Level
                15, // Nature
                0, // Ability
                3, // 1st EV
                0), // 2nd EV
            .heldItem = ITEM_WHITE_HERB,
            .moveSetLow = PACK_BOSS_MOVES(MOVE_TACKLE, MOVE_TAIL_WHIP, MOVE_WATER_GUN, MOVE_WITHDRAW),
            .moveSetMid = PACK_BOSS_MOVES(MOVE_SCALD, MOVE_ICE_BEAM, MOVE_RAPID_SPIN, MOVE_TOXIC),
            .moveSetHigh = PACK_BOSS_MOVES(MOVE_HYDRO_PUMP, MOVE_ICE_BEAM, MOVE_AURA_SPHERE, MOVE_SHELL_SMASH)
        }
    }
};
