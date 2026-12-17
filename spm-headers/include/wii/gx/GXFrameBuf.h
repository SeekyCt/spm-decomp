#pragma once

#include <common.h>
#include <wii/gx/GXTypes.h>

CPP_WRAPPER(wii::gx)

#define GX_VFILTER_SZ 7

typedef struct _GXRenderModeObj
{
    u32 tvInfo; ///< [+0x0]
    u16 fbWidth; ///< [+0x4]
    u16 efbHeight; ///< [+0x6]
    u16 xfbHeight; ///< [+0x8]
    u16 viXOrigin; ///< [+0xA]
    u16 viYOrigin; ///< [+0xC]
    u16 viWidth; ///< [+0xE]
    u16 viHeight; ///< [+0x10]
    u32 xfbMode; ///< [+0x14]
    GXBool field_rendering; ///< [+0x18]
    GXBool aa; ///< [+0x19]
    u8 sample_pattern[12][2]; ///< [+0x1A]
    u8 vfilter[GX_VFILTER_SZ]; ///< [+0x32]
} GXRenderModeObj;
SIZE_ASSERT(GXRenderModeObj, 0x3c)

extern GXRenderModeObj GXNtsc480IntDf;
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXEurgb60Hz480IntDf;
extern GXRenderModeObj GXMpal480IntDf;

UNKNOWN_FUNCTION(GXAdjustForOverscan)

void GXSetDispCopySrc(u16 x, u16 y, u16 w, u16 h);
void GXSetTexCopySrc(u16 x, u16 y, u16 w, u16 h);

void GXSetDispCopyDst(u16 w, u16 numXfbLines);
void GXSetTexCopyDst(u16 w, u16 h, GXTexFmt fmt, GXBool mipmap);
UNKNOWN_FUNCTION(GXSetDispCopyFrame2Field)

void GXSetCopyClamp(GXCopyClamp clamp);

f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight);
void GXSetDispCopyYScale(f32 scaleY);

void GXSetCopyClear(GXColor color, u32 z);
void GXSetCopyFilter(GXBool, const u8 sample_pattern[12][2], GXBool,
                     const u8 vfilter[GX_VFILTER_SZ]);

UNKNOWN_FUNCTION(GXSetDispCopyGamma)
void GXCopyDisp(void *, GXBool);
void GXCopyTex(void *, GXBool);

UNKNOWN_FUNCTION(GXClearBoundingBox)
UNKNOWN_FUNCTION(GXReadBoundingBox)

CPP_WRAPPER_END()
