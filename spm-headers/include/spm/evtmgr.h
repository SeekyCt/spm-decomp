/*
    Functions to manage execution of the game's evt bytecode scripts
*/

#pragma once

#include <common.h>
#include <wii/os.h>

CPP_WRAPPER(spm::evtmgr)

USING(wii::os::OSTime)

/*
    Defines from asserts
*/
#define EVT_max 0x78
#define EVT_ENTRY_MAX 0x80
#define MAX_EVT_JMPTBL 16

/*
    EvtEntry.flags values
*/

// Entry is being used to run a script
#define EVT_FLAG_IN_USE 0x1

// Entry's script is temporarily stopped
#define EVT_FLAG_PAUSED 0x2

// Entry's lifetime doesn't increase
#define EVT_FLAG_STOP_TIME 0x4

// Entry's script is temporarily stopped until its child script finishes
#define EVT_FLAG_WAIT_CHILD 0x10

// Entry should still execute this frame if created while evtmgrMain is running
#define EVT_FLAG_START_IMMEDIATE 0x20

// Same effect as EVT_FLAG_PAUSED?
#define EVT_FLAG_80 0x80

struct _EvtEntry;
typedef s32(UserFunc)(struct _EvtEntry * entry, bool firstRun);
typedef s32 EvtScriptCode;
typedef s32 EvtVar;

typedef struct _EvtEntry
{
    OSTime lifetime;  ///< [0x0] Time this script has been running & not paused
    u8 flags;  ///< [0x8] Bit flags, see defines above
    u8 curDataLength; ///< [0x9] Number of pieces of data (4 bytes each) belonging to the current
                      ///< instruction
    u8 curOpcode; ///< [0xA] Opcode of the current instruction
    u8 priority; ///< [0xB] Priority for script to run (higher value -> earlier)
    u8 type; ///< [0xC] Type mask for stopping/starting
    s8 blocked; ///< [0xD] Keep re-exucuting the current instruction if true (decomp doesn't match
                ///< as bool)
    s8 doWhileDepth; ///< [0xE] Number of do-while loops the current instruction is nested into
    s8 switchDepth; ///< [0xF] Number of switches the current instruction is nested into
    EvtScriptCode * pCurInstruction; ///< [0x10] Current instruction being executed
    EvtScriptCode * pCurData; ///< [0x14] Args for the current instruction being executed
    s8 labelIds[MAX_EVT_JMPTBL]; ///< [0x18] Each correspond to an address in the jump table
    EvtScriptCode * jumptable[MAX_EVT_JMPTBL]; ///< [0x28] Addresses for each label
    struct _EvtEntry * parent; ///< [0x68] Script that started this one as a child
    struct _EvtEntry * childEntry; ///< [0x6C] Script started by this one, pausing this until it's
                                   ///< finished
    struct _EvtEntry * brotherEntry; ///< [0x70] Script started by this one which will be stopped if
                                     ///< this one is
    union
    {
        s32 tempS[8];
        u32 tempU[8];
        f32 tempF[8];
    }; ///< [0x74] Temp values with meanings varying by instruction / user func
    UserFunc * userFunc; ///< [0x94] Function set & called by the user_func opcode
    s32 lw[16]; ///< [0x98] Local Work variables
    u32 lf[3]; ///< [0xD8] Local Flag variables
    EvtScriptCode * doWhileStartPtrs[8]; ///< [0xE4] Pointer to do opcodes for active while loops
    s32 doWhileCounters[8]; ///< [0x104] Counters for active while loops
    s8 switchStates[8]; ///< [0x124] Sates of active switch statements
    s32 switchValues[8]; ///< [0x12C] Values passed into active switch statements
    union
    {
        s32 * readAddr;
        f32 * readfAddr;
    }; ///< [0x14C] Current addr for read/readf instructions
    s32 * uw; ///< [0x150] User Work variables pointer
    u32 * uf; ///< [0x154] User Flag variables pointer
    s32 id; ///< [0x158] Script id
    f32 speed; ///< [0x15C] timeToRun given per frame
    f32 timeToRun; ///< [0x160] Number of instructions to execute this frame
    s32 casedrvId; ///< [0x164]
    void * ownerNPC; ///< [0x168]
    void * ownerMOBJ; ///< [0x16C]
    s32 unknown_0x170; ///< [0x170]
    s32 msgWindowId; ///< [0x174]
    s32 unknown_0x178; ///< [0x178]
    f32 unknown_0x17c; ///< [0x17C]
    f32 unknown_0x180; ///< [0x180]
    f32 unknown_0x184; ///< [0x184]
    s32 msgPri; ///< [0x188]
    u8 unknown_0x18c[0x198 - 0x18c]; ///< [0x18C]
    EvtScriptCode * scriptStart; ///< [0x198] Pointer to the start of this script
    const char * name; ///< [0x19C] debug thing, unused?
    void * pPrevInstruction; ///< [0x1A0] Pointer to last instruction executed
    u8 unknown_0x1a4[0x1a8 - 0x1a4]; ///< [0x1A4]
} EvtEntry;
SIZE_ASSERT(EvtEntry, 0x1a8)

typedef struct
{
    s32 entryCount; ///< [0x0] Number of EvtEntry structs in the entries array
    s32 gw[32]; ///< [0x4] Global Work variables
    u32 gf[3]; ///< [0x84] Global Flag variables
    EvtEntry * entries; ///< [0x90] Entry array
    // Alignment padding 0x94-97
    OSTime time; ///< [0xA0] Time evtmgrMain last ran
} EvtWork;
SIZE_ASSERT(EvtWork, 0xa0)

// Next script id to use
DECOMP_STATIC(s32 evtmgr_evtId)

// Default speed for scripts
DECOMP_STATIC(f32 evtmgr_evtSpd)

// Number of scripts running
DECOMP_STATIC(s32 evtmgr_evtMax)

// Numbers of entries in the priority table
DECOMP_STATIC(s32 evtmgr_priTblNum)

// Whether evtmgrMain is running
DECOMP_STATIC(s32 evtmgr_runMainF)

/*
    Returns pointer to the EvtWork struct
*/
EvtWork * evtGetWork();

DECOMP_STATIC(void make_jump_table(EvtEntry * entry))
/*
    Allocates memories for entries and zeros global evt variables
*/
void evtmgrInit();

/*
    Zeros all entries
*/
void evtmgrReInit();

/*
    Stops scripts based on _spmarioSystemLevel
*/
void evtEntryRunCheck();

/*
    Starts execution of a script
*/
// TODO: try fix const in decomp
#ifdef DECOMP
EvtEntry * evtEntry(EvtScriptCode * script, u32 priority, u8 flags);
EvtEntry * evtEntryType(EvtScriptCode * script, u32 priority, u8 flags, u8 type);
EvtEntry * evtChildEntry(EvtEntry * parent, EvtScriptCode * script, u8 flags);
EvtEntry * evtBrotherEntry(EvtEntry * brother, EvtScriptCode * script, u8 flags);
#else
EvtEntry * evtEntry(const EvtScriptCode * script, u32 priority, u8 flags);
EvtEntry * evtEntryType(const EvtScriptCode * script, u32 priority, u8 flags, u8 type);
EvtEntry * evtChildEntry(EvtEntry * parent, const EvtScriptCode * script, u8 flags);
EvtEntry * evtBrotherEntry(EvtEntry * brother, const EvtScriptCode * script, u8 flags);
#endif

/*
    Restarts a entry
*/
EvtEntry * evtRestart(EvtEntry * entry);

/*
    Sets up entry executions, called every frame
*/
void evtmgrMain();

/*
    Terminates a entry and all its children & brothers
*/
void evtDelete(EvtEntry * entry);

/*
    Terminates a entry by id and all its children & brothers
*/
void evtDeleteID(s32 id);

/*
    Checks if a entry is running by id
*/
bool evtCheckID(s32 id);

/*
    Sets the execution priority of a entry
*/
void evtSetPri(EvtEntry * entry, u32 pri);

/*
    Sets the execution speed of a entry
*/
void evtSetSpeed(EvtEntry * entry, f32 multiplier);

/*
    Sets the type mask of a entry
*/
void evtSetType(EvtEntry * entry, u32 type);

/*
    Pauses execution a entry and all its children & brothers with types included in the mask
*/
void evtStop(EvtEntry * entry, u32 mask);

/*
    Resumes execution of a entry and all its children & brothers with types included in the mask
*/
void evtStart(EvtEntry * entry, u32 mask);

/*
    Pauses execution of a entry by id and all its children & brothers
*/
void evtStopID(s32 id);

/*
    Resumes execution of a entry by id and all its children & brothers
*/
void evtStartID(s32 id);

/*
    Pauses execution of all entries with types included in the mask
*/
void evtStopAll(u32 mask);

/*
    Resumes execution of all entries with types included in the mask
*/
void evtStartAll(u32 mask);

/*
    Pauses execution of all entries with types included in the mask other than one specific entry
*/
void evtStopOther(EvtEntry * entry, u32 mask);

/*
    Resumes execution of all entries with types included in the mask other than one specific entry
*/
void evtStartOther(EvtEntry * entry, u32 mask);

/*
    Gets an entry by its index into the array of entries
*/
EvtEntry * evtGetPtr(s32 index);

/*
    Gets an entry by its id
*/
EvtEntry * evtGetPtrID(s32 id);

CPP_WRAPPER_END()
