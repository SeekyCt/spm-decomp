#pragma once

#include <common.h>
#include <wii/gx/GXInternal.h>
#include <wii/gx/GXTypes.h>

CPP_WRAPPER(wii::gx)

GX_PUBLIC_STRUCT_DECL(GXTexObj, 32);
GX_PUBLIC_STRUCT_DECL(GXTlutObj, 0x0C);

GX_PUBLIC_STRUCT_DECL(GXTexRegion, 16);
GX_PUBLIC_STRUCT_DECL(GXTlutRegion, 16);

typedef GXTexRegion * (*GXTexRegionCallback)(const GXTexObj * pObj, GXTexMapID map);

typedef GXTlutRegion * (*GXTlutRegionCallback)(u32 id);

u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, GXBool mipmap, u8 max_lod);
UNKNOWN_FUNCTION(__GetImageTileCount)

void GXInitTexObj(GXTexObj * obj, void * image, u16 w, u16 h, GXTexFmt fmt, GXTexWrapMode wrap_s,
                  GXTexWrapMode wrap_t, GXBool mipmap);
void GXInitTexObjCI(GXTexObj *, void *, u16, u16, GXTexFmt, GXTexWrapMode, GXTexWrapMode, GXBool,
                    u32);
void GXInitTexObjLOD(GXTexObj * obj, GXTexFilter min_filt, GXTexFilter mag_filt, f32 min_lod,
                     f32 max_lod, f32 lod_bias, GXBool bias_clamp, GXBool do_edge_lod,
                     GXAnisotropy max_aniso);
void GXInitTexObjData(GXTexObj * texObj, void * image);

void GXInitTexObjWrapMode(GXTexObj * obj, GXTexWrapMode wrap_s, GXTexWrapMode wrap_t);
void GXInitTexObjTlut(GXTexObj *, u32);
void GXInitTexObjFilter(GXTexObj * obj, GXTexFilter min_filt, GXTexFilter mag_filt);
u16 GXGetTexObjWidth(const GXTexObj * obj);
u16 GXGetTexObjHeight(const GXTexObj * obj);
GXTexFmt GXGetTexObjFmt(const GXTexObj * obj);
GXBool GXGetTexObjMipMap(const GXTexObj * obj);
u32 GXGetTexObjTlut(GXTexObj *);
UNKNOWN_FUNCTION(GXLoadTexObjPreLoaded)
void GXLoadTexObj(const GXTexObj *, GXTexMapID);
void GXInitTlutObj(GXTlutObj *, void *, GXTlutFmt, u16);
void GXLoadTlut(GXTlutObj *, u32);
void GXInitTexCacheRegion(GXTexRegion * pRegion, GXBool is_32b_mipmap, u32 tmem_even,
                          GXTexCacheSize size_even, u32 tmem_odd, GXTexCacheSize size_odd);
UNKNOWN_FUNCTION(GXInitTexPreLoadRegion)
void GXInitTlutRegion(GXTlutRegion * pRegion, u32 tmem_addr, GXTlutSize tlut_size);
void GXInvalidateTexAll();
GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback callback);
GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback callback);
UNKNOWN_FUNCTION(GXPreLoadEntireTexture)
UNKNOWN_FUNCTION(__SetSURegs)
void __GXSetSUTexRegs();
UNKNOWN_FUNCTION(__GXSetTmemConfig)

CPP_WRAPPER_END()
