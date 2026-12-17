#pragma once

#include <common.h>
#include <spm/effdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::eff_fire)

USING(spm::effdrv::EffEntry)
USING(wii::mtx::Vec3)
USING(wii::gx::GXColor)

// ...

typedef struct
{
    s32 type; ///< [0x0]
    Vec3 pos; ///< [0x4]
    GXColor color;  ///< [0x10] idk man it's probably an rgba field
    s32 duration; ///< [0x14]
    u8 unknown_0x18[0x50 - 0x18]; ///< [0x18]
} EffFire;
SIZE_ASSERT(EffFire, 0x50)

EffEntry * effFireEntry(f32 x, f32 y, f32 z, f32 scale, s32 type, s32 duration);

// ...

CPP_WRAPPER_END()
