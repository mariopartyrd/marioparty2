#ifndef _COMMON_STRUCTS_H_
#define _COMMON_STRUCTS_H_

#include "ultra64.h"
#include "game/object.h"
#include "game/math.h"

#define CUR_PLAYER -1
#define CUR_TURN -1

#define MBD_MAX_PLAYERS 2
#define MB_MAX_PLAYERS 4

#define STAR_POSITIONS_TOTAL 8

#define DICE_TOTAL 3

typedef struct unkfunc_8001AFD8 {
    s16 unk0;
    struct unkfunc_8001AFD8* unk4; //is this correct?
    s16 unk8;
} unkfunc_8001AFD8;

typedef struct unkfunc_8007EE0C {
    void* GetEepTypeFunc; //func pointer
    unkfunc_8001AFD8* unk4; //is this correct?
    s32 unk8;
    OSMesgQueue* mesgQueue;
} unkfunc_8007EE0C;

typedef struct UnkEep {
    u16 unk0;
    char unk2[2];
    u8* unk4;
    u16 unk8;
} UnkEep;

typedef struct OvlEntrypoint {
/* 0x00 */ s16 index;
/* 0x04 */ void (*fn)(void);
} OvlEntrypoint; //sizeof 0x08

typedef struct GW_SYSTEM {
    /* 0x00 - 800F93A8 */ s16 unk_00;
    /* 0x02 - 800F93AA */ s16 current_board_index;
    /* 0x04 - 800F93AC */ s16 current_game_length; // 00=Lite Play,01=Standard Play,02=Full Play,03=Custom Play
    /* 0x06 - 800F93AE */ s16 total_turns;
    /* 0x08 - 800F93B0 */ s16 current_turn;
    /* 0x0A - 800F93B2 */ s16 unk_0A;
    /* 0x0C - 800F93B4 */ s16 star_spawn_indices[7];
    /* 0x1A - 800F93C2 */ s16 unk_1A;
    /* 0x1C - 800F93C4 */ s16 unk_1C;
    /* 0x1E - 800F93C6 */ s16 current_player_index;
    /* 0x20 - 800F93C8 */ s16 chosenMinigameIndex;
    /* 0x22 - 800F93CA */ s16 curPlayerAbsSpaceIndex;
    /* 0x24 - 800F93CC */ char unk_24[1];
    /* 0x25 - 800F93CD */ s8 unk_25;
    /* 0x26 - 800F93CE */ char unk_26[2];
} GW_SYSTEM; //sizeof 0x28?

enum PlayerFlags {
    PLAYER_IS_CPU = 1,
    PLAYER_UNK_04 = 4
};

// typedef struct omObjData {
// /* 0x00 */ u16 stat;
// /* 0x02 */ s16 next_idx_alloc;
// /* 0x04 */ s16 prio;
// /* 0x06 */ s16 prev;
// /* 0x08 */ s16 next;
// /* 0x0A */ s16 next_idx;
// /* 0x0C */ s16 group;
// /* 0x0E */ s16 group_idx;
// /* 0x10 */ s32 unk_10;
// /* 0x14 */ void* func_ptr;
// /* 0x18 */ Vec trans;
// /* 0x24 */ Vec rot;
// /* 0x30 */ Vec scale;
// /* 0x3C */ u16 mdlcnt;
// // /* 0x3E */ char unk_3E[2];
// /* 0x40 */ s16* model;
// /* 0x44 */ u16 mtncnt;
// // /* 0x46 */ char unk_46[2];
// /* 0x48 */ s16* motion;
// /* 0x4C */ u8 work[4];
// /* 0x50 */ void* unk_50;
// } omObjData; //sizeof 0x54

// typedef struct Object_s {
// /* 0x00 */ struct Object_s *prev;
// /* 0x04 */ struct Object_s *next;
// /* 0x08 */ u8 unk8;
// /* 0x09 */ s8 unk9;
// /* 0x0A */ u16 flags;
// /* 0x0C */ Vec coords;
// // Three Vec groups (Scale?, Rotation?, Position?)
// /* 0x18 */ Vec rot;
// /* 0x24 */ Vec scale;
// /* 0x30 */ Vec velocity;
// /* 0x3C */ omObjData* omObj1;
// /* 0x40 */ omObjData* omObj2;
// /* 0x44 */ s16 unk44;
// /* 0x46 */ s16 unk46;
// } Object; //sizeof 0x48

// typedef struct UnkBoard2 {
// /* 0x00 */ s16 unk_00;
// /* 0x04 */ Object* obj;
// } UnkBoard2;

// typedef struct UnkEA790Struct {
//     /* 0x00 */ s16 unk_00;
//     /* 0x02 */ s16 unk_02;
//     /* 0x04 */ UnkBoard2** unk_04;
//     /* 0x08 */ Process* proc;
//     /* 0x0C */ s16 unk_0C;
//     /* 0x0E */ s16 unkE;                            /* inferred */
//     /* 0x10 */ OSMesgQueue unk10;                   /* inferred */
//     /* 0x28 */ void* unk28;                         /* inferred */
//     /* 0x2C */ char pad2C[0x3C];                    /* maybe part of unk28[0x10]? */
//     /* 0x68 */ GW_PLAYER* player;
// } UnkEA790Struct;                                   /* size = 0x6C */

typedef struct omOvlHisData { //Object Manager History Data
/* 0x00 */ s32 overlayID;
/* 0x04 */ s16 event;
/* 0x06 */ u16 stat;
} omOvlHisData; //sizeof 0x08

typedef struct GW_PLAYER {
/* 0x00 */ u8 group; //for which group you belong to in a minigame
/* 0x01 */ u8 cpu_difficulty;
/* 0x02 */ u8 cpu_difficulty2; //copied from 0x01 for some reason..?
/* 0x03 */ u8 port;
/* 0x04 */ u8 character;
/* 0x05 */ char unk_05; //likely padding
/* 0x06 */ s16 stat;
/* 0x08 */ s16 coin;
/* 0x0A */ s16 coins_mg;
/* 0x0C */ s16 coins_mg_bonus; //coins won on current minigame, also stores battle placement briefly
/* 0x0E */ s16 stars;
/* 0x10 */ s16 cur_chain_index;
/* 0x12 */ s16 cur_space_index;
/* 0x14 */ s16 next_chain_index;
/* 0x16 */ s16 next_space_index;
/* 0x18 */ char unk_18;
/* 0x19 */ s8 item;
/* 0x1A */ s8 turn_status;
/* 0x1B */ s8 player_space_color; //(color for minigame dividing)
/* 0x1C */ s8 turn;
/* 0x1D */ char unk_1D[3];
/* 0x20 */ void* unk_20;
/* 0x24 */ Object* player_obj;
/* 0x28 */ s16 coins_total;
/* 0x2A */ s16 coinPrize; //used for coin star
/* 0x2C */ s8 happening_spaces_landed_on;
/* 0x2D */ s8 red_spaces_landed_on;
/* 0x2E */ s8 blue_spaces_landed_on;
/* 0x2F */ s8 chance_spaces_landed_on;
/* 0x30 */ s8 bowser_spaces_landed_on;
/* 0x31 */ s8 battle_spaces_landed_on;
/* 0x32 */ s8 item_spaces_landed_on;
/* 0x33 */ s8 bank_spaces_landed_on;
} GW_PLAYER __attribute__((aligned(4))); //sizeof 0x34
//P1 800FD2C0, P2 800FD2F4, P3 800FD328, P4 800FD35C

typedef struct {
    /* 0x00 */ u8 strIdx;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ s16 y;
    /* 0x04 */ omObjData* unk_04;
    /* 0x08 */ s16 winId;
    /* 0x0C */ char *buf;
    /* 0x10 */ char* unk_10;
} StrWindow; //sizeof 0x14

typedef struct SpriteStuff {
    /* 0x00 */ s8 unk_00;
    /* 0x01 */ s8 unk1;                             /* inferred */
    /* 0x02 */ s8 unk2[2];                             /* inferred */
    /* 0x04 */ char pad4[2];                        /* maybe part of unk2[4]? */
    /* 0x06 */ u8 unk_06;
    /* 0x07 */ char pad7[1];
    /* 0x08 */ s16 unk_08;
    /* 0x0A */ char padA[2];
    /* 0x0C */ s16 unk_0C;
    /* 0x0E */ char padE[2];
    /* 0x10 */ f32 xPos;
    /* 0x14 */ f32 yPos;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ f32 unk_24;
    /* 0x28 */ f32 unk_28;
    /* 0x2C */ f32 unk_2C;
    /* 0x30 */ s32 unk30;                           /* inferred */
    /* 0x34 */ char pad34[2];
    /* 0x36 */ s16 unk_36;
    /* 0x38 */ u8 unk_38[12];
    /* 0x44 */ s16 unk_44[2];
} SpriteStuff;                                      /* size = 0x48 */

typedef struct Vec2f {
    f32 x; //f32?
    f32 y; //f32?
} Vec2f; //sizeof 0x8

typedef struct RectF {
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
} RectF;

typedef struct UnkItemSprite2 {
    f32 unk_00;
    f32 unk_04;
} UnkItemSprite2; //sizeof 0x8

typedef struct HeapNode {
    s32 size;
    u8 heap_constant;
    u8 active; // bool
    struct HeapNode* prev;
    struct HeapNode* next;
} HeapNode;

typedef struct SpaceData {
/* 0x00 */ s8 unk_00;
/* 0x01 */ u8 space_type; // enum board_space_type
/* 0x02 */ s16 unk_02;
/* 0x04 */ s32 unk_04;
/* 0x08 */ Vec coords;
/* 0x14 */ Vec rot;
/* 0x20 */ void* event_list;
} SpaceData;

typedef struct UnkomOvl {
    s32 unk_00;
    u16 unk_04;
    char unk_06[2]; //unused pad?
} UnkomOvl;

#endif