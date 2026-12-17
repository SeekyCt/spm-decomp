/*
    msgdrv handles the reading of message text files and some of the on-screen display of dialogue
*/

#pragma once

#include <common.h>
#include <spm/memory.h>
#include <spm/windowdrv.h>
#include <wii/dvd.h>

CPP_WRAPPER(spm::msgdrv)

USING(spm::memory::SmartAllocation)
USING(spm::windowdrv::WindowEntry)
USING(wii::dvd::DVDFileInfo)

typedef void(MsgSpeakerFunc)(s32 state, SmartAllocation * speakerSp);

typedef struct
{
    u8 unknown_0x00[0x04 - 0x00]; ///< [0x0]
    s16 unknown_0x04; ///< [0x4]
    u8 unknown_0x06[0x18 - 0x06]; ///< [0x6]
} MsgCell;
SIZE_ASSERT(MsgCell, 0x18)

typedef struct
{
    const char * msgName; ///< [0x0]
    u32 flags; ///< [0x4]
    u8 unknown_0x8[0x10 - 0x8]; ///< [0x8]
    s32 unknown_0x10; ///< [0x10]
    u8 unknown_0x14[0x18 - 0x14]; ///< [0x14]
    s64 openTime;  ///< [0x18] when the window was opened
    u8 unknown_0x20[0x30 - 0x20]; ///< [0x20]
    s64 messageStartTime;  ///< [0x30] last time text was added
    s32 cellCount; ///< [0x38]
    MsgCell cells[2560]; ///< [0x3C]
    u8 unknown_0x3c[0xf1fc - 0xf03c]; ///< [0xF03C]
    MsgSpeakerFunc * mainFunc; ///< [0xF1FC] Called multiple times in msgMain with different states
    u8 unknown_0xf200[0xf204 - 0xf200]; ///< [0xF200]
    char npcName[32]; ///< [0xF204]
    u8 unknown_0xf224[0xf228 - 0xf224]; ///< [0xF224]
    /*
        0 normal
        1 typewriter (used in opening cutscene)
        2 writing
        3 Francis dating
        4-15 duplicates of normal
    */
    s32 talkSfxGroup; ///< [0xF228]
    u8 talkVolume; ///< [0xF22C]
    u8 unknown_0xf22d[0xf24b - 0xf22d]; ///< [0xF22D]
    WindowEntry * window; ///< [0xF24C]
    s32 talkPoseTime; ///< [0xF250] frames remaining to be in the talking animation
    s32 isInTalkPose; ///< [0xF254] 1 if in talking animation, 0 otherwise
} MsgSpeaker;
SIZE_ASSERT(MsgSpeaker, 0xf258)

typedef struct
{
    u32 size; ///< [0x0]
    const char * contents; ///< [0x4]
    s32 messageCount; ///< [0x8]
    SmartAllocation * messages; ///< [0xC]
} MsgFile;
SIZE_ASSERT(MsgFile, 0x10)

typedef struct
{
    MsgFile files[9]; ///< [0x0] 0 is global.txt
    s32 hoshi_2AnimPoseId; ///< [0x90]
    bool discReadFinished; ///< [0x94]
    bool parseFinished; ///< [0x95]
    u8 unknown_0x96[0x98 - 0x96]; ///< [0x96]
} MsgWork;
SIZE_ASSERT(MsgWork, 0x98)

DECOMP_STATIC(MsgWork * msgdrv_msgw)
DECOMP_STATIC(MsgWork msgdrv_work)

typedef struct
{
    const char * nameOffset; ///< [0x0]
    const char * contentsOffset; ///< [0x4]
} MsgEntry;
SIZE_ASSERT(MsgEntry, 0x8)

typedef struct
{
    const char * name; ///< [0x0]
    s32 iconId; ///< [0x4]
} IconNameIdDef;
SIZE_ASSERT(IconNameIdDef, 0x8)

DECOMP_STATIC(IconNameIdDef msgdrv_msgIcon[24])

typedef struct
{
    const char * name1; ///< [0x0]
    const char * name2; ///< [0x4]
    const char * name3; ///< [0x8]
    const char * name4; ///< [0xC]
} MsgTalkSfxGroup;
SIZE_ASSERT(MsgTalkSfxGroup, 0x10)

// index MsgSpeaker.talkSfxGroup
DECOMP_STATIC(MsgTalkSfxGroup * msgdrv_talkSfxGroups[14])
//  index MsgSpeaker.talkSfxGroup
DECOMP_STATIC(const char * msgdrv_skipSfx[16])

typedef struct
{
    const char * openName; ///< [0x0]
    const char * closeName; ///< [0x4]
} MsgOpenCloseSfxGroup;
SIZE_ASSERT(MsgOpenCloseSfxGroup, 0x8)
// index WindowEntry.type
DECOMP_STATIC(MsgOpenCloseSfxGroup msgdrv_openCloseSfxGroups[32])

// "msg/XX"
// index gp->language
DECOMP_STATIC(const char * msgdrv_language_dir[8])

/*
    Closes file and sets discReadFinished
*/
DECOMP_STATIC(void msgdrv_dvdCb(s32 result, DVDFileInfo * fileInfo))

/*
    Initialises data and starts the async load of global.txt
*/
void msgInit();

/*
    Parses un-parsed message files and loads hoshi_2 model
*/
void msgdrvMain();

/*
    Loads the specified text file into the specified file slot
    Language folder path is generated automatically, not included in textFileName
    .txt is appended automatically, not included in textFileName
*/
bool msgLoad(const char * textFileName, s32 slot);

/*
    Unloads the text file in the specified slot
*/
void msgUnLoad(s32 slot);

/*
    Calls fileAsyncf on the specified message file to start it being loaded from disc
    Language folder path is generated automatically, not included in textFileName
    .txt is appended automatically, not included in textFileName
*/
void msgPreLoad(const char * filename);

/*
    Creates a smart pointer to a MsgSpeaker struct
*/
SmartAllocation * msgSpeakerInit(const char * msg, MsgSpeakerFunc * mainFunc, WindowEntry * window);

/*
    Updates a MsgSpeaker
*/
s32 msgMain(SmartAllocation * speakerSp);

/*
    Renders the window & text for a MsgSpeaker
*/
void msgDisp();

/*
    Draws the star that appears when waiting for input
*/
void msgDispKeyWait();

/*
    Configures GX settings for
*/
UNKNOWN_FUNCTION(msgDispKeyWait_render)

/*
    Adds message text to a MsgSpeaker
*/
void msgAnalize(SmartAllocation * speakerSp, const char * msg);

DECOMP_STATIC(s32 msgdrv_msg_compare(void * param_1, void * param_2))

/*
    Returns the contents of a message by name
    Returns "anna_no_message" when no message with that name is loaded
*/
const char * msgSearch(const char * msgName);

/*
    Returns the contents of a message by name
    Returns a null pointer when no message with that name is loaded
*/
const char * msgSearchNoFallback(const char * msgName);

DECOMP_STATIC(bool msgdrv__ismbblead(char param_1))

/*
    Splits a message command into tag and value
    For example, command "<col ffffff80>" writes "col" to tag and "ffffff80" to value
*/
const char * msgGetCommand(const char * command, char * tagOut, char * valueOut);

/*
    Takes an icon name (like "STICK") and returns the icon id for it
*/
s32 msgIconStr2ID(const char * iconStr);

/*
    Sets a MsgSpeaker's npc/fairy/player/item to their talking/standing animation
*/
void msgSetTalkPose(SmartAllocation * speakerSp);
void msgSetStayPose(SmartAllocation * speakerSp);

/*
    Creates a message WindowEntry and its MsgSpeaker
*/
s32 msgWindow_Entry(const char * msg, MsgSpeakerFunc * mainFunc, u16 priority);

/*
    Delete callback for WindowEntry, frees MsgSpeaker
*/
s32 msgWindow_Delete(WindowEntry * entry);

/*
    Adds text on to the end of a window
*/
void msgWindow_Add(const char * msg, s32 windowId);

/*
    Moves on from the window
*/
void msgWindow_Continue(s32 windowId);

/*
    Restarts text in a window
*/
void msgWindow_Repeat(s32 windowId);

/*
    Closes a window
*/
void msgWindow_ForceClose(const char * messageName);

/*
    Closes all text windows
*/
void msgWindow_ForceCloseAll();

/*
    Main callback for WindowEntry, updates text position, handles inputs
    and schedules rendering to run this frame
*/
void msgWindow_Main(WindowEntry * window);

void msgWindow_Clear_Main(WindowEntry * window);

/*
    Renders window background, text and input waiting icon
*/
void msgWindow_Disp(s8 camId, WindowEntry * window);

/*
    Main callback for WindowEntry, updates text position, handles inputs
    and schedules rendering to run this frame
*/
void selectWindow_Main(WindowEntry * window);

/*
    Renders window background, text and cursor
*/
void selectWindow_Disp(s8 camId, WindowEntry * window);

CPP_WRAPPER_END()
