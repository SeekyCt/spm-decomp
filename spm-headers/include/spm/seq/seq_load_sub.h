#pragma once

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/filemgr.h>
#include <spm/seq/seqdrv.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::seq_load_sub)

USING(spm::seqdrv::SeqWork)
USING(spm::evtmgr::EvtEntry)
USING(spm::filemgr::FileEntry)
USING(wii::gx::GXColor)
USING(wii::mtx::Vec2)

#define SEQ_LOAD_BTN_SAVEFILE_1 0
#define SEQ_LOAD_BTN_SAVEFILE_2 1
#define SEQ_LOAD_BTN_SAVEFILE_3 2
#define SEQ_LOAD_BTN_SAVEFILE_4 3
#define SEQ_LOAD_BTN_ERASE 4
#define SEQ_LOAD_BTN_COPY 5
#define SEQ_LOAD_BTN_BACK 6

typedef struct
{
    u8 nextSelLeft; ///< [0x0]
    u8 nextSelRight; ///< [0x1]
    u8 nextSelUp; ///< [0x2]
    u8 nextSelDown; ///< [0x3]
    s32 bgColIdx; ///< [0x4]
    Vec2 cursorPos; ///< [0x8]
} SeqLoadButtonDef;
SIZE_ASSERT(SeqLoadButtonDef, 0x10)

typedef struct
{
    u32 flags; ///< [0x0]
    u32 state; ///< [0x4]
    FileEntry * fileselTpl; ///< [0x8]
    s32 curSelection;  ///< [0xC] 0-3 savefiles, 4-6 erase/copy/back
    s32 colorIntplProgress; ///< [0x10]
    s32 prevSelection;  ///< [0x14] Never used ingame, but definitely written to
    Vec2 destCursorPos; ///< [0x18]
    Vec2 cursorPos; ///< [0x20]
    u8 unknown_0x28[0x2C - 0x28]; ///< [0x28]
    EvtEntry * saveUpdateEvt; ///< [0x2C]
    s32 saveUpdateEvtId; ///< [0x30]
    s32 saveCopyFrom; ///< [0x34]
    s32 saveCopyTo; ///< [0x38]
    u8 unknown_0x3C[0x44 - 0x3C]; ///< [0x3C]
    char * headerMsgName;  ///< [0x44] not constant
    GXColor lastBgGradientTop; ///< [0x48]
    GXColor lastBgGradientBottom; ///< [0x4C]
    GXColor bgGradientTop; ///< [0x50]
    GXColor bgGradientBottom; ///< [0x54]
    u8 unknown_0x58[0x5C - 0x58]; ///< [0x58]
} SeqLoadSubWork;
SIZE_ASSERT(SeqLoadSubWork, 0x5C)

DECOMP_STATIC(SeqLoadSubWork * seq_load_sub_wp)

DECOMP_STATIC(s32 seq_load_sub_loadMain())
DECOMP_STATIC(SeqLoadButtonDef seq_loadWindowButtonDefs[7])
DECOMP_STATIC(SeqLoadButtonDef seq_loadWindowButtonDefs_EraseCopy[7])

void windowRenderMain();

CPP_WRAPPER_END()
