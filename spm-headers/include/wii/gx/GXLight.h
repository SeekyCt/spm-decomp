#pragma once

#include <common.h>
#include <wii/gx/GXInternal.h>
#include <wii/gx/GXTypes.h>

CPP_WRAPPER(wii::gx)

GX_PUBLIC_STRUCT_DECL(GXLightObj, 64);

void GXInitLightAttn(GXLightObj * light, f32 aa, f32 ab, f32 ac, f32 ka, f32 kb, f32 kc);
void GXInitLightSpot(GXLightObj * light, f32 angle, GXSpotFn fn);
void GXInitLightDistAttn(GXLightObj * light, f32 distance, f32 brightness, GXDistAttnFn fn);
void GXInitLightPos(GXLightObj * light, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj * light, f32 x, f32 y, f32 z);
void GXInitLightColor(GXLightObj * light, GXColor color);
void GXLoadLightObjImm(const GXLightObj * light, GXLightID id);
void GXSetChanAmbColor(GXChannelID chan, GXColor color);
void GXSetChanMatColor(GXChannelID chan, GXColor color);
void GXSetNumChans(u8 num);
void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc ambSrc, GXColorSrc matSrc,
                   GXLightID lightMask, GXDiffuseFn diffFn, GXAttnFn attnFn);

CPP_WRAPPER_END()