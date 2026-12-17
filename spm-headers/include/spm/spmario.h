/*
    spmario contains the main functions and variables of the game
    In TTYD, this file was named mariost
*/

#pragma once

#include <common.h>
#include <spm/swdrv.h>
#include <wii/mtx.h>
#include <wii/os.h>

CPP_WRAPPER(spm::spmario)

USING(spm::swdrv::SwCoinEntry)
USING(wii::os::OSThread)
USING(wii::os::OSTime)
USING(wii::mtx::Vec3)

#define SPMARIO_FLAG_1 1
#define SPMARIO_FLAG_2 2
#define SPMARIO_FLAG_4 4
#define SPMARIO_FLAG_8 8

typedef struct
{
    u32 flags; ///< [0x0]
    s32 fps;  ///< [0x4] not read from save file
    s32 language;  ///< [0x8] not read from save file
    u32 discIsEjected; ///< [0xC]
    u32 systemLevelFlags; ///< [0x10]
    u32 frameCounter; ///< [0x14]
    u16 framebufferWidth; ///< [0x18]
    u16 framebufferHeight; ///< [0x1A]
    f32 gameSpeed; ///< [0x1C]
    char saveName[32]; ///< [0x20]
    s32 lastSaveLoaded;  ///< [0x40] not read from save file
    char mapName[32]; ///< [0x44]
    char doorName[32]; ///< [0x64]
    char gameOverMapName[32]; ///< [0x84]
    char prevMapName[32]; ///< [0xA4]
    u8 unknown_0xc4[0xc8 - 0xc4]; ///< [0xC4]
    OSTime lastSaveUpdateTime;  ///< [0xC8] last time save file in memory was written to
    Vec3 savePosition; ///< [0xD0]
    s32 saveFileId; ///< [0xDC]
    u32 unknown_0xe0;  ///< [0xE0] not read from save file
    u8 unknown_0xe4[0xf8 - 0xe4]; ///< [0xE4]
    OSTime time; ///< [0xF8]
    OSTime timePlayed; ///< [0x100]
    u8 unknown_0x108[0x110 - 0x108]; ///< [0x108]
    OSTime lastSaveLoadTime; ///< [0x110]
    u8 unknown_0x118[0x138 - 0x118]; ///< [0x118]
    OSTime lastButtonPressTime;  ///< [0x138] uncertain
    s32 gsw0;  ///< [0x140] first GSW is a full word
    u32 gswf[256];  ///< [0x144] 8192 flags
    s8 gsw[2048];  ///< [0x544] index 0 used in favour of gsw0
    u32 lswf[16];  ///< [0xD44] 512 flags
    u8 lsw[1024]; ///< [0xD84]
    SwCoinEntry coinEntries[32]; ///< [0x1184]
    u8 unknown_0x1a84[0x1b00 - 0x1a84]; ///< [0x1A84]
    bool disableRumble[4];  ///< [0x1B00] overrides to force off wpadmgr's enableRumble, index
                            ///< controller id
    u8 unknown_0x1b04[0x1b08 - 0x1b04]; ///< [0x1B04]
} SpmarioGlobals;
SIZE_ASSERT(SpmarioGlobals, 0x1b08)
extern SpmarioGlobals * gp;
extern SpmarioGlobals spmario;

DECOMP_STATIC(OSThread * spmario_pMainThread)
extern s32 _spmarioSystemLevel;
DECOMP_STATIC(s32 spmario_resetCode)
DECOMP_STATIC(s8 spmario_doReturnToMenu)
DECOMP_STATIC(s8 spmario_doHomeButtonRestart)
DECOMP_STATIC(s8 spmario_doShutdown)
DECOMP_STATIC(s8 spmario_doResetButtonRestart)
DECOMP_STATIC(s32 spmario_startTick)
DECOMP_STATIC(s32 spmario_unusedZero)

void spmarioInit();
void spmarioMain();
void spmarioDisp();
void spmarioSystemLevel(s32 level);
s32 spmarioGetSystemLevel();
DECOMP_STATIC(UNKNOWN_FUNCTION(spmario_viPostCallback))
DECOMP_STATIC(UNKNOWN_FUNCTION(spmario_wiiDvdCheckThread))
DECOMP_STATIC(UNKNOWN_FUNCTION(spmario_wiiRumbleCheck))
void resetButtonRestart();
void shutdownConsole();
void homeButtonRestart();
void returnToWiiMenu();

CPP_WRAPPER_END()
