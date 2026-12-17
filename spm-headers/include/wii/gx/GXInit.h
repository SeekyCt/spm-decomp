#pragma once

#include <common.h>

#include <wii/gx/GXFifo.h>
#include <wii/gx/GXTransform.h>

CPP_WRAPPER(wii::gx)

#if defined(__clang__)
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wnested-anon-types"
    #pragma clang diagnostic ignored "-Wgnu-anonymous-struct"
#elif defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wpedantic"
#endif

typedef struct _GXData
{
    union
    {
        Unk32 WORD_0x0;
        struct
        {
            u16 SHORT_0x0; ///< [+0x0]
            u16 lastWriteWasXF; ///< [+0x2]
        };
    }; ///< [+0x0]
    u16 SHORT_0x4;
    u16 vlim; ///< [+0x6]
    u32 cpCtrlReg; ///< [+0x8]
    u32 cpStatReg; ///< [+0xC]
    char UNK_0x10[0x4];
    u32 vcdLoReg; ///< [+0x14]
    u32 vcdHiReg; ///< [+0x18]
    u32 vatA[GX_MAX_VTXFMT]; ///< [+0x1C]
    u32 vatB[GX_MAX_VTXFMT]; ///< [+0x3C]
    u32 vatC[GX_MAX_VTXFMT]; ///< [+0x5C]
    u32 linePtWidth; ///< [+0x7C]
    u32 matrixIndex0; ///< [+0x80]
    u32 matrixIndex1; ///< [+0x84]
    char UNK_0x88[0xA8 - 0x88];
    GXColor ambColors[2]; ///< [+0xA8]
    GXColor matColors[2]; ///< [+0xB0]
    u32 colorControl[4]; ///< [+0xB8]
    u32 texRegs[GX_MAX_TEXCOORD]; ///< [+0xC8]
    u32 dualTexRegs[GX_MAX_TEXCOORD]; ///< [+0xE8]
    u32 txcRegs[GX_MAX_TEXCOORD]; ///< [+0x108]
    char UNK_0x128[0x148 - 0x128];
    u32 scissorTL; ///< [+0x148]
    u32 scissorBR; ///< [+0x14C]
    char UNK_0x150[0x170 - 0x150];
    u32 ras1_iref; ///< [+0x170]
    u32 ind_imask; ///< [+0x174]
    u32 ras1_ss0; ///< [+0x178]
    u32 ras1_ss1; ///< [+0x17C]
    char UNK_0x180[0x220 - 0x180];
    u32 blendMode; ///< [+0x220]
    u32 dstAlpha; ///< [+0x224]
    u32 zMode; ///< [+0x228]
    u32 zControl; ///< [+0x22C]
    char UNK_0x230[0x254 - 0x230];
    u32 genMode; ///< [+0x254]
    char UNK_0x258[0x520 - 0x258];
    GXAttrType normalType; ///< [+0x520]
    GXBool normal; ///< [+0x524]
    GXBool binormal; ///< [+0x525]
    GXProjectionType projType; ///< [+0x528]
    f32 proj[GX_PROJECTION_SZ - 1]; ///< [+0x52C]
    union
    {
        struct
        {
            f32 vpOx; ///< [+0x544]
            f32 vpOy; ///< [+0x548]
            f32 vpSx; ///< [+0x54C]
            f32 vpSy; ///< [+0x550]
            f32 vpNear; ///< [+0x554]
            f32 vpFar; ///< [+0x558]
        };
        f32 view[GX_VIEWPORT_SZ];
    }; ///< [+0x544]
    f32 offsetZ; ///< [+0x55C]
    f32 scaleZ; ///< [+0x560]
    char UNK_0x564[0x5F8 - 0x564];
    GXBool dlistActive; ///< [+0x5F8]
    GXBool dlistSave; ///< [+0x5F9]
    u8 BYTE_0x5FA;
    u8 vatDirtyFlags; ///< [+0x5FB]
    u32 gxDirtyFlags; ///< [+0x5FC]
} GXData;
SIZE_ASSERT(GXData, 0x600)

#ifdef __clang__
    #pragma clang diagnostic pop
#elif defined(__GNUC__)
    #pragma GCC diagnostic pop
#endif

extern GXData * const __GXData;

UNKNOWN_FUNCTION(__GXDefaultTexRegionCallback)
UNKNOWN_FUNCTION(__GXDefaultTlutRegionCallback)
UNKNOWN_FUNCTION(__GXShutdown)
UNKNOWN_FUNCTION(__GXInitRevisionBits)
GXFifoObj * GXInit(void *, u32);
UNKNOWN_FUNCTION(__GXInitGX)

CPP_WRAPPER_END()
