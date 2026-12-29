#include "common.h"
#include "43E90.h"
#include "512A0.h"

//matches 105D50.c in mp3

void func_80043DF4_449F4(Object*, s32);

extern u8 D_800CC8D0_CD4D0[][6];
extern u8 D_800CC908_CD508[][6];
extern u8 D_800CC940_CD540[][6];
extern u32 *D_800CC8B8_CD4B8[];

s16 MBPlayerTurnGet(void) {
    return GwSystem.current_player_index;
}

GW_PLAYER *MBPlayerGet(s32 playerNo) {
    if (playerNo < 0) {
        playerNo = MBPlayerTurnGet();
    }
    return &GwPlayer[playerNo];
}

s32 MBPlayerCurrentCheck(s16 playerNo) {
    if (playerNo == GwSystem.current_player_index) {
        return TRUE;
    } else {
        return FALSE;
    }
}

s32 MBPlayerComCheck(s16 playerNo) {
    return MBPlayerGet(playerNo)->stat & PLAYER_IS_CPU;
}

void MBPlayerCoinAdd(s32 playerNo, s32 amount) {
    GW_PLAYER *player;

    player = MBPlayerGet(playerNo);
    player->coin = player->coin + amount;
    if (player->coin > 999) {
        player->coin = 999;
    }
    if (player->coin < 0) {
        player->coin = 0;
    }
    if (player->coinPrize <= player->coin) {
        player->coinPrize = player->coin;
    }
}

s32 MBPlayerCoinCheck(s32 playerNo, s32 requiredCoins) {
    if (MBPlayerGet(playerNo)->coin >= requiredCoins) {
        return TRUE;
    } else {
        return FALSE;
    }
}

void MBPlayerMotionSet(s32 playerNo, s16 arg1, u16 arg2) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    if (player == MBPlayerGet(CUR_PLAYER)) {
        MBMotionSet(player->player_obj, arg1, arg2);
        if ((player->turn_status != 0) & (arg1 < 7)) {
            MBKSuitMotionSet(arg1, arg2);
        }
    }
}

void func_8005DDEC_5E9EC(s32 playerNo, s16 arg1, s16 arg2, s16 arg3, u16 arg4) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    if (player == MBPlayerGet(CUR_PLAYER)) {
        MBMotionShiftSet(player->player_obj, arg1, arg2, arg3, arg4);
        if ((player->turn_status != 0) & (arg1 < 7)) {
            MBKSuitMotionShiftSet(arg1, arg2, arg3, arg4);
        }
    }
}

// u8 D_800CC7F0_CD3F0[] = { 0, 1, 2, 3 };
// u8 D_800CC7F4_CD3F4[] = { 1, 2, 3, 0 };

extern u8 D_800CC7F0_CD3F0[];
extern u8 D_800CC7F4_CD3F4[];

void func_8005DEB0_5EAB0(s32 playerNo, u8 arg1) {
    GW_PLAYER* player = MBPlayerGet(playerNo);
    
    player->cpu_difficulty2 = arg1;
    
    if (_CheckFlag(0xD) == 0) {
        player->cpu_difficulty = D_800CC7F0_CD3F0[arg1];
        return;
    }
    player->cpu_difficulty = D_800CC7F4_CD3F4[arg1];
}

void func_8005DF18_5EB18(s32 playerNo) {
    GW_PLAYER* player = MBPlayerGet(playerNo);
    
    if (_CheckFlag(0xD) == 0) {
        player->cpu_difficulty = D_800CC7F0_CD3F0[player->cpu_difficulty2];
        return;
    }
    player->cpu_difficulty = D_800CC7F4_CD3F4[player->cpu_difficulty2];
}

static void func_8005DF78_5EB78(void) {
    GW_PLAYER *player = HuPrcCurrentGet()->user_data;

    while (1) {
        HuPrcVSleep();
        if (player->stat & PLAYER_UNK_04) {
            continue;
        }
        HuVecCopyXYZ(&player->player_obj->scale, 1.0f, 1.0f, 1.0f);
    }
}

Object* func_80043510_44110(s32, u32*);

void MBPlayerModelCreate(s16 playerNo, u32 *arg1, s32 arg2) {
    GW_PLAYER *player = MBPlayerGet(playerNo);
    Process *proc;
    u8 chr;

    player->turn = playerNo;
    chr = player->character;

    if (chr < 6) {
        switch (arg2) {
            case 0:
                player->player_obj = func_80043510_44110(D_800CC8D0_CD4D0[GwSystem.current_board_index][chr], arg1);
                break;
            case 1:
                player->player_obj = func_80043510_44110(D_800CC908_CD508[GwSystem.current_board_index][chr], arg1);
                break;
            case 2:
                player->player_obj = func_80043510_44110(D_800CC940_CD540[GwSystem.current_board_index][chr], arg1);
                break;
        }
    } else {
        player->player_obj = func_80043510_44110(chr, arg1);
    }

    proc = omAddPrcObj(func_8005DF78_5EB78, 0x5000, 0, 0);
    player->unk_20 = proc;
    proc->user_data = player;
}

void func_8005E130_5ED30(s16 arg0, u32* arg1) {
    MBPlayerModelCreate(arg0, arg1, 0);
}

void func_8005E154_5ED54(s16 playerNo) {
    GW_PLAYER *player = MBPlayerGet(playerNo);

    MBPlayerModelCreate(playerNo, D_800CC8B8_CD4B8[player->character], 0);
}

void func_8005E1A0_5EDA0(s16 playerNo) {
    GW_PLAYER* player = MBPlayerGet(playerNo);
    MBPlayerModelCreate(playerNo, NULL, 0);
}

u8 func_8005E1DC_5EDDC(s16 playerNo) {
    return D_800CC940_CD540[GwSystem.current_board_index][MBPlayerGet(playerNo)->character];
}

void func_8005E228_5EE28(s16 playerNo, u8 arg1) {
    func_80043DF4_449F4(MBPlayerGet(playerNo)->player_obj, arg1);
}

void func_8005E260_5EE60(s16 playerIndex) {
    GW_PLAYER* temp_v0;

    temp_v0 = MBPlayerGet(playerIndex);
    if (temp_v0->player_obj != NULL) {
        if (temp_v0->unk_20 != NULL) {
            omDelPrcObj(temp_v0->unk_20);
        }
        MBModelKill(temp_v0->player_obj);
        temp_v0->player_obj = NULL;
    }
}

void func_8005E2B8_5EEB8(void) {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(GwPlayer); i++) {
        MBPlayerGet(i)->player_obj = NULL;
    }
}

void func_8005E2F4_5EEF4(void) {
}

void func_8005E2FC_5EEFC(void) {
}
