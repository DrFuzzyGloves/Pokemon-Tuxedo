#ifndef GUARD_OVERWORLD_WILD_H
#define GUARD_OVERWORLD_WILD_H

bool8 OverworldWild_IsEnabled(void);
bool8 OverworldWild_IsActive(void);
bool8 OverworldWild_IsFull(void); // TRUE when both temp slots are occupied
bool8 OverworldWild_TrySpawnFromPending(bool8 surfing);
bool8 OverworldWild_TryRevealInFront(bool8 onWater); // fishing: spawn sprite only (no battle yet)
bool8 OverworldWild_StartRevealedBattle(void); // start battle from a revealed OW sprite
bool8 OverworldWild_OnPlayerStep(void);
void OverworldWild_Update(void); // per-frame wander timer
void OverworldWild_Clear(void);
void OverworldWild_Pause(void);
void OverworldWild_Unpause(void);
void OverworldWild_OnBattleBegin(void); // drop field sprite when transition ends
void OverworldWild_OnReturnToField(void); // re-spawn field sprite after bag/settings/etc.

#endif // GUARD_OVERWORLD_WILD_H
