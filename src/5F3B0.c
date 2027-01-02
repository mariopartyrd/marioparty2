#include "common.h"
#include "game/board.h"
#include "game/data.h"

//matches 106A50.c in mp3

typedef struct Unk {
    s16 unk_00;
    s16 unk_02;
} Unk;

void MBStatusNumUpdate(s32);
void MBStatusCharSprCreate(s32);
void MBStatusNumSprCreate(s32);
void MBStatusBackSprCreate(s32);
void MBStatusRankSprCreate(s32);
void MBStatusComSprCreate(s32);
void MBStatusItemIconSprCreate(s32);
void func_80060034_60C34(s32, s32);
void func_800600F8_60CF8(s32, s16, s16);
s32 func_80059FD0_5ABD0(s32);
void func_8008221C_82E1C(s16, s16, f32);
void func_8008225C_82E5C(s16, s16, s32);
void func_800822A8_82EA8(s16, s16, u16, s32);
void func_80052330_main(void);
void HuSprGrpKill(s16);
s16 HuSprGrpCreate(u16 arg0, u16 arg1);
void HuSprPosSet(s16 group, s16 member, s16 arg2, s16 arg3);
void func_80054FF8_main(s16 group, s16 member, s32 arg2);
void func_80055024_main(s16 group, s16 member, s16 arg2, u16 arg3);
void func_800550B4_main(s16 group, s16 member, f32 arg2);
void func_800550F4_main(s16, s16, s32);
void func_80055140_main(s16, s16, u16, s32);
u8 func_800551AC_main(s16 group, s16 member);
void HuSprScaleSet(s16 group, s16 member, f32 x, f32 y);
void HuSprPriSet(s16 group, s16 member, u16 prio);
void func_800552DC_main(s16, s16, f32);
void HuSprAttrReset(s16 group, s16 member, s32 attr);
void HuSprAttrSet(s16 group, s16 member, s32 attr);
void func_80055420_main(s16, s16, u8, u8, u8);
void func_80055458_main(s16, s16, u16);
void func_800554C4_main(s16 group, s16 member, s16 arg2);
void HuSprKill(s16);
s16 SprAnimRead(void *);
s32 HuSprAnimSet(s16, s16, s16, s32);
void func_80056BAC_main(void);
void func_80082488_83088(s16, s16, u16);
void func_8008221C_82E1C(s16, s16, f32);
void SprRotSet(s16, s16, f32);
s32 func_80082450_83050(s16, s16, s32, s32, s32);
void SprAnimKill(s16);
void SprKill(s16); 
s16 func_80062CCC_638CC(void);

extern s16 D_800CCAD4_CD6D4[][2];
extern s16 D_800CCB04_CD704[][2];
extern s32 D_800CC990_CD590;
extern s32 D_800CC994_CD594;
extern s16 D_800E1D3E_E293E;
extern f32 D_800E1D44_E2944;
extern s16 D_800FA604_FB204;
extern Vec2f D_800FC990_FD590;
extern Vec2f D_800FC9EC_FD5EC;
extern Vec2f D_800FD854_FE454;
extern s8 D_800FDC9C_FE89C;
extern BoardStatus mbStatusData[];
extern Unk D_800CC99C_CD59C[];
extern omObjData* D_800E1D48_E2948[];
extern s16 D_800E1D38_E2938;
extern s16 D_800E1D3A_E293A;
extern s16 D_800E1D3C_E293C;
extern s16 D_800CC998_CD598;
extern s16 D_800CC99A_CD59A;
extern s32 D_800CCB9C_CD79C[];
extern s16 D_800F8CE4_F98E4;
extern s32 D_800CCB84_CD784[];
extern Process* D_800E1D20_E2920;
extern s16 D_800E1D40_E2940;
extern f32 D_800E1D44_E2944;

#define HUNDREDS 0
#define TENS 1
#define ONES 2
#define DIGIT_X 10

#define COINS_HUNDREDS_DIGIT 4
#define COINS_TENS_DIGIT 5
#define COINS_ONES_DIGIT 6

#define STARS_TENS_DIGIT 7
#define STARS_ONES_DIGIT 8

void MBStatusNumUpdate(s32 arg0) {
    UnkCoinThing coinDigits;
    BoardStatus* temp_s2;
    s32 digitTotal;
    s32 i;
    
    temp_s2 = &mbStatusData[arg0];
    coinDigits.digits[HUNDREDS] = GwPlayer[arg0].coin / 100;
    coinDigits.digits[TENS] = GwPlayer[arg0].coin / 10 % 10;
    coinDigits.digits[ONES] = GwPlayer[arg0].coin % 10;

        if (coinDigits.digits[HUNDREDS] != 0) {
            digitTotal = ((coinDigits.digits[HUNDREDS] != 0) ? 3 : 2);
        } else if (coinDigits.digits[TENS] != 0) {
            digitTotal = ((coinDigits.digits[HUNDREDS] != 0) ? 3 : 2);
        } else {
            digitTotal = 1;
        }
    
    if (digitTotal == 1) {
        HuSprAttrSet(temp_s2->playerIndex, COINS_ONES_DIGIT, 0x8000);
        coinDigits.digits[TENS] = coinDigits.digits[ONES];
    } else {
        HuSprAttrReset(temp_s2->playerIndex, COINS_ONES_DIGIT, 0x8000);
    }

    if (coinDigits.digits[HUNDREDS] == 0) {
        coinDigits.digits[HUNDREDS] = 10;
    }
    for (i = 0; i < ARRAY_COUNT(coinDigits.digits); i++) {
        func_800822A8_82EA8(temp_s2->playerIndex, i + COINS_HUNDREDS_DIGIT, coinDigits.digits[i], 0);
        func_8008225C_82E5C(temp_s2->playerIndex, i + COINS_HUNDREDS_DIGIT, 1);
    }

    if (GwPlayer[arg0].stars > STARS_MAX) {
        func_800822A8_82EA8(temp_s2->playerIndex, STARS_TENS_DIGIT, 9, 0);
        func_800822A8_82EA8(temp_s2->playerIndex, STARS_ONES_DIGIT, 9, 0);
    } else {
        if (GwPlayer[arg0].stars > (STARS_MAX % 10)) {
            func_800822A8_82EA8(temp_s2->playerIndex, STARS_TENS_DIGIT, (GwPlayer[arg0].stars / 10), 0);
        } else {
            func_800822A8_82EA8(temp_s2->playerIndex, STARS_TENS_DIGIT, 10, 0);
        }
        func_800822A8_82EA8(temp_s2->playerIndex, STARS_ONES_DIGIT, GwPlayer[arg0].stars % 10, 0);
    }
    func_8008225C_82E5C(temp_s2->playerIndex, STARS_TENS_DIGIT, 1);
    func_8008225C_82E5C(temp_s2->playerIndex, STARS_ONES_DIGIT, 1);

    coinDigits.unk_08[0] = GwPlayer[arg0].coin;
    coinDigits.unk_08[1] = GwPlayer[arg0].stars;
    for (i = 0; i < ARRAY_COUNT(coinDigits.unk_08); i++) {
        if ((i != 0 && temp_s2->counts[i] != coinDigits.unk_08[i]) || (i == 0 && D_800E1D48_E2948[arg0] != NULL)) {
            if (temp_s2->unk2[i] == 0) {
                func_8008221C_82E1C(temp_s2->playerIndex, i + 2, 1.0f);
                temp_s2->unk2[i] = 0xF;
            }
        }

        if (temp_s2->unk2[i] != 0) {
            temp_s2->unk2[i]--;
            if (temp_s2->unk2[i] == 0) {
                if (i != 0 || D_800E1D48_E2948[arg0] == NULL) {
                    func_800822A8_82EA8(temp_s2->playerIndex, i + 2, 0U, 0);
                    func_8008221C_82E1C(temp_s2->playerIndex, i + 2, 0);
                    func_8008225C_82E5C(temp_s2->playerIndex, i + 2, 1);                       
                }
            }
        }
        temp_s2->counts[i] = coinDigits.unk_08[i];
    }
    if (temp_s2->unk1 != -1) {
        func_800822A8_82EA8(temp_s2->playerIndex, DIGIT_X, temp_s2->unk1, 0);
    } else {
        s32 temp = func_80059FD0_5ABD0(arg0);
        func_800822A8_82EA8(temp_s2->playerIndex, DIGIT_X, temp, 0);
    }
    func_8008225C_82E5C(temp_s2->playerIndex, DIGIT_X, 1);
    if (_CheckFlag(0xD) != 0) {
        HuSprAttrSet(temp_s2->playerIndex, STARS_TENS_DIGIT, 0x8000);
        HuSprAttrSet(temp_s2->playerIndex, STARS_ONES_DIGIT, 0x8000);
        HuSprAttrSet(temp_s2->playerIndex, 3, 0x8000);
    }
}

void func_8005ECB8_5F8B8(void) {
    BoardStatus* sprite;
    s32 i, j;

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        sprite = &mbStatusData[i];
        for (j = 0; j < 12; j++) {
            HuSprAttrSet(sprite->playerIndex, j, 0x8000);
        }
    }
}

void MBStatusMain(void) {
    s32 i, j;
    BoardStatus* sprite;

    while (1) {
        if (D_800FDC9C_FE89C == 0) {
            for (i = 0; i < MB_MAX_PLAYERS; i++) {
                if (D_800CC990_CD590 != -1) {
                    if ((D_800CC994_CD594 != -1) && (i != D_800CC990_CD590) && (i != D_800CC994_CD594)) {
                        continue;
                    }
                }
                
                sprite = &mbStatusData[i];
                if (sprite->uiUpdatePaused == FALSE) {
                    if (sprite->uiVisible & 1) {
                        for (j = 0; j < 12; j++) {
                            HuSprAttrSet(sprite->playerIndex, j, 0x8000);
                        }
                        continue;
                    } else {
                        for (j = 0; j < 12; j++) {
                            HuSprAttrReset(sprite->playerIndex, j, 0x8000);
                        }
                        if ((GwPlayer[i].stat & 1) && !(sprite->uiVisible & 1)) {
                            HuSprAttrReset(sprite->playerIndex, 9, 0x8000);
                        } else {
                            HuSprAttrSet(sprite->playerIndex, 9, 0x8000);
                        }

                        if ((GwPlayer[i].item != -1) && !(sprite->uiVisible & 1)) {
                            HuSprAttrReset(sprite->playerIndex, 0xB, 0x8000);
                        } else {
                            HuSprAttrSet(sprite->playerIndex, 0xB, 0x8000);
                        }
                        MBStatusNumUpdate(i);
                    }
                } else {
                    if (sprite->uiVisible & 1) {
                        for (j = 0; j < 3; j++) {
                            HuSprAttrSet(sprite->playerIndex, j, 0x8000);
                        }
                        HuSprAttrSet(sprite->playerIndex, 9, 0x8000);
                        continue;
                    } else {
                        for (j = 0; j < 2; j++) {
                            HuSprAttrReset(sprite->playerIndex, j, 0x8000);
                        }
                        if (sprite->unk_36 != -1) {
                            HuSprAttrReset(sprite->playerIndex, j, 0x8000);
                        }
                        if ((GwPlayer[i].stat) & 1 && !(sprite->uiVisible & 1)) {
                            HuSprAttrReset(sprite->playerIndex, 9, 0x8000);
                        } else {
                            HuSprAttrSet(sprite->playerIndex, 9, 0x8000);
                        }
                    }
                }
                if (sprite->unk_0C > 0) {
                    sprite->unk_0C--;
                    sprite->xPos += sprite->unk_20;
                    sprite->yPos += sprite->unk_24;
                    sprite->unk_20 += sprite->unk_28;
                    sprite->unk_24 += sprite->unk_2C;
                } else if (sprite->unk_0C == -1) {
                    sprite->unk_0C = -2;
                } else if (sprite->unk_0C != -2) {
                    sprite->xPos = sprite->unk_18;
                    sprite->yPos = sprite->unk_1C;
                    sprite->unk_0C = -1;
                }
                HuSprPosSet(sprite->playerIndex, 0, ((s32) (sprite->xPos + 0.5f) + 56), ((s32) (sprite->yPos + 0.5f) + 19));     
            }
            if (D_800E1D3E_E293E != -1) {
                D_800E1D44_E2944 += 0.1f;
                if (D_800E1D44_E2944 > 1.0f) {
                    D_800E1D44_E2944 = 1.0f;
                }
                HuSprScaleSet(D_800E1D3E_E293E, 0, D_800E1D44_E2944, D_800E1D44_E2944);
                if (D_800FA604_FB204 > 0) {
                    D_800FA604_FB204--;
                    D_800FC9EC_FD5EC.x += D_800FD854_FE454.x;
                    D_800FC9EC_FD5EC.y += D_800FD854_FE454.y;
                    D_800FD854_FE454.x += D_800FC990_FD590.x;
                    D_800FD854_FE454.y += D_800FC990_FD590.y;
                    HuSprPosSet(D_800E1D3E_E293E, 0, D_800FC9EC_FD5EC.x, D_800FC9EC_FD5EC.y);
                }
            }
        }
        HuPrcVSleep();
    }
}

extern s16 D_800E1D28_E2928[];
extern s16 D_800CCAD4_CD6D4[][2];

void MBStatusCharSprCreate(s32 playerIndex) {
    BoardStatus* boardStatus;
    s16 temp_s1;

    boardStatus = &mbStatusData[playerIndex];
    temp_s1 = boardStatus->playerIndex;
    HuSprAnimSet(temp_s1, 1, D_800E1D28_E2928[playerIndex + 1], 0);
    func_8008225C_82E5C(temp_s1, 1, 1);
    HuSprPriSet(temp_s1, 1, ((playerIndex * 5) + 0x4790));
    HuSprAttrSet(temp_s1, 1, 0x1000);
    HuSprPosSet(temp_s1, 1, D_800CCAD4_CD6D4[1][0], D_800CCAD4_CD6D4[1][1]);
    boardStatus->unk5 = 0;
}

void MBStatusIconSprCreate(s32 arg0) {
    s32 i;
    s16 temp_s2 = mbStatusData[arg0].playerIndex;

    for (i = 0; i < 2; i++) {
        HuSprAnimSet(temp_s2, i + 2, D_800E1D28_E2928[i + 5], 0);
        HuSprPriSet(temp_s2, i + 2, ((arg0 * 5) + 0x4790));
        HuSprAttrSet(temp_s2, i + 2, 0x1000);
        SprRotSet(temp_s2, i + 2, 0.0f);
        if (!_CheckFlag(0xD)) {
            HuSprPosSet(temp_s2, i + 2, D_800CCAD4_CD6D4[i + 2][0], D_800CCAD4_CD6D4[i + 2][1]);
        } else {
            HuSprPosSet(temp_s2, i + 2, D_800CCB04_CD704[i + 2][0], D_800CCB04_CD704[i + 2][1]);
        }
        func_8008221C_82E1C(temp_s2, i + 2, 0.0f);
        func_80082488_83088(temp_s2, i + 2, 0x100); 
    }
}

void MBStatusNumSprCreate(s32 arg0) {
    BoardStatus *temp_s4 = &mbStatusData[arg0];
    s16 temp_s2;
    void *temp_v0;
    s32 i;

    temp_v0 = DataRead(0x000A016B);
    temp_s4->unk_3A = SprAnimRead(temp_v0);
    temp_s2 = temp_s4->playerIndex;
    for (i = 0; i < 5; i++) {
        HuSprAnimSet(temp_s2, i + 4, temp_s4->unk_3A, 0);
        func_8008225C_82E5C(temp_s2, i + 4, 1);
        func_800822A8_82EA8(temp_s2, i + 4, 0xA, 0);
        HuSprPriSet(temp_s2, i + 4, ((arg0 * 5) + 0x4790));
        HuSprAttrSet(temp_s2, i + 4, 0x1000);

        if (!_CheckFlag(0xD)) {
            HuSprPosSet(temp_s2, i + 4, D_800CCAD4_CD6D4[i + 4][0], D_800CCAD4_CD6D4[i + 4][1]);
        } else {
            HuSprPosSet(temp_s2, i + 4, D_800CCB04_CD704[i + 4][0], D_800CCB04_CD704[i + 4][1]);
        }
        
        func_80082450_83050(temp_s2, i + 4, 0xFF, 0xFF, 0xFF);
    }
    DataClose(temp_v0);
}

void MBStatusBackSprCreate(s32 arg0) {
    BoardStatus* boardStatus = &mbStatusData[arg0];
    s16 temp_v0 = HuSprGrpCreate(0xC, 5);

    boardStatus->playerIndex = temp_v0;
    HuSprAnimSet(temp_v0, 0, D_800E1D28_E2928[0], 0);
    HuSprPriSet(temp_v0, 0, ((arg0 * 5) + 0x4790));
    HuSprAttrSet(temp_v0, 0, 0x1000);
    HuSprPosSet(temp_v0, 0, 0, 0);
}

void MBStatusRankSprCreate(s32 arg0) {
    s16 temp_s0;

    temp_s0 = mbStatusData[arg0].playerIndex;
    HuSprAnimSet(temp_s0, 10, D_800E1D38_E2938, 0);
    func_8008225C_82E5C(temp_s0, 10, 1);
    func_800822A8_82EA8(temp_s0, 10, 0, 0);
    HuSprPriSet(temp_s0, 10, ((arg0 * 5) + 0x478F) & 0xFFFF);
    HuSprAttrSet(temp_s0, 10, 0x1000);
    HuSprPosSet(temp_s0, 10, D_800CCAD4_CD6D4[10][0], D_800CCAD4_CD6D4[10][1]);
}

void MBStatusComSprCreate(s32 arg0) {
    s16 temp_s1;

    temp_s1 = mbStatusData[arg0].playerIndex;
    HuSprAnimSet(temp_s1, 9, D_800E1D3A_E293A, 0);
    func_8008225C_82E5C(temp_s1, 9, 1);
    HuSprPriSet(temp_s1, 9, ((arg0 * 5) + 0x478E) & 0xFFFF);
    HuSprAttrSet(temp_s1, 9, 0x1000);
    HuSprPosSet(temp_s1, 9, D_800CCAD4_CD6D4[9][0], D_800CCAD4_CD6D4[9][1]);
    if (!(GwPlayer[arg0].stat & 1)) {
        HuSprAttrSet(temp_s1, 9, 0x8000);
    }
}

void MBStatusItemIconSprCreate(s32 arg0) {
    s16 temp_s1;

    temp_s1 = mbStatusData[arg0].playerIndex;
    HuSprAnimSet(temp_s1, 11, D_800E1D3C_E293C, 0);
    func_8008225C_82E5C(temp_s1, 11, 1);
    HuSprPriSet(temp_s1, 11, ((arg0 * 5) + 0x478E) & 0xFFFF);
    HuSprAttrSet(temp_s1, 11, 0x1000);
    HuSprPosSet(temp_s1, 11, D_800CCAD4_CD6D4[11][0], D_800CCAD4_CD6D4[11][1]);
    if (GwPlayer[arg0].item == ITEM_NONE) {
        HuSprAttrSet(temp_s1, 11, 0x8000);
    }
}

void func_8005F954_60554(void) {
    void* temp_s0;

    if (D_800CC998_CD598 == -1) {
        D_800CC998_CD598 = HuSprGrpCreate(1, 5);
    }
    temp_s0 = DataRead(D_800CCB9C_CD79C[D_800F8CE4_F98E4]);
    if (D_800CC99A_CD59A == -1) {
        D_800CC99A_CD59A = SprAnimRead(temp_s0);
    }
    DataClose(temp_s0);
    HuSprAnimSet(D_800CC998_CD598, 0, D_800CC99A_CD59A, 0);
    func_8008225C_82E5C(D_800CC998_CD598, 0, 1);
    HuSprPriSet(D_800CC998_CD598, 0, 0x4790);
    HuSprAttrSet(D_800CC998_CD598, 0, 0x1000);
    HuSprPosSet(D_800CC998_CD598, 0, 160, 36);
}

void func_8005FA50_60650(void) {
    if (D_800CC99A_CD59A != -1) {
        SprAnimKill(D_800CC99A_CD59A);
        D_800CC99A_CD59A = -1;
    }
    if (D_800CC998_CD598 != -1) {
        SprKill(D_800CC998_CD598);
        D_800CC998_CD598 = -1;
    }
}

void MBStatusAnimCreate(void) {
    s32 files[2] = { 0x000A0172, 0x000A0171 };
    s16* anims = D_800E1D28_E2928;
    void* data;
    s32 i;

    data = DataRead(0x000A0166);
    anims[0] = SprAnimRead(data);
    DataClose(data);

    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        data = DataRead(D_800CCB84_CD784[GwPlayer[i].character]);
        anims[i + 1] = SprAnimRead(data);
        DataClose(data);
    }

    for (i = 0; i < 2; i++) {
        data = DataRead(files[i]);
        anims[i + 5] = SprAnimRead(data);
        DataClose(data);
    }

    data = DataRead(0x000A0168);
    anims[8] = SprAnimRead(data);
    DataClose(data);

    data = DataRead(0x000A0169);
    anims[9] = SprAnimRead(data);
    DataClose(data);

    data = DataRead(0x000A016A);
    anims[10] = SprAnimRead(data);
    DataClose(data);
}

void MBStatusAnimKill(void) {
    s16* spriteIDs = D_800E1D28_E2928;
    s32 i;

    SprAnimKill(spriteIDs[0]);
    for (i = 0; i < 4; i++) {
        SprAnimKill(spriteIDs[i + 1]);
    }

    for (i = 0; i < 2; i++) {
        SprAnimKill(spriteIDs[i + 5]);
    }

    SprAnimKill(spriteIDs[8]);
    SprAnimKill(spriteIDs[9]);
    SprAnimKill(spriteIDs[10]);
}

void func_8005FCE8_608E8(s32 arg0) {
    BoardStatus* sprite;
    s32 i;

    sprite = &mbStatusData[arg0];
    for (i = 0; i < ARRAY_COUNT(sprite->unk2); i++) {
        sprite->unk2[i] = 0;
    }

    sprite->counts[0] = GwPlayer[arg0].coin;
    sprite->counts[1] = GwPlayer[arg0].stars;
    sprite->uiVisible = 0;
    sprite->unk1 = -1;
    sprite->uiUpdatePaused = 0;
    MBStatusBackSprCreate(arg0);
    func_80060034_60C34(arg0, 0);
    func_800600F8_60CF8(arg0, D_800CC99C_CD59C[arg0].unk_00, D_800CC99C_CD59C[arg0].unk_02);
    MBStatusCharSprCreate(arg0);
    MBStatusIconSprCreate(arg0);
    MBStatusNumSprCreate(arg0);
    MBStatusRankSprCreate(arg0);
    MBStatusComSprCreate(arg0);
    MBStatusItemIconSprCreate(arg0);
    MBStatusNumUpdate(arg0);
    D_800E1D48_E2948[arg0] = 0;
    sprite->unk_30 = NULL;
}

void func_8005FE10_60A10(void) {
    Process* temp_v0;
    s32 i;

    MBStatusAnimCreate();
    for (i = 0; i < MB_MAX_PLAYERS; i++) {
        func_8005FCE8_608E8(i);
    }
    temp_v0 = omAddPrcObj(MBStatusMain, 0, 0x2000, 0);
    D_800E1D20_E2920 = temp_v0;
    omPrcSetStatBit(temp_v0, 0x80);
    D_800E1D40_E2940 = -1;
    D_800E1D3E_E293E = -1;
    D_800CC990_CD590 = -1;
    D_800CC994_CD594 = -1;
    if ((GwSystem.current_board_index == 2) && ((func_80062CCC_638CC()) == 0) && (_CheckFlag(0x17) != 0)) {
        func_8005F954_60554();
    }
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005FEDC_60ADC);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8005FF9C_60B9C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060034_60C34);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800600C0_60CC0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800600DC_60CDC);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800600F8_60CF8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800601A0_60DA0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800601DC_60DDC);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060210_60E10);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800609D8_615D8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060A1C_6161C);

typedef struct RGB {
/* 0x00 */ u8 r;
/* 0x01 */ u8 g;
/* 0x02 */ u8 b;
} RGB; //sizeof 0x3

extern s16 D_80105588_shared_board[];
extern RGB D_8010188C_shared_board[];
extern s16 D_800E1D3E_E293E;
extern s16 D_800FA604_FB204;
// extern Vec2f D_800FC9EC_FD5EC;
extern Vec2f D_801055DC_shared_board;
// extern Vec2f D_800FD854_FE454;
extern Process* D_80105580_shared_board;

void MBVsSprCreate(void) {
    void *temp_s0;

    if (D_800E1D3E_E293E == -1) {
        D_800E1D3E_E293E = HuSprGrpCreate(1, 5);
        temp_s0 = DataRead(0xA0160);
        D_800FC9EC_FD5EC.y = 158.0f;
        D_800E1D40_E2940 = SprAnimRead(temp_s0);
        DataClose(temp_s0);
        HuSprAnimSet(D_800E1D3E_E293E, 0, D_800E1D40_E2940, 0);
        HuSprPriSet(D_800E1D3E_E293E, 0, 0x4780);
        HuSprAttrSet(D_800E1D3E_E293E, 0, 0x1000);
        HuSprPosSet(D_800E1D3E_E293E, 0, 0xA0, D_800FC9EC_FD5EC.y);
        HuSprScaleSet(D_800E1D3E_E293E, 0, 0.0f, 0.0f);
        D_800E1D44_E2944 = 0.0f;
        D_800FC9EC_FD5EC.x = 160.0f;
        D_800FD854_FE454.x = D_800FD854_FE454.y = 0.0f;

        D_800FA604_FB204 = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060C4C_6184C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060D94_61994);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060DF8_619F8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80060F90_61B90);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061078_61C78);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006110C_61D0C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006135C_61F5C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800614B4_620B4);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800614D0_620D0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800614E8_620E8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061504_62104);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061518_62118);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061584_62184);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800615F0_621F0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800615FC_621FC);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800616C4_622C4);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061720_62320);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061734_62334);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061750_62350);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006176C_6236C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800618F8_624F8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061A68_62668);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061BD8_627D8);

INCLUDE_RODATA("asm/nonmatchings/5F3B0", D_800D2FE0_D3BE0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80061DC4_629C4);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062008_62C08);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062268_62E68);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062294_62E94);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800622E4_62EE4);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062340_62F40);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006239C_62F9C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800623C8_62FC8);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062588_63188);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062660_63260);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062824_63424);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006286C_6346C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062888_63488);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800628C0_634C0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_8006296C_6356C);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800629AC_635AC);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_800629F0_635F0);

INCLUDE_ASM("asm/nonmatchings/5F3B0", func_80062A28_63628);
