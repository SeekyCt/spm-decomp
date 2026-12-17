#pragma once

#include <common.h>
#include <spm/filemgr.h>
#include <wii/gx.h>

CPP_WRAPPER(spm::eff_sub)

USING(spm::filemgr::FileEntry)
USING(wii::gx::GXColor)
USING(wii::mtx::Mtx34)

typedef struct
{
    u8 unknown_0x00[0x40 - 0x00]; ///< [0x0]
} EffdataHeader;
SIZE_ASSERT(EffdataHeader, 0x40)

typedef struct
{
    FileEntry * activeTplFile; ///< [0x0]
    FileEntry * activeDatFile; ///< [0x4]
    void * datBody; ///< [0x8]
    FileEntry * effdataTplFile; ///< [0xC]
    FileEntry * effdataDatFile; ///< [0x10]
    u8 unknown_0x014[0x78 - 0x14]; ///< [0x14]
    f32 dispBoundaryOriginX; ///< [0x78]
    f32 dispBoundaryOriginZ; ///< [0x7C]
    f32 dispBoundaryWidthX; ///< [0x80]
    f32 dispBoundaryWidthZ; ///< [0x84]
    u8 unknown_0x088[0xe0 - 0x88]; ///< [0x88]
    bool overrideEffColor; ///< [0xE0]
    GXColor overrideEffColMask1; ///< [0xE1]
    GXColor overrideEffColMask2; ///< [0xE5]
    u8 unknown_0x0e9[0x100 - 0xe9]; ///< [0xE9]
} EffSubWork;
SIZE_ASSERT(EffSubWork, 0x100)

DECOMP_STATIC(EffSubWork * effsub_wp)

void effSubMain();
void func_8005c47c(f32 p1, EffdataHeader * p2, s32 p3, Mtx34 p4, u8 p5, s32 p6);
void effSubDisp(u32 handle, Mtx34 mtx, double time);
void effSubSetColorOverride(bool enable, GXColor col1, GXColor col2);

CPP_WRAPPER_END()
