#ifndef GUARD_CONSTANTS_WILD_FAMILIES_H
#define GUARD_CONSTANTS_WILD_FAMILIES_H

// Habitats. A family can have more than one. Join them with |.
// H_NONE means the family has not been tagged yet.
#define H_NONE          0
#define H_CAVE          (1 << 0)
#define H_HOT           (1 << 1)
#define H_COLD          (1 << 2)
#define H_DARK          (1 << 3)
#define H_SUNNY         (1 << 4)
#define H_WATER         (1 << 5)
#define H_LAND          (1 << 6)
#define H_FOREST        (1 << 7)
#define H_SAFARI        (1 << 8)
#define H_AIR           (1 << 9)
#define H_GRASS         (1 << 10)
#define H_WET           (1 << 11)
#define H_DRY           (1 << 12)
#define H_ROCKY         (1 << 13)
#define H_UNDERWATER    (1 << 14)
#define H_URBAN         (1 << 15)

// Tiers. One per family.
// T_0 means the tier has not been set.
// T_1 through T_4 are the normal wild bands.
// T_5 is a sub-legend, T_6 is a legend, T_7 is a mythical.
#define T_0  0
#define T_1  1
#define T_2  2
#define T_3  3
#define T_4  4
#define T_5  5
#define T_6  6
#define T_7  7

// Type flags. Same idea as habitats: join every type the family has with |.
#define F_NORMAL    (1u << TYPE_NORMAL)
#define F_FIGHTING  (1u << TYPE_FIGHTING)
#define F_FLYING    (1u << TYPE_FLYING)
#define F_POISON    (1u << TYPE_POISON)
#define F_GROUND    (1u << TYPE_GROUND)
#define F_ROCK      (1u << TYPE_ROCK)
#define F_BUG       (1u << TYPE_BUG)
#define F_GHOST     (1u << TYPE_GHOST)
#define F_STEEL     (1u << TYPE_STEEL)
#define F_FIRE      (1u << TYPE_FIRE)
#define F_WATER     (1u << TYPE_WATER)
#define F_GRASS     (1u << TYPE_GRASS)
#define F_ELECTRIC  (1u << TYPE_ELECTRIC)
#define F_PSYCHIC   (1u << TYPE_PSYCHIC)
#define F_ICE       (1u << TYPE_ICE)
#define F_DRAGON    (1u << TYPE_DRAGON)
#define F_DARK      (1u << TYPE_DARK)
#define F_FAIRY     (1u << TYPE_FAIRY)
#define F_STELLAR   (1u << TYPE_STELLAR)

// A same-species form roll. Rolls are 0 through 1023.
// start and end are the first and last roll that still picks that form.
#define WILD_FORM_LAST 1023

struct WildFamilyForm
{
    enum Species species;
    u16 start;
    u16 end;
};

// One stage of a family, and the form pool that belongs only to that stage.
// stage is the species the level check landed on. forms is that stage's pool.
struct WildFamilyStageForms
{
    enum Species stage;
    const struct WildFamilyForm *forms;
};

struct WildFamilyInfo
{
    enum Species spawn;
    u16 habitat;
    u8 tier;
    u32 types;
    const struct WildFamilyForm *forms;
    const struct WildFamilyStageForms *stageForms;
};

// No extra forms. The spawn is the only Pokémon this family sends out.
#define NO_FORMS NULL

// End the list with an empty entry so the roll knows where to stop.
#define FORMS(...) (const struct WildFamilyForm[]){ __VA_ARGS__ { SPECIES_NONE, 0, 0 } }

// One stage and the pool to roll after the level check lands on that species.
#define STAGE(species, formList) { species, formList }

// A family whose stages each have their own form pool.
// Same comma rule as FORMS: the last STAGE keeps the comma before the closing paren.
#define STAGES(...) (const struct WildFamilyStageForms[]){ __VA_ARGS__ { SPECIES_NONE, NULL } }

extern const struct WildFamilyInfo gWildFamilies[];
extern const u32 gWildFamilyCount;

#endif // GUARD_CONSTANTS_WILD_FAMILIES_H
