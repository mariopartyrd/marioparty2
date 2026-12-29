#include "common.h"
#include "game/malloc.h"

//matches EE3B0.c in mp3

s32 print8(u16 x, u16 y, char* src);

extern s32 fontcolor;
extern u16 D_8010163C_10223C[4];

typedef struct UnkData {
    Process *unk_00;
    u16 *unk_04;
    s16 unk_08;
} UnkData;

void func_80044DD0_459D0(u16 arg0, u16 arg1, char *arg2, u8 arg3, u8 arg4) {
    fontcolor = arg4;
    print8((arg0 + 1), (arg1 + 1), arg2);
    fontcolor = arg3;
    print8(arg0, arg1, arg2);
}

static void func_80044E50_45A50(void) {
    s16 temp_v0;
    s16 temp_v0_2;
    UnkData *temp_s0;

    temp_s0 = HuPrcCurrentGet()->user_data;

    for (;; HuPrcVSleep()) {
        if (*D_8010163C_10223C == 0) {
            continue;
        } else if (*D_8010163C_10223C != temp_s0->unk_04[temp_s0->unk_08]) {
            temp_s0->unk_08 = 0;
            continue;
        } else if (temp_s0->unk_04[++temp_s0->unk_08] == 0) {
            temp_s0->unk_08 = -1;
            break;
        }
    }

    while (1) {
        HuPrcVSleep();
    }
}

void func_80044EFC_45AFC(u16 *arg0) {
    Process *process;
    UnkData *temp_v0_2;

    process = omAddPrcObj(func_80044E50_45A50, 0xEFFF, 0, 0x40);
    temp_v0_2 = HuMemMemoryAlloc(process->heap, sizeof(UnkData));
    process->user_data = temp_v0_2;
    temp_v0_2->unk_04 = arg0;
    temp_v0_2->unk_08 = 0;
    temp_v0_2->unk_00 = process;
}

void func_80044F5C_45B5C(Process* arg0) {
    omDelPrcObj(arg0->next);
}

s32 func_80044F78_45B78(UnkData* arg0) {
    if (~arg0->unk_08) {
        return 0;
    } else {
        return 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/459D0", func_80044F88_45B88);

INCLUDE_ASM("asm/nonmatchings/459D0", func_800450C0_45CC0);

INCLUDE_ASM("asm/nonmatchings/459D0", func_80045184_45D84);

INCLUDE_ASM("asm/nonmatchings/459D0", func_800451F8_45DF8);

INCLUDE_RODATA("asm/nonmatchings/459D0", D_800D2474_D3074);

INCLUDE_RODATA("asm/nonmatchings/459D0", D_800D2480_D3080);

INCLUDE_RODATA("asm/nonmatchings/459D0", D_800D248C_D308C);

INCLUDE_ASM("asm/nonmatchings/459D0", func_800453C4_45FC4);

INCLUDE_ASM("asm/nonmatchings/459D0", func_80045488_46088);

INCLUDE_ASM("asm/nonmatchings/459D0", func_800455CC_461CC);
