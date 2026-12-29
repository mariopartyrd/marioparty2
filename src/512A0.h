#ifndef _512A0_H
#define _512A0_H

#include "common.h"
#include "game/board.h"

Object* MBKSuitCreate(void);
void MBKSuitKill(void);
void MBKSuitInit(void);
void MBKSuitClose(void);
void MBKSuitMotionSet(s16 arg0, s32 arg1);
void MBKSuitMotionShiftSet(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_800E648C_shared_board(void);
void MBKSuitMotionLoad(s32 arg0, s32 arg1);

#endif //_512A0_H
