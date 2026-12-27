#ifndef _ovl_80_43E90
#define _ovl_80_43E90

#include "common.h"
#include "game/board.h"

//matches ECA50.h in mp3

void MBMotionKill(s16 arg0);
void MBModelInit(void);
void MBModelClose(void);
Object* MBModelCreate(u8 arg0, u32* arg1);
Object *MBModelFileCreate(s32 arg0, s32 arg1, f32 arg2, f32 arg3, u32 *arg4);
void MBModelTempAllocFree(Object* arg0);
Object *MBModelLinkCreate(Object *src);
void MBModelAttrSetDispOn(Object* arg0);
void MBModelDispOn(Object* arg0);
void MBModelAttrSetDispOff(Object* arg0);
void MBModelDispOff(Object* arg0);
void MBModelKill(Object* arg0);
void MBMotionSet(Object *arg0, s16 arg1, u16 arg2);
void MBMotionShiftSet(Object* arg0, s16 arg1, s32 arg2, s32 arg3, u16 arg4);
u16 MBMotionCheck(Object* arg0);
void MBPlayerMotionLoad(s32 arg0, s32 arg1, s32 arg2);

#endif //_ovl_80_43E90