#pragma once

#include <common.h>
#include <spm/seq/seqdrv.h>
#include <wii/mem.h>

#ifdef __cplusplus
#include <nw4r/lyt/animation.hpp>
#include <nw4r/lyt/arcResourceAccessor.hpp>
#include <nw4r/lyt/drawInfo.hpp>
#include <nw4r/lyt/layout.hpp>
#endif

CPP_WRAPPER(spm::seq_title)

USING(spm::seqdrv::SeqWork)
USING(wii::mem::MEMAllocator)
USING(wii::mem::MEMHeapHandle)

/*
    seqWork stage values
*/

// Wait for button press, or to timeout and replay intro
#define SEQ_TITLE_WAIT_INPUT -1

// Button pressed, start file select transition
#define SEQ_TITLE_FILE_SELECT_PRESS 0

// Wait for file select transition
#define SEQ_TITLE_FILE_SELECT_FADE 1

// Timeout, replay intro
#define SEQ_TITLE_REPLAY_TIMEOUT 2

// Wait for intro replay transition
#define SEQ_TITLE_REPLAY_FADE 3

typedef struct
{
    s32 openingReplayTimer; ///< [0x0]
    u32 unknown_0x4;  ///< [0x4] unused?
    void * arc; ///< [0x8]
    void * heap; ///< [0xC]
    u32 heapSize; ///< [0x10]
    MEMHeapHandle heapHandle; ///< [0x14]
    MEMAllocator allocator; ///< [0x18]
#ifdef __cplusplus
    nw4r::lyt::ArcResourceAccessor * arcResAccessor; ///< [0x28]
    nw4r::lyt::Layout * layout; ///< [0x2C]
    nw4r::lyt::Pane * pushu2Pane; ///< [0x30]
    nw4r::lyt::Pane * pushuBotanPane; ///< [0x30]
    nw4r::lyt::AnimTransform * animations[2];  ///< [0x38] 0 start, 1 loop
    nw4r::lyt::DrawInfo drawInfo; ///< [0x40]
#else
    u8 cpp_pad[0x94 - 0x28]; ///< [0x28]
#endif
    s32 animNum; ///< [0x94]
    f32 animFrame; ///< [0x98]
} SeqTitleWork;
SIZE_ASSERT(SeqTitleWork, 0x9c)

void seq_titleInit(SeqWork * work);
void seq_titleMain(SeqWork * work);
void seq_titleExit(SeqWork * work);
void seqTitleDispCb(s32 cameraId, void * param);
void seqTitleInitLayout();
STRIPPED(void seqTitleDeleteLayout())
void seqTitleDisp();

// No idea why this is in this file of all places, but it is
const char * getDanMapName(s32 dungeonNo);

CPP_WRAPPER_END()
