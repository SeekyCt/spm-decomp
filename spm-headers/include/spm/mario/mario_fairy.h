#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mario_fairy)

typedef struct
{
    u32 itemId; ///< [0x0]
    void * useFunc; ///< [0x4]
} FairyUseFuncDef;
SIZE_ASSERT(FairyUseFuncDef, 0x8)

DECOMP_STATIC(FairyUseFuncDef fairyUseFuncs[13])

s32 marioFairyUse();

CPP_WRAPPER_END()
