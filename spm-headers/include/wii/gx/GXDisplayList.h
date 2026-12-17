#pragma once

#include <common.h>
#include <wii/gx/GXHardware.h>

CPP_WRAPPER(wii::gx)

void GXBeginDisplayList(void * list, u32 size);
u32 GXEndDisplayList();
void GXCallDisplayList(void * list, u32 size);

inline void GXFastCallDisplayList(void * list, u32 size)
{
    WGPIPE.c = GX_FIFO_CMD_CALL_DL;
    WGPIPE.p = list;
    WGPIPE.ui = size;
}

CPP_WRAPPER_END()
