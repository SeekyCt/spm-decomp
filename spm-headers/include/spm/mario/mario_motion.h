#pragma once

#include <common.h>
#include <spm/mario/mario.h>

CPP_WRAPPER(spm::mario_motion)

USING(spm::mario::MarioMotFuncs)
USING(spm::mario::MarioWork)
USING(spm::mario::MarioJumpFallPara)

void marioMotion();

void marioChgMot(s32 nextMotionId);

void marioChgMotSub(s32 motionId, s32 param_2);
UNKNOWN_FUNCTION(marioChgMot2)
UNKNOWN_FUNCTION(marioClearJumpPara)
UNKNOWN_FUNCTION(func_801435a0)
void marioSetJumpPara();
UNKNOWN_FUNCTION(marioSetFallPara)
UNKNOWN_FUNCTION(func_801440a0)
UNKNOWN_FUNCTION(func_801440f4)
UNKNOWN_FUNCTION(marioGetJumpParaDef)
UNKNOWN_FUNCTION(func_801442b4)
UNKNOWN_FUNCTION(func_801444d0)
f32 marioCalcFramesToPeak(f32 param_1, f32 param_2, f32 param_3, f32 param_4);
f32 marioCalcFramesToTerminalVel(f32 initJumpYSpeed, f32 jumpAccel, f32 param_3, f32 param_4,
                                 f32 terminalVelocity);
f32 marioSetJumpParaDirect(f32 param_1, f32 param_2, f32 param_3, f32 param_4);
UNKNOWN_FUNCTION(func_80144cf4)
UNKNOWN_FUNCTION(func_80144de4)
UNKNOWN_FUNCTION(func_80144e44)
UNKNOWN_FUNCTION(func_80144ebc)
UNKNOWN_FUNCTION(func_80144f44)
UNKNOWN_FUNCTION(func_8014503c)
UNKNOWN_FUNCTION(func_801450f8)
UNKNOWN_FUNCTION(func_80145108)
UNKNOWN_FUNCTION(func_80145174)
void marioJump();
void marioFall();
UNKNOWN_FUNCTION(marioLandCamShake)
UNKNOWN_FUNCTION(marioLandon)
UNKNOWN_FUNCTION(func_80146448)
UNKNOWN_FUNCTION(func_8014651c)
s32 marioEndMotIfJump();
UNKNOWN_FUNCTION(func_801466a8)
UNKNOWN_FUNCTION(func_8014680c)
UNKNOWN_FUNCTION(func_801468c8)
UNKNOWN_FUNCTION(func_80146ae8)
UNKNOWN_FUNCTION(func_80146cf0)
UNKNOWN_FUNCTION(func_80146e00)
UNKNOWN_FUNCTION(func_80146e24)
bool func_80146f0c();
UNKNOWN_FUNCTION(func_8014701c)
UNKNOWN_FUNCTION(func_801470d8)
UNKNOWN_FUNCTION(func_801471e8)
UNKNOWN_FUNCTION(func_801472b4)
UNKNOWN_FUNCTION(func_801472ec)
UNKNOWN_FUNCTION(func_8014744c)
void marioChangeCharacter(s8 charMode);
void _marioChangeCharacter(s8 character);
UNKNOWN_FUNCTION(func_80147748)
UNKNOWN_FUNCTION(mot_character_change)

void marioChangePixl(s32 prevPixl, s32 newPixl);

UNKNOWN_FUNCTION(func_80147f14)
UNKNOWN_FUNCTION(mot_pixl_change)

s32 marioCheckCharAbilityCanUse();

UNKNOWN_FUNCTION(func_801487b0)
UNKNOWN_FUNCTION(marioChgMotCharAbility)
UNKNOWN_FUNCTION(func_80148870)
UNKNOWN_FUNCTION(func_80148928)
UNKNOWN_FUNCTION(mot_dummy)
UNKNOWN_FUNCTION(mot_22)
UNKNOWN_FUNCTION(mot_23)
void func_80148c28(MarioWork * mw, s32 param_2, s32 param_3);
UNKNOWN_FUNCTION(func_80149680)
UNKNOWN_FUNCTION(func_801496cc)
UNKNOWN_FUNCTION(mot_parasol_guard)
UNKNOWN_FUNCTION(mot_75_post)
UNKNOWN_FUNCTION(func_80149f90)
UNKNOWN_FUNCTION(func_8014a0f0)
UNKNOWN_FUNCTION(func_8014a2bc)
UNKNOWN_FUNCTION(mot_fire)
UNKNOWN_FUNCTION(mot_fire_post)
UNKNOWN_FUNCTION(func_8014ab68)
UNKNOWN_FUNCTION(func_8014abf8)
UNKNOWN_FUNCTION(func_8014acbc)
UNKNOWN_FUNCTION(mot_talk)
UNKNOWN_FUNCTION(mot_29)
UNKNOWN_FUNCTION(func_8014b518)
UNKNOWN_FUNCTION(mot_28)
UNKNOWN_FUNCTION(mot_28_post)
UNKNOWN_FUNCTION(mot_31)
UNKNOWN_FUNCTION(mot_31_post)
UNKNOWN_FUNCTION(mot_32)
UNKNOWN_FUNCTION(mot_32_post)
UNKNOWN_FUNCTION(mot_33)
UNKNOWN_FUNCTION(func_8014be7c)
UNKNOWN_FUNCTION(mot_34)
UNKNOWN_FUNCTION(mot_34_post)

int boomerFuseMain(void * boomerWork);

extern MarioMotFuncs marioMotTbl[78]; // index motion id

extern f32 marioJumpFallParaDefs[4][15]; // index character id

CPP_WRAPPER_END()
