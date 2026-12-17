#pragma once

#include <common.h>
#include <wii/mtx.h>

// TODO: probably called statuswindow

CPP_WRAPPER(spm::hud)

USING(wii::mtx::Vec2)

typedef void(CountdownDoneCb)();

typedef struct
{
    s32 state; ///< [0x0]
    bool deplete; ///< [0x4]
    u8 pad_0x5[3]; ///< [0x5]
    s32 depleteProgress; ///< [0x8]
    f32 pos; ///< [0xC]
    f32 destPos; ///< [0x10]
    s32 pauseRelated; ///< [0x14]
} HudFlipTimeCell;
SIZE_ASSERT(HudFlipTimeCell, 0x18)

typedef struct
{
    u32 flags; ///< [0x0]
    u8 unknown_0x004[0x10 - 0x004]; ///< [0x4]
    f32 hudMoveProgress; ///< [0x10]
    f32 hudMoveLastShownYPos; ///< [0x14]
    f32 hudMoveTarget; ///< [0x18]
    f32 unknown_0x1c; ///< [0x1C]
    Vec2 basePos; ///< [0x20]
    u8 unknown_0x028[0x084 - 0x028]; ///< [0x28]
    HudFlipTimeCell flipTimeCells[10]; ///< [0x84]
    u8 unknown_0x174[0x178 - 0x174]; ///< [0x174]
    s32 countdownTimer; ///< [0x178]
    void * countdownCallback; ///< [0x17C]
    u8 unknown_0x180[0x190 - 0x180]; ///< [0x180]
} HudWork;
SIZE_ASSERT(HudWork, 0x190)

DECOMP_STATIC(HudWork * hud_wp)

void hudInit();
void hudReInit();
void hudLoadStats();
void hudMain();
void hudGetPos(f32 * x, f32 * y);
void hudUnhideAlt();
void hudHide();
void func_80199b0c();
void func_80199b5c();
void hudUnhide();
void hudUnblockDisp();
void hudBlockDisp();
void func_80199c9c();
void func_80199cb0();
void hudStartCountdown(u32 length, CountdownDoneCb * cb);
bool hudCheckStatsDesynced();
void hudUpdateStats();
void hudDisp();
void hudRestoreFlipTimeCells();
void hudDepleteFlipTimeCell(s32 idx);
void func_8019b0dc();
void func_8019be84();
void func_8019bea8(f32 p1);

CPP_WRAPPER_END()
