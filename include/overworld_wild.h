#ifndef GUARD_OVERWORLD_WILD_H
#define GUARD_OVERWORLD_WILD_H

bool8 OverworldWild_IsEnabled(void);
bool8 OverworldWild_IsActive(void);
bool8 OverworldWild_TrySpawnFromPending(bool8 surfing);
bool8 OverworldWild_TryRevealInFrontAndBattle(bool8 onWater); // fishing: sprite in front, then battle
bool8 OverworldWild_OnPlayerStep(void);
void OverworldWild_Update(void); // per-frame wander timer
void OverworldWild_Clear(void);
void OverworldWild_Pause(void);
void OverworldWild_Unpause(void);
void OverworldWild_OnBattleBegin(void); // drop field sprite when transition ends

#endif // GUARD_OVERWORLD_WILD_H
