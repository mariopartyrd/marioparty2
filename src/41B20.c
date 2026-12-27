#include "common.h"
#include "game/board.h"

//matches mp3's EAB00.c

extern s8 D_800F870C_F930C[];
extern s8 D_800FDC94_FE894[];
extern u16 D_800F6098_F6C98[];

UnkBoard2* func_800412B4_41EB4(UnkEA790Struct* arg0, s16 arg1);
s16 func_800569B8_575B8(s16 arg0, f32 arg1);
f32 func_800431FC_43DFC(Vec *vec_1, Vec *vec_2);
void HuVecSubtract(Vec * dest, Vec * a, Vec * b);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80040F20_41B20);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80040FA4_41BA4);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80041028_41C28);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80041058_41C58);

INCLUDE_ASM("asm/nonmatchings/41B20", func_8004108C_41C8C);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80041118_41D18);

INCLUDE_ASM("asm/nonmatchings/41B20", func_800411EC_41DEC);

INCLUDE_ASM("asm/nonmatchings/41B20", func_800412B4_41EB4);

INCLUDE_ASM("asm/nonmatchings/41B20", func_800412CC_41ECC);

s32 func_80041610_42210(UnkEA790Struct* arg0, s32 arg1) {
    if (arg0->proc != NULL) {
        return osSendMesg(&arg0->unk10, (void* ) arg1, 0);
    }
    return - 1;
}

void func_80041640_42240(void) {
    Vec stick;
    Vec diff;
    UnkEA790Struct *work;
    GW_PLAYER *player;
    s32 sel;
    s32 i;
    s16 run;

    run = 1;
    work = HuPrcCurrentGet()->user_data;
    player = work->player;
    sel = work->unk_0C;

    while (run) {
        HuPrcVSleep();

        stick.x = D_800F870C_F930C[work->unkE];
        stick.z = D_800FDC94_FE894[work->unkE];
        stick.z = -stick.z;
        stick.y = 0.0f;

        if (func_800569B8_575B8(work->unkE, 40.0f) != 0) {
            for (i = 0; i < work->unk_02; i++) {
                HuVecSubtract(&diff,
                              &func_800412B4_41EB4(work, i)->obj->coords,
                              &player->player_obj->coords);
                diff.y = 0.0f;
                if (func_800431FC_43DFC(&stick, &diff) <= 38.0f) {
                    if (sel != i) {
                        sel = i;
                        func_80041610_42210(work, sel);
                    }
                    break;
                }
            }
        }

        if ((D_800F6098_F6C98[work->unkE] & 0x8000) && (sel >= 0)) {
            sel = -4;
            func_80041610_42210(work, sel);
            run = 0;
        }
    }
    omDelPrcObj(NULL);
}

INCLUDE_ASM("asm/nonmatchings/41B20", func_800417EC_423EC);

INCLUDE_ASM("asm/nonmatchings/41B20", func_800418D8_424D8);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80041924_42524);

INCLUDE_ASM("asm/nonmatchings/41B20", func_800419A4_425A4);

INCLUDE_ASM("asm/nonmatchings/41B20", func_80041A74_42674);
