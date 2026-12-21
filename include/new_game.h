#ifndef GUARD_NEW_GAME_H
#define GUARD_NEW_GAME_H

extern bool8 gDifferentSaveFile;
// Shortcuts some randomness in berry_blender.c, and enables debug printing
// in contest.c.
extern bool8 gEnableContestDebugging;

void SetTrainerId(u32 trainerId, u8 *dst);
u32 GetTrainerId(u8 *trainerId);
void CopyTrainerId(u8 *dst, u8 *src);
void NewGameInitData(void);
void ResetMenuAndMonGlobals(void);
void Sav2_ClearSetDefault(void);

void SyncDifficultyToSaveBlock(void);
void ResetPlusInitData(void);
void Special_SetResetStartHoenn(void);
void Special_SetResetStartKanto(void);
void Special_MarkResetPlusRun(void);
void Special_MarkResetStandardRun(void);
void Special_GetResetStartRegion(void);
void Special_BufferRivalName(void);
void Special_EnsureRivalNamedGary(void);
void Special_SetRegionTravelLabReturn(void);
void Special_TakeRegionTravelLabReturn(void);
void Special_ClearRegionTravelLabReturn(void);
void Special_GetCurrentRegionForTravel(void);
void ApplyBattleStyleFromAiDifficulty(void);
void SyncClockToSystemTime(void);
void GetPlayerStartRegion(void);

#endif // GUARD_NEW_GAME_H
