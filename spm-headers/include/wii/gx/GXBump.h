#pragma once

#include <common.h>
#include <wii/gx/GXTypes.h>

CPP_WRAPPER(wii::gx)

void GXSetTevIndirect(GXTevStageID tevStage, GXIndTexStageID texStage, GXIndTexFormat texFmt,
                      GXIndTexBiasSel biasSel, GXIndTexMtxID mtxId, GXIndTexWrap wrapS,
                      GXIndTexWrap wrapT, GXBool addPrev, GXBool utcLod, GXIndTexAlphaSel alphaSel);
void GXSetIndTexMtx(GXIndTexMtxID id, const f32 offset[2][3], s8 scaleExp);
void GXSetIndTexCoordScale(GXIndTexStageID stage, GXIndTexScale scaleS, GXIndTexScale scaleT);
void GXSetIndTexOrder(GXIndTexStageID stage, GXTexCoordID coord, GXTexMapID map);
void GXSetNumIndStages(u8 num);
void GXSetTevDirect(GXTevStageID stage);

UNKNOWN_FUNCTION(GXSetTevIndWarp)
UNKNOWN_FUNCTION(__GXUpdateBPMask)
void __GXSetIndirectMask(u32 mask);
UNKNOWN_FUNCTION(__GXFlushTextureState)

CPP_WRAPPER_END()
