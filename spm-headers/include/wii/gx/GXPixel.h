#pragma once

#include <common.h>
#include <wii/gx/GXTypes.h>
#include <wii/mtx.h>

CPP_WRAPPER(wii::gx)

USING(wii::mtx::Mtx44)

typedef struct _GXFogAdjTable
{
    u16 r[10]; ///< [+0x0]
} GXFogAdjTable;
SIZE_ASSERT(GXFogAdjTable, 0x14)

#define GX_FOG_ADJ_TABLE_SZ 10

void GXSetFog(GXFogType type, GXColor color, f32 start, f32 end, f32 near, f32 far);
void GXSetFogRangeAdj(GXBool enable, u16 center, const GXFogAdjTable * table);
void GXSetBlendMode(GXBlendMode mode, GXBlendFactor src, GXBlendFactor dst, GXLogicOp op);
void GXSetColorUpdate(GXBool enable);
void GXSetAlphaUpdate(GXBool enable);
void GXSetZMode(GXBool enableTest, GXCompare func, GXBool enableUpdate);
void GXSetZCompLoc(GXBool beforeTex);
void GXSetPixelFmt(GXPixelFmt pixelFmt, GXZFmt16 zFmt);
void GXSetDither(GXBool enable);
void GXSetDstAlpha(GXBool enable, u8 alpha);
void GXSetFieldMask(GXBool enableEven, GXBool enableOdd);
void GXSetFieldMode(GXBool texLOD, GXBool adjustAR);

CPP_WRAPPER_END()
