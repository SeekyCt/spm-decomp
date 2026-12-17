#pragma once

#include <common.h>

#include <wii/gx/GXTypes.h>

CPP_WRAPPER(wii::gx)

typedef struct _GXVtxDescList
{
    GXAttr attr; ///< [+0x0]
    GXAttrType type; ///< [+0x4]
} GXVtxDescList;
SIZE_ASSERT(GXVtxDescList, 0x8)

typedef struct _GXVtxAttrFmtList
{
    GXAttr attr; ///< [+0x0]
    GXCompCnt compCnt; ///< [+0x4]
    GXCompType compType; ///< [+0x8]
    u8 shift; ///< [+0xC]
} GXVtxAttrFmtList;
SIZE_ASSERT(GXVtxAttrFmtList, 0x10)

void GXSetVtxDesc(GXAttr name, GXAttrType type);
void GXSetVtxDescv(const GXVtxDescList * list);
void __GXSetVCD();
void __GXCalculateVLim();
void GXGetVtxDesc(GXAttr name, GXAttrType * type);
void GXGetVtxDescv(GXVtxDescList * list);
void GXClearVtxDesc();
void GXSetVtxAttrFmt(GXVtxFmt fmt, GXAttr attr, GXCompCnt compCnt, GXCompType compType, u8 shift);
void GXSetVtxAttrFmtv(GXVtxFmt fmt, const GXVtxAttrFmtList * list);
void __GXSetVAT();
void GXGetVtxAttrFmt(GXVtxFmt fmt, GXAttr attr, GXCompCnt * compCnt, GXCompType * compType,
                     u8 * shift);
void GXGetVtxAttrFmtv(GXVtxFmt fmt, GXVtxAttrFmtList * list);
void GXSetArray(GXAttr attr, const void * base, u8 stride);
void GXInvalidateVtxCache();
void GXSetTexCoordGen2(GXTexCoordID id, GXTexGenType type, GXTexGenSrc src, u32 texMtxIdx,
                       GXBool normalize, u32 dualTexMtxIdx);
void GXSetNumTexGens(u8 num);

inline void GXSetTexCoordGen(GXTexCoordID id, GXTexGenType type, GXTexGenSrc src, u32 texMtxIdx)
{
    GXSetTexCoordGen2(id, type, src, texMtxIdx, false, GX_PTIDENTITY);
}

CPP_WRAPPER_END()
