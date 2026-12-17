#pragma once

#include <common.h>
#include <wii/gx/GXTypes.h>

CPP_WRAPPER(wii::gx)

void __GXSetDirtyState();

void GXBegin(GXPrimitive prim, GXVtxFmt fmt, u16 verts);
inline void GXEnd() {}

void __GXSendFlushPrim();

void GXSetLineWidth(u8 width, u32 offset);
void GXSetPointSize(u8 size, u32 offset);
void GXEnableTexOffsets(GXTexCoordID coordId, GXBool lineOfs, GXBool pointOfs);
void GXSetCullMode(GXCullMode mode);
void GXGetCullMode(GXCullMode * out);
void GXSetCoPlanar(GXBool coplanar);

CPP_WRAPPER_END()
