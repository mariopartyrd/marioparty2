#include "common.h"
#include "game/object.h"
#include "game/malloc.h"
#include "game/hmfman.h"
#include "game/data.h"
#include "43E90.h"

//matches ECA50.c in mp3

typedef struct UnkStruct {
    s32 unk_00;
    s32 unk_04;
    f32 unk_08;
    f32 unk_0C;
} UnkStruct;

typedef struct UnkObj {
    Object *unk_00;
    f32 unk_04;
} UnkObj;

extern u8 D_80102720_103320;
extern u16 D_80101330_101F30;
extern Object* D_800DF3A0_DFFA0;
extern u16 D_800DF3A4_DFFA4;
extern s16 D_800DF3A8_DFFA8[128];
extern UnkStruct D_800CB160_CBD60[];

void MBVecDirGet(Vec *arg0, Vec *arg1, Vec *arg2);
s32 func_80029AFC_2A6FC(s16);
void Hu3DModelScaleSet(s16 arg0, f32 x, f32 y, f32 z);
s16 func_80029E14_2AA14(s16);
void func_80043A60_44660(omObjData*);
s16 func_80018A98_19698(s32, s32);
void func_80029E80_2AA80(s16, s16, s16);
void func_80029EDC_2AADC(s16, s16);
s16 func_800432E8_43EE8(s32);
static void func_80043C64_44864(omObjData* arg0);
void func_80039018_39C18(s16);
s32 func_8002C8B8_2D4B8(void*, s32);
f32 MBBackMdlScaleGet(void);
f32 MBCameraZoomGet(void);
void MBCameraZoomSet(f32 zoom);
f32 MBVecAngleGet(Vec *arg0);
void MBModelAttrSetDispOff(Object* arg0);
void MBModelAttrSetDispOn(Object* arg0);
void MBCamera3Dto2D(Vec* arg0, f32* arg1);
void func_8002C9C0_2D5C0(s16, s16);
void func_800283DC_28FDC(s32);
void func_800298A4_2A4A4(s16, s32, s32);
s32 func_80027D3C_2893C(s16);
void func_80029BF0_2A7F0(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4);
f32 func_80029CE4_2A8E4(s16);
f32 func_80029D0C_2A90C(s16);

static void func_80043290_43E90(void) {
    s32 i;
    
    for (i = 0; i < ARRAY_COUNT(D_800DF3A8_DFFA8); i++) {
        D_800DF3A8_DFFA8[i] = 0;
    }
}

static s16 MBMotionLock(s16 arg0) {
    D_800DF3A8_DFFA8[arg0]++;
    return arg0;
}

s16 func_800432E8_43EE8(s32 arg0) {
    s16 res = func_8002C8B8_2D4B8(DataRead(arg0), 8);
    D_800DF3A8_DFFA8[res]++;
    return res;
}

void MBMotionKill(s16 arg0) {
    if (D_800DF3A8_DFFA8[arg0] != 0) {
        D_800DF3A8_DFFA8[arg0]--;
        if (D_800DF3A8_DFFA8[arg0] == 0) {
            func_80039018_39C18(arg0);
        }
    }
}

static s16 func_80043388_43F88(s16 arg0) {
    if (D_800DF3A8_DFFA8[arg0] != 0){
        D_800DF3A8_DFFA8[arg0]++;
        return arg0;
    }
    return -1;
}

void MBModelInit(void) {
    D_800DF3A0_DFFA0 = NULL;
    D_800DF3A4_DFFA4 = 0;
    D_80101330_101F30 = 1;
    func_80043290_43E90();
}

void MBModelClose(void) {
    while (D_800DF3A0_DFFA0 != NULL) {
        MBModelKill(D_800DF3A0_DFFA0);
    }
}

static Object *func_8004344C_4404C(void) {
    Object *temp_v0;

    temp_v0 = HuMemMemoryAllocTemp(sizeof(Object));
    if (temp_v0 != NULL) {
        D_800DF3A4_DFFA4++;
        temp_v0->prev = D_800DF3A0_DFFA0;
        temp_v0->next = NULL;
        if (D_800DF3A0_DFFA0 != NULL) {
            D_800DF3A0_DFFA0->next = temp_v0;
        }
        D_800DF3A0_DFFA0 = temp_v0;
        temp_v0->flags = 8;
        HuVecCopyXYZ(&temp_v0->coords, 0.0f, 0.0f, 0.0f);
        HuVecCopyXYZ(&temp_v0->rot, 0.0f, 0.0f, 1.0f);
        HuVecCopyXYZ(&temp_v0->scale, 1.0f, 1.0f, 1.0f);
        temp_v0->velocity.x = 0.0f;
        temp_v0->velocity.y = 0.0f;
        temp_v0->velocity.z = 0.0f;
        temp_v0->unk44 = -1;
        temp_v0->unk46 = -1;
    }
    return temp_v0;
}

Object *func_80043510_44110(u8 arg0, u32* arg1) {
    Object *object;
    omObjData *objData;
    UnkObj *work;
    s16 mdlIdx;
    s16 motionCnt;
    s16 i;

    motionCnt = 0;

    object = func_8004344C_4404C();
    if (object != NULL) {
        object->unk8 = arg0;

        if (arg1 != NULL) {
            motionCnt = arg1[0];
            arg1++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, func_80043A60_44660);

        mdlIdx = func_80018A98_19698(D_800CB160_CBD60[object->unk8].unk_00, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        func_80029E80_2AA80(mdlIdx, 2, 2);
        func_80029EDC_2AADC(mdlIdx, 1);
        Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);
        
        if (func_80029E14_2AA14(mdlIdx) != 0xFF) {
            object->unk44 = MBMotionLock(func_80029E14_2AA14(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(UnkObj));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = D_800CB160_CBD60[object->unk8].unk_08;

        for (i = 0; i < motionCnt; i++) {
            objData->motion[i] = func_800432E8_43EE8(*arg1++);
        }

        if (D_800CB160_CBD60[object->unk8].unk_0C > 0.0f) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, func_80043C64_44864);
            if (_CheckFlag(0xD) == 0) {
                mdlIdx = func_80018A98_19698(D_800CB160_CBD60[object->unk8].unk_04, 0x229);
            } else {
                mdlIdx = func_80018A98_19698(D_800CB160_CBD60[object->unk8].unk_04, 0x2A9);
            }
            
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            func_80029EDC_2AADC(mdlIdx, 1);
            Hu3DModelScaleSet(mdlIdx, 0.0f, 0.0f, 0.0f);

            work = HuMemMemoryAllocTemp(sizeof(UnkObj));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = D_800CB160_CBD60[object->unk8].unk_0C;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

Object *MBModelFileCreate(s32 arg0, s32 arg1, f32 arg2, f32 arg3, u32 *arg4) {
    Object *object;
    omObjData *objData;
    UnkObj *work;
    s16 mdlIdx;
    s16 motionCnt;
    s16 i;

    motionCnt = 0;

    object = func_8004344C_4404C();
    if (object != NULL) {
        object->unk8 = 0xFF;

        if (arg4 != NULL) {
            motionCnt = arg4[0];
            arg4++;
        }

        objData = object->omObj1 = omAddObj(0x4000, 1, motionCnt, -1, func_80043A60_44660);

        mdlIdx = func_80018A98_19698(arg0, 0x6A9);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        func_80029E80_2AA80(mdlIdx, 2, 2);
        func_80029EDC_2AADC(mdlIdx, 1);
        if (func_80029E14_2AA14(mdlIdx) != 0xFF) {
            object->unk44 = MBMotionLock(func_80029E14_2AA14(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(UnkObj));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = arg2;

        for (i = 0; i < motionCnt; i++) {
            objData->motion[i] = func_800432E8_43EE8(*arg4++);
        }

        if ((arg1 >= 0) && (arg3 > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, func_80043C64_44864);
            mdlIdx = func_80018A98_19698(arg1, 0x229);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            func_80029EDC_2AADC(mdlIdx, 1);

            work = HuMemMemoryAllocTemp(sizeof(UnkObj));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = arg3;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

void func_80043A60_44660(omObjData *playerObj) {
    f32 sp10[2];
    Object *temp_s0;
    UnkObj *temp_s2;

    temp_s2 = playerObj->data;
    temp_s0 = temp_s2->unk_00;

    if ((D_80102720_103320 == 0) || (temp_s0->flags & 0x10)) {
        if (temp_s0->velocity.z != 0.0f) {
            temp_s0->velocity.y += temp_s0->velocity.z;
            temp_s0->velocity.x = temp_s0->velocity.x + temp_s0->velocity.y;
            if (temp_s0->velocity.x < 0.0f) {
                temp_s0->velocity.x = 0.0f;
                temp_s0->velocity.y = 0.0f;
                temp_s0->velocity.z = 0.0f;
            }
        }
    }

    if (!(D_80101330_101F30 & 1)) {
        MBModelAttrSetDispOff(temp_s0);
        return;
    }

    if (!(temp_s0->flags & 8)) {
        MBModelAttrSetDispOff(temp_s0);
        return;
    }

    if (temp_s0->flags & 2) {
        MBCamera3Dto2D(&temp_s0->coords, sp10);
        if ((sp10[0] > 370.0f) ||
            (sp10[0] < -50.0f) ||
            (sp10[1] > 290.0f) ||
            (sp10[1] < -20.0f)) {
            MBModelAttrSetDispOff(temp_s0);
            return;
        }
    }
    MBModelAttrSetDispOn(temp_s0);

    if (!(temp_s0->flags & 4)) {
        playerObj->rot.y = MBVecAngleGet(&temp_s0->rot);
    }

    playerObj->trans.x = temp_s0->coords.x;
    playerObj->trans.y = temp_s0->coords.y + temp_s0->velocity.x;
    playerObj->trans.z = temp_s0->coords.z;
    playerObj->scale.x = temp_s0->scale.x * temp_s2->unk_04 * MBBackMdlScaleGet();
    playerObj->scale.y = temp_s0->scale.y * temp_s2->unk_04 * MBBackMdlScaleGet();
    playerObj->scale.z = temp_s0->scale.z * temp_s2->unk_04 * MBBackMdlScaleGet();
}

static void func_80043C64_44864(omObjData* arg0) {
    f32 var_f20;
    Object* temp_s0;
    UnkObj* temp_s2;

    temp_s2 = (UnkObj*)arg0->data;
    temp_s0 = temp_s2->unk_00;
    var_f20 = 1.0f;
    arg0->rot.y = MBVecAngleGet(&temp_s0->rot);
    if (temp_s0->flags & 1) {
        var_f20 = 0.0f;
    } else {
        if (temp_s0->velocity.x != 0.0f) {
            var_f20 = 1.0f - (temp_s0->velocity.x / 700.0f);
            if (var_f20 <= 0.0f) {
                var_f20 = 0.0f;
            }
            if (var_f20 >= 1.0f) {
                var_f20 = 1.0f;
            }
        }
    }
    arg0->scale.x = var_f20 * temp_s0->scale.x * temp_s2->unk_04 * MBBackMdlScaleGet();
    arg0->scale.y = MBBackMdlScaleGet();
    arg0->scale.z = var_f20 * temp_s0->scale.z * temp_s2->unk_04 * MBBackMdlScaleGet();
    arg0->trans.x = temp_s0->coords.x;
    arg0->trans.y = temp_s0->coords.y;
    arg0->trans.z = temp_s0->coords.z;
}

void MBModelTempAllocFree(Object* arg0) {
    func_80029AFC_2A6FC(arg0->omObj1->model[0]);
    
    if (arg0->omObj2 != NULL) {
        func_80029AFC_2A6FC(arg0->omObj2->model[0]);
    }
}

void func_80043DF4_449F4(Object* object, u8 arg1) {
    s16 temp_v0;
    f32* dataTemp;

    object->unk8 = arg1;
    func_8002C9C0_2D5C0(object->omObj1->model[0], -1);
    func_800283DC_28FDC(object->omObj1->model[0]);
    if (object->unk44 != -1) {
        MBMotionKill(object->unk44);
    }
    temp_v0 = func_80018A98_19698(D_800CB160_CBD60[object->unk8].unk_00, 0x6A9);
    object->omObj1->model[0] = temp_v0;
    func_80029E80_2AA80(temp_v0, 2, 2);
    func_80029EDC_2AADC(temp_v0, 1);
    
    dataTemp = object->omObj1->data;
    dataTemp[1] = D_800CB160_CBD60[object->unk8].unk_08;
    
    if (func_80029E14_2AA14(temp_v0) != 0xFF) {
        object->unk44 = MBMotionLock(func_80029E14_2AA14(temp_v0));
    } else {
        object->unk44 = -1;
    }

    if (object->omObj2 != NULL) {
        func_800283DC_28FDC(object->omObj2->model[0]);
        temp_v0 = func_80018A98_19698(D_800CB160_CBD60[object->unk8].unk_04, 0x229);
        object->omObj2->model[0] = temp_v0;
        func_80029EDC_2AADC(temp_v0, 1);
        
        dataTemp = object->omObj2->data;
        dataTemp[1] = D_800CB160_CBD60[object->unk8].unk_0C;
    }
}

Object *MBModelLinkCreate(Object *src) {
    Object *object;
    omObjData *objData;
    UnkObj *work;
    HmfModel *model;
    s16 mdlIdx;
    s16 i;

    object = func_8004344C_4404C();
    if (object != NULL) {
        object->unk8 = src->unk8;

        objData = object->omObj1 = omAddObj(0x4000, 1, src->omObj1->mtncnt, -1, func_80043A60_44660);

        mdlIdx = func_80027D3C_2893C(src->omObj1->model[0]);
        omSetStatBit(objData, 0x80);
        objData->model[0] = mdlIdx;
        omSetRot(objData, 0.0f, 0.0f, 0.0f);
        func_80029E80_2AA80(mdlIdx, 2, 2);
        func_80029EDC_2AADC(mdlIdx, 1);

        if (func_80029E14_2AA14(mdlIdx) != 0xFF) {
            object->unk44 = func_80043388_43F88(func_80029E14_2AA14(mdlIdx));
        }

        work = HuMemMemoryAllocTemp(sizeof(UnkObj));
        objData->data = work;
        work->unk_00 = object;
        work->unk_04 = D_800CB160_CBD60[object->unk8].unk_08;

        for (i = 0; i < src->omObj1->mtncnt; i++) {
            objData->motion[i] = func_80043388_43F88(src->omObj1->motion[i]);
        }

        if ((D_800CB160_CBD60[object->unk8].unk_0C > 0.0f)) {
            objData = object->omObj2 = omAddObj(0x4000, 1, 0, -1, func_80043C64_44864);

            mdlIdx = func_80027D3C_2893C(src->omObj2->model[0]);
            omSetStatBit(objData, 0x80);
            objData->model[0] = mdlIdx;
            omSetRot(objData, 0.0f, 0.0f, 0.0f);
            func_80029EDC_2AADC(mdlIdx, 1);

            work = HuMemMemoryAllocTemp(sizeof(UnkObj));
            objData->data = work;
            work->unk_00 = object;
            work->unk_04 = D_800CB160_CBD60[object->unk8].unk_0C;
        } else {
            object->omObj2 = NULL;
        }
    }
    return object;
}

void MBModelAttrSetDispOn(Object* arg0) {
    func_800298A4_2A4A4(arg0->omObj1->model[0], 4, 0);
    if (arg0->omObj2 != NULL) {
        func_800298A4_2A4A4(arg0->omObj2->model[0], 4, 0);
    }
}

void MBModelDispOn(Object* arg0) {
    MBModelAttrSetDispOn(arg0);
    arg0->flags |= 8;
}

void MBModelAttrSetDispOff(Object* arg0) {
    func_800298A4_2A4A4(arg0->omObj1->model[0], 4, 4);
    if (arg0->omObj2 != NULL) {
        func_800298A4_2A4A4(arg0->omObj2->model[0], 4, 4);
    }
}

void MBModelDispOff(Object* arg0) {
    MBModelAttrSetDispOff(arg0);
    arg0->flags &= ~8;
}

void MBModelKill(Object* arg0) {
    s32 i;

    if (arg0->prev != NULL) {
        arg0->prev->next = arg0->next;
    }
    if (arg0->next != NULL) {
        arg0->next->prev = arg0->prev;
    } else {
        D_800DF3A0_DFFA0 = arg0->prev;
    }
    func_8002C9C0_2D5C0(arg0->omObj1->model[0], -1);
    func_800283DC_28FDC(arg0->omObj1->model[0]);
    if (arg0->omObj2 != NULL) {
        func_800283DC_28FDC(arg0->omObj2->model[0]);
    }

    for (i = 0; i < arg0->omObj1->mtncnt; i++) {
        MBMotionKill(arg0->omObj1->motion[i]);
    }
    
    if (arg0->unk44 != -1) {
        MBMotionKill(arg0->unk44);
    }
    
    HuMemMemoryFreeTemp(arg0->omObj1->data);
    
    arg0->omObj1->data = NULL;
    omDelObj(arg0->omObj1);
    
    if (arg0->omObj2 != NULL) {
        HuMemMemoryFreeTemp(arg0->omObj2->data);
        arg0->omObj2->data = NULL;
        omDelObj(arg0->omObj2);
    }
    HuMemMemoryFreeTemp(arg0);
    D_800DF3A4_DFFA4 -= 1;
    
}

s32 func_8004445C_4505C(Object* arg0) {
    Object* var_v0;

    var_v0 = D_800DF3A0_DFFA0;
    
    while (var_v0 != NULL) {
        if (var_v0 == arg0) {
            return 1;
        }
        var_v0 = var_v0->prev;       
    }
    
    return 0;
}

void MBMotionSet(Object* arg0, s16 arg1, u16 arg2) {
    s16 var_v1;

    if (arg1 == -1) {
        var_v1 = arg0->unk44;
        arg0->unk46 = arg1;
    } else {
        var_v1 = arg0->omObj1->motion[arg1];
        arg0->unk46 = arg1;
    }
    func_8002C9C0_2D5C0(arg0->omObj1->model[0], var_v1);
    func_80029E80_2AA80(arg0->omObj1->model[0], -1, arg2);
}

void MBMotionShiftSet(Object* arg0, s16 arg1, s32 arg2, s32 arg3, u16 arg4) {
    s16 var;
    
    if (arg1 == -1) {
        var = arg0->unk44;
        arg0->unk46 = arg1;
    } else {
        var = arg0->omObj1->motion[arg1];
        arg0->unk46 = arg1;
    }
    func_80029BF0_2A7F0(arg0->omObj1->model[0], var, arg2, arg3, arg4);
}

u16 func_800445B8_451B8(Object* arg0) {
    s16 mdl;
    s32 var_s1;

    var_s1 = 0;
    mdl = arg0->omObj1->model[0];
    if (func_80029CE4_2A8E4(mdl) == func_80029D0C_2A90C(mdl)) {
        var_s1 = 1;
    }
    return var_s1;
}

static void func_80044620_45220(omObjData* arg0) {
    Object* temp_s1;

    temp_s1 = arg0->data;
    arg0->work[1]--;
    if (arg0->work[1] == 0) {
        temp_s1->rot.x = arg0->rot.x;
        temp_s1->rot.y = arg0->rot.y;
        temp_s1->rot.z = arg0->rot.z;
        arg0->data = NULL;
        omDelObj(arg0);
        return;
    }
    
    arg0->scale.y += arg0->scale.x;
    temp_s1->rot.x = sindf(arg0->scale.y);
    temp_s1->rot.y = 0.0f;
    temp_s1->rot.z = cosdf(arg0->scale.y);
}

omObjData* func_800446B4_452B4(Object* arg0, Vec* arg1, s32 arg2) {
    Vec sp18;
    f32 var_f20;
    f32 var_f4;
    omObjData* temp_v0;

    MBVecDirGet(&arg0->coords, arg1, &sp18);
    temp_v0 = omAddObj(0x1000, 0, 0, -1, func_80044620_45220);
    temp_v0->work[1] = arg2;
    temp_v0->rot.x = sp18.x;
    temp_v0->rot.y = sp18.y;
    temp_v0->rot.z = sp18.z;
    var_f20 = MBVecAngleGet(&arg0->rot);
    var_f4 = MBVecAngleGet(&sp18);
    if ((var_f4 < var_f20)) {
        if ((var_f20 - var_f4) >= 180.0f) {
            var_f4 += 360.0f;
        }
    } else if ((var_f4 - var_f20 ) >= 180.0f) {
        var_f20 += 360.0f;
    }
    temp_v0->scale.y = var_f20;
    temp_v0->scale.x = (var_f4 - var_f20) / (f32) arg2;
    temp_v0->data = arg0;
    return temp_v0;
}
