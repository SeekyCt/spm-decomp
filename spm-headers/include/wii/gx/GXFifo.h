#pragma once

#include <common.h>

#include <wii/gx/GXInternal.h>
#include <wii/os/OSThread.h>

CPP_WRAPPER(wii::gx)

USING(wii::os::OSThread)

GX_PUBLIC_STRUCT_DECL(GXFifoObj, 128);

UNKNOWN_FUNCTION(GXCPInterruptHandler)
UNKNOWN_FUNCTION(GXInitFifoBase)
UNKNOWN_FUNCTION(CPGPLinkCheck)
void GXSetCPUFifo(GXFifoObj *);
UNKNOWN_FUNCTION(GXSetGPFifo)
UNKNOWN_FUNCTION(__GXSaveFifo)
UNKNOWN_FUNCTION(__GXIsGPFifoReady)
BOOL GXGetCPUFifo(GXFifoObj *);
u32 GXGetFifoCount(GXFifoObj *);
u8 GXGetFifoWrap(GXFifoObj *);
UNKNOWN_FUNCTION(GXSetBreakPtCallback)
UNKNOWN_FUNCTION(__GXFifoInit)
UNKNOWN_FUNCTION(__GXCleanGPFifo)
UNKNOWN_FUNCTION(GXResetOverflowCount)

CPP_WRAPPER_END()
