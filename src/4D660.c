#include "common.h"
#include "game/malloc.h"

//matches F5B90.c in mp3

typedef struct {
    /* 0x00 */ char *str;
    /* 0x04 */ s16 len;
} StrTableEntry; // size 0x08

typedef struct {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ u8 unk_01;
} UnkF8C60;

void func_8004CBDC_4D7DC(StrWindow *arg0);
void func_8004CA60_4D660(StrWindow *arg0);
s16 func_800888A8_894A8(s16, s16, s16, s32, s32, s32);
void func_800890CC_89CCC(s16, char *, s32, s32);
void func_80089284_89E84(s16, s32, s32);
void func_80089308_89F08(s16, char*, s32);
void func_80089A48_8A648(s16, s32);
void func_80089A7C_8A67C(s16, s32);
void func_80089B2C_8A72C(s16, s32);
void func_8008D4DC_8E0DC(char *, char *);
void func_8008CCA8_8D8A8(s16);

extern u8 D_80102720_103320;
extern UnkF8C60 D_800F8C60;
extern StrTableEntry D_800CBDF0_CC9F0[];
extern StrTableEntry D_800CBE90_CCA90[];
extern StrTableEntry D_800CBF30_CCB30[];
extern StrTableEntry D_800CBF98_CCB98[];

void func_8004CA60_4D660(StrWindow *arg0) {
    StrTableEntry *entry;

    switch (D_800F8C60.unk_01) {
        default:
        case 1:
            entry = &D_800CBDF0_CC9F0[arg0->strIdx];
            break;
        case 2:
            entry = &D_800CBE90_CCA90[arg0->strIdx];
            break;
        case 3:
            entry = &D_800CBF30_CCB30[arg0->strIdx];
            break;
        case 4:
            entry = &D_800CBF98_CCB98[arg0->strIdx];
            break;
    }

    arg0->winId = func_800888A8_894A8(160 - (entry->len * 11 + 16) / 2, arg0->y, entry->len * 11 + 16, 20, 0, 0);
    if (arg0->unk_10 != 0) {
        func_80089308_89F08(arg0->winId, arg0->unk_10, 0);
    }
    
    func_80089A7C_8A67C(arg0->winId, 5);
    func_80089B2C_8A72C(arg0->winId, 0);

    arg0->buf = HuMemMemoryAllocTemp(entry->len * 2 + 1);
    func_8008D4DC_8E0DC(arg0->buf, entry->str);
    func_80089A48_8A648(arg0->winId, 0);
    func_80089284_89E84(arg0->winId, 0, 0x20000);
    func_800890CC_89CCC(arg0->winId, arg0->buf, -1, -1);
}

void func_8004CBDC_4D7DC(StrWindow* arg0) {
    func_8008CCA8_8D8A8(arg0->winId);
    HuMemMemoryFreeTemp(arg0->buf);
    arg0->winId = -1;
}

static void func_8004CC14_4D814(omObjData *arg0) {
    StrWindow *temp_a0 = (StrWindow *)arg0->data;
    
    if ((temp_a0->unk_01 == 1) && (D_80102720_103320 != 0)) {
        if (temp_a0->winId >= 0) {
            func_8004CBDC_4D7DC(temp_a0);
        }
    } else if (temp_a0->winId < 0) {
        func_8004CA60_4D660(temp_a0);
    }
}

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2830_D3430);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2840_D3440);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D284C_D344C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2860_D3460);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2878_D3478);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2888_D3488);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2894_D3494);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28A4_D34A4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28BC_D34BC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28CC_D34CC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28E4_D34E4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D28FC_D34FC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D291C_D351C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2934_D3534);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2948_D3548);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2960_D3560);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2970_D3570);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2980_D3580);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2990_D3590);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29A0_D35A0);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29B0_D35B0);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29C8_D35C8);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29DC_D35DC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D29F4_D35F4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A0C_D360C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A28_D3628);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A34_D3634);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A44_D3644);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A5C_D365C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A6C_D366C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2A94_D3694);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AA4_D36A4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AC0_D36C0);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AD8_D36D8);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AE8_D36E8);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2AF4_D36F4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B18_D3718);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B2C_D372C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B40_D3740);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B60_D3760);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B78_D3778);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B7C_D377C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2B8C_D378C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BA0_D37A0);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BB4_D37B4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BC4_D37C4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BD4_D37D4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BE4_D37E4);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2BFC_D37FC);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C1C_D381C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C2C_D382C);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C54_D3854);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C68_D3868);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C78_D3878);

INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2C8C_D388C);

//INCLUDE_RODATA("asm/nonmatchings/4D660", D_800D2CA0_D38A0);

extern s16 D_8010002A_100C2A;

StrWindow *func_8004CC7C_4D87C(s16 arg0, s16 arg1, u8 arg2) {
    StrWindow *temp_v0;
    char *temp_v0_3;
    omObjData *temp_v0_2;

    if (GwSystem.current_player_index == MB_MAX_PLAYERS) {
        return NULL;
    }

    temp_v0 = HuMemMemoryAllocTemp(sizeof(StrWindow));
    if (temp_v0 != NULL) {
        temp_v0->strIdx = arg0;
        temp_v0->y = arg1;
        temp_v0->unk_01 = arg2;
        temp_v0_2 = omAddObj(0x100, 0, 0, -1, func_8004CC14_4D814);
        temp_v0->unk_04 = temp_v0_2;
        temp_v0_2->data = temp_v0;
        omSetStatBit(temp_v0->unk_04, 0x80);
        temp_v0->winId = -1;
        if (arg0 != 6) {
            temp_v0->unk_10 = NULL;
        } else {
            temp_v0_3 = HuMemMemoryAllocTemp(8);
            temp_v0->unk_10 = temp_v0_3;
            sprintf(temp_v0_3, "\x03%2d\x08", D_8010002A_100C2A);
            return temp_v0;
        }
    }
    return temp_v0;
}

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CD70_4D970);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CDE0_4D9E0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CDF8_4D9F8);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CE08_4DA08);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CE80_4DA80);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004CF94_4DB94);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D5B0_4E1B0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D600_4E200);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D60C_4E20C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D620_4E220);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D6A0_4E2A0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D734_4E334);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D758_4E358);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D780_4E380);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D7A0_4E3A0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D858_4E458);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D8B0_4E4B0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004D944_4E544);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DA2C_4E62C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DAC4_4E6C4);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DB1C_4E71C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DBA8_4E7A8);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DC0C_4E80C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DE7C_4EA7C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004DF3C_4EB3C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E10C_4ED0C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E1A8_4EDA8);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E484_4F084);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E4FC_4F0FC);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E89C_4F49C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E904_4F504);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E928_4F528);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E94C_4F54C);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E9A8_4F5A8);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E9CC_4F5CC);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004E9F0_4F5F0);

INCLUDE_ASM("asm/nonmatchings/4D660", func_8004EA28_4F628);
