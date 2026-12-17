/*
    winmgr is a higher level wrapper for windowdrv
*/

#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::winmgr)

USING(wii::mtx::Vec2)
USING(wii::mtx::Vec2i)
USING(wii::gx::GXColor)

struct _WinmgrEntry;
typedef void(WinmgrFunc)(struct _WinmgrEntry * entry);

typedef struct
{
    Unk unknown_0x0; ///< [0x0]
    s32 type;  ///< [0x4] unknown
    u32 cameraId; ///< [0x8]
    Vec2i pos; ///< [0xC]
    Vec2i scale; ///< [0x14]
    GXColor color; ///< [0x1C]
    WinmgrFunc * mainFunc; ///< [0x20]
    WinmgrFunc * dispFunc; ///< [0x24]
} WindowDesc;
SIZE_ASSERT(WindowDesc, 0x28)

typedef struct
{
    u16 entryCount;  ///< [0x0] number of winmgr entries to create
    WindowDesc * descs;  ///< [0x4] array of entryCount
} WinmgrSelectDesc;
SIZE_ASSERT(WinmgrSelectDesc, 0x8)

DECOMP_STATIC(WindowDesc winmgr_select_desc[2])
DECOMP_STATIC(WindowDesc winmgr_select_recipe_desc[3]) // 3rd is unused
DECOMP_STATIC(WindowDesc winmgr_select_card_desc[2])
DECOMP_STATIC(WinmgrSelectDesc winmgr_select_desc_tbl[8]) // index is winmgr select type

typedef struct
{
    s16 itemId; ///< [0x0]
    u8 unknown_0x2[0x4 - 0x2]; ///< [0x2]
    s32 animPoseId; ///< [0x4]
    u32 cost;  ///< [0x8] possibly only used by the Flipside Arcade
} WinmgrSelectItem;
SIZE_ASSERT(WinmgrSelectItem, 0xc)

typedef struct
{
    u32 flag0; ///< [0x0]
    u32 flag4; ///< [0x4]
    s32 typeOrItemTable; ///< [0x8]
    s32 state; ///< [0xC]
    s32 selectedItemIdx;  ///< [0x10] index into item table currently hovered over
    s32 scrollIdx; ///< [0x14]
    Vec2 pos; ///< [0x18]
    f32 scrollProgress; ///< [0x20]
    s32 entryCount;  ///< [0x24] number of winmgr entries
    s32 entryIds[3];  ///< [0x28] winmgr entry ids
    s32 pausewinId;  ///< [0x34] id for pausewin entry drawing background box
    WinmgrSelectItem * items; ///< [0x38]
    s32 itemCount; ///< [0x3C]
    s32 extraItem; ///< [0x40]
    s32 currentDsPage;  ///< [0x44] current Dining Specializer page, if applicable
    s32 numDsPages;  ///< [0x48] number of pages accessible
    s32 dsPageIds[8]; ///< [0x4C]
} WinmgrSelect;
SIZE_ASSERT(WinmgrSelect, 0x6c)

typedef struct
{
    u16 flags; ///< [0x0]
    s16 pad_0x02; ///< [0x2]
    s32 numSlots; ///< [0x4] # of slots displayed in the header; i.e. 4 for "2323", 8 for "41262816"
    s32 endKeyPressed; ///< [0x8]
    s32 headerWinEntryId; ///< [0xC]
    s32 padWinEntryId; ///< [0x10]
    Vec2i pos; ///< [0x14]
    s32 digitsInputted; ///< [0x1C] # of keys pressed
    char input[32]; ///< [0x20] Keypad input stored here, then copied to a global char[32] array if
                    ///< END pressed/all slots filled
    s32 columns; ///< [0x40]
    s32 rows; ///< [0x44]
    const char ** keyDefs; ///< [0x48] Pointer to a char * array of size keyDefNum
    s32 keyDefNum; ///< [0x4C]
} WinmgrKeypad;
SIZE_ASSERT(WinmgrKeypad, 0x50)

typedef struct _WinmgrEntry
{
    /*
        8 is scheduled for deletion
        1 is active
        Others unknown
    */
    u32 flags; ///< [0x0]
    u32 seqState; ///< [0x4]
    u32 seqProgress; ///< [0x8]
    GXColor rgba; ///< [0xC]
    f32 scalarScale; ///< [0x10]
    u8 unknown_0x14[0x18 - 0x14]; ///< [0x14]
    Vec2i pos; ///< [0x18]
    Vec2i scale; ///< [0x20]
    WindowDesc * desc; ///< [0x28]
    union ///< [0x2C]
    {
        WinmgrSelect * select;
        WinmgrKeypad * keypad;
    };
    s32 priority; ///< [0x30]
} WinmgrEntry;
SIZE_ASSERT(WinmgrEntry, 0x34)

typedef struct
{
    s32 entryCount; ///< [0x0] 0x20
    WinmgrEntry * entries; ///< [0x4] array of entryCount
} WinmgrWork;
SIZE_ASSERT(WinmgrWork, 0x8)

DECOMP_STATIC(WinmgrWork winmgr_work)
DECOMP_STATIC(WinmgrWork * winmgr_wp)

DECOMP_STATIC(f32 select_disp_arrow_move[20])

/*
    Allocates entries
*/
void winMgrInit();

/*
    Clears entries
*/
void winmgrReInit();

/*
    Displays a window & calls its disp func
*/
void winMgrDisp(s32 cameraId, WinmgrEntry * entry);

/*
    Calls winMgrSeq on each entry & its main func, and schedules winMgrDisp for each func
*/
void winMgrMain();

void winMgrSeq(WinmgrEntry * entry);

/*
    Creates an entry from a desc and returns its id
*/
s32 winMgrEntry(WindowDesc * desc);

/*
    Sets user data parameter for a window
*/
void winMgrSetParam(void * param);

/*
    Opens a window
*/
void winMgrOpen(s32 id);

/*
    Closes a window and schedules it to be deleted
*/
void winMgrCloseAutoDelete(s32 id);

/*
    Checks the action flag of a window
*/
void winMgrAction(s32 id);

/*
    Sets the position and scale of a window
*/
void winMgrSetSize(s32 id, s32 posX, s32 posY, s32 scaleX, s32 scaleY);

/*
    Sets the priority of a window
*/
void winMgrSetPriority(s32 id, s32 priority);

/*
    Creates an item selection window

    Type values:
        0 is keyItem selection
        1 is useItem selection
        2 is useItem sale
        3 is useItem store
        4 is shopItem pickup
        5 is card selection
        6 is card sale
        7 is recipes selection
    Type can also be a pointer to a list of s32 item ids terminated by -1 (uses type 0's properties)

    Extra item is added at the start of the list
*/
WinmgrSelect * winMgrSelectEntry(s32 type, s32 extraItem, u32 flags);

/*
    Get the resulting item id of a selection window
    -1 means the user backed out
    0 means undecided
*/
s32 winMgrSelect(WinmgrSelect * select);

/*
    Deletes a selection window
*/
void winMgrSelectDelete(WinmgrSelect * select);

/*
    Returns the index of the item currently selected
*/
s32 winMgrSelectGetIndex(WinmgrSelect * select);

/*
    WindowDesc.mainFunc/dispFuncs for a WinmgrSelect window
    Update & draw the main window
*/
void select_main(WinmgrEntry * entry);
void select_disp(WinmgrEntry * entry);

/*
    Displays the instruction to choose one
*/
void select_disp2(WinmgrEntry * entry);

/*
    Unused function to display "msg_window_item_cancel"
    This message is defined twice, as either a go back with 1 or
    select with 2 instruction
    Seems to have originally been intended for recipe selection
*/
void select_disp3(WinmgrEntry * entry);

CPP_WRAPPER_END()
