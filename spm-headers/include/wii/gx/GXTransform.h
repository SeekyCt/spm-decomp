#pragma once

#include <common.h>
#include <wii/gx/GXTypes.h>
#include <wii/mtx.h>

CPP_WRAPPER(wii::gx)

USING(wii::mtx::Mtx)
USING(wii::mtx::Mtx44)

#define GX_PROJECTION_SZ 7

// Projection field indices
#define GX_PROJECTION_TP 0
#define GX_PROJECTION_A 1
#define GX_PROJECTION_B 2
#define GX_PROJECTION_C 3
#define GX_PROJECTION_D 4
#define GX_PROJECTION_E 5
#define GX_PROJECTION_F 6

#define GX_VIEWPORT_SZ 6

// Viewport field indices
#define GX_VIEWPORT_L 0
#define GX_VIEWPORT_T 1
#define GX_VIEWPORT_W 2
#define GX_VIEWPORT_H 3
#define GX_VIEWPORT_N 4
#define GX_VIEWPORT_F 5

typedef enum
{
    GX_FIELD_EVEN,
    GX_FIELD_ODD
} GXInterlaceField;

UNKNOWN_FUNCTION(GXProject)
void __GXSetProjection();
void GXSetProjection(const Mtx44 proj, GXProjectionType type);
void GXSetProjectionv(const f32 proj[GX_PROJECTION_SZ]);
void GXGetProjectionv(f32 proj[GX_PROJECTION_SZ]);
void GXLoadPosMtxImm(const Mtx mtx, u32 id);
void GXLoadNrmMtxImm(const Mtx mtx, u32 id);
void GXSetCurrentMtx(u32 id);
void GXLoadTexMtxImm(const Mtx mtx, u32 id, GXMtxType type);
void __GXSetViewport();
void GXSetViewportJitter(f32 ox, f32 oy, f32 sx, f32 sy, f32 near, f32 far, u32 nextField);
void GXSetViewport(f32 ox, f32 oy, f32 sx, f32 sy, f32 near, f32 far);
void GXGetViewportv(f32 view[GX_VIEWPORT_SZ]);
void GXSetZScaleOffset(f32 scale, f32 offset);
void GXSetScissor(u32 x, u32 y, u32 w, u32 h);
void GXGetScissor(u32 * x, u32 * y, u32 * w, u32 * h);
void GXSetScissorBoxOffset(u32 ox, u32 oy);
void GXSetClipMode(GXClipMode mode);
void __GXSetMatrixIndex(GXAttr index);

inline void GXSetViewportv(const f32 view[GX_VIEWPORT_SZ])
{
    GXSetViewport(view[0], view[1], view[2], view[3], view[4], view[5]);
}

CPP_WRAPPER_END()
