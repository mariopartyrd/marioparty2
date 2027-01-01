#ifndef _5E830_H
#define _5E830_H

#include "common.h"
#include "game/board.h"

s16 MBPlayerTurnGet(void);
GW_PLAYER *MBPlayerGet(s32 playerNo);
s32 MBPlayerCurrentCheck(s16 playerNo);
s32 MBPlayerComCheck(s16 playerNo);
void MBPlayerCoinAdd(s32 playerNo, s32 amount);
s32 MBPlayerCoinCheck(s32 playerNo, s32 requiredCoins);
void MBPlayerSpeedSet(s32 playerNo, f32 arg1);
void MBPlayerMotionWait(s32 playerNo);
void MBPlayerMotionSet(s32 playerNo, s16 arg1, u16 arg2) ;
void func_8005DDEC_5E9EC(s32 playerNo, s16 arg1, s16 arg2, s16 arg3, u16 arg4) ;
void func_8005DEB0_5EAB0(s32 playerNo, u8 arg1);
void func_8005DF18_5EB18(s32 arg0);
void MBPlayerModelCreate(s16 playerNo, u32 *arg1, s32 arg2);
void func_8005E130_5ED30(s16 arg0, u32 *arg1);
void func_8005E154_5ED54(s16 playerNo);
void func_8005E1A0_5EDA0(s16 playerNo);
void func_8005E260_5EE60(s16 playerIndex);
void func_8005E2B8_5EEB8(void);

#endif //_5E830_H