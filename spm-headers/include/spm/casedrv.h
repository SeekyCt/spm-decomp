/*
    casedrv runs scripts when the player interacts with certain HitObjs
*/

#pragma once

#include <common.h>
#include <spm/evtmgr.h>
#include <spm/hitdrv.h>

CPP_WRAPPER(spm::casedrv)

USING(spm::evtmgr::EvtScriptCode)
USING(spm::hitdrv::HitObj)

enum CaseType
{
    CASE_STAND_ON           = 0,  ///< [0x0] standing on obj
    CASE_RUN_UNTIL_STAND_ON = 1,  ///< [0x1] unused; always runs unless standing on target hitobj
    CASE_TALK               = 2,  ///< [0x2] strict "Up" interaction i.e. talking to NPCs
    CASE_DOWN               = 3,  ///< [0x3] i.e. going down pipes
    CASE_STAND_BY           = 4,  ///< [0x4] activates upon touching side of obj while grounded
    CASE_UP                 = 5,  ///< [0x5] i.e. entering 2D door or reading sign
    CASE_HIT_BOTTOM         = 6,  ///< [0x6] i.e. mirror hall blocks upside-down pipes
    CASE_HIT_BOTTOM_HOLD_UP = 7,  ///< [0x7] unused; like case 6 but must hold Up
    CASE_CUDGE_WALL         = 8,  ///< [0x8] unused; hammering a vertical plane like a wall or
                                  ///<       door
    CASE_CUDGE_FLOOR        = 9,  ///< [0x9] hammering a horizontal plane like 7-3 floor to get
                                  ///<       apples
    CASE_HOLD_SIDE          = 10, ///< [0xA] i.e. entering side pipes and 3D doors
    CASE_BOOMER             = 11, ///< [0xB] i.e. cracks in walls
    CASE_FIRE               = 12, ///< [0xC] i.e. torches in 7-2 8-1
    CASE_THUDLEY            = 13, ///< [0xD] i.e. yellow posts
    CASE_SPACE_SWIM_TO      = 14, ///< [0xE] i.e. entering black hole
    CASE_SPACE_HIT          = 15, ///< [0xF] i.e. hit by hedron in 4-3
    CASE_SPACE_SHOOT_64     = 16, ///< [0x10] i.e. shooting a space rock 64 times
    CASE_SPACE_SHOOT_256    = 17, ///< [0x11] i.e. shooting a hedron 256 times
    CASE_MEGA_STAR          = 18, ///< [0x12] i.e. breaking pipes while in mega star state
    CASE_FLIP_2D            = 19, ///< [0x13] flipping to 2D
    CASE_FLIP_3D            = 20  ///< [0x14] flipping to 3D
};

typedef struct
{
    u16 flags; ///< [0x0]
    u8 unknown_0x2[0x4 - 0x2]; ///< [0x2]
    // Touching a HitObj with either name triggers the script
    const char * name; ///< [0x4]
    const char * name2; ///< [0x8]
    u8 unknown_0xc[0x10 - 0xc]; ///< [0xC]
    s32 lw[16]; ///< [0x10] copied into script's LW on run
    u8 unknown_0x50[0x54 - 0x50]; ///< [0x50]
    EvtScriptCode * script; ///< [0x54]
    s32 scriptPriority; ///< [0x58]
} CaseEntDef;
SIZE_ASSERT(CaseEntDef, 0x5c)

// Script running this frame
#define CASE_FLAG_RUN 0x10
// Entry allocated for a case
#define CASE_FLAG_IN_USE 1

typedef struct
{
    u16 flags; ///< [0x0] CASE_FLAG defines
    u8 unknown_0x2[0x4 - 0x2]; ///< [0x2]
    s32 type; ///< [0x4] controls the action & type of HitObj required
    char name[64]; ///< [0x8]
    char name2[64]; ///< [0x48]
    s32 id; ///< [0x88]
    u32 def_0xc; ///< [0x8C] 0xc-f from CaseEntDef
    s32 lw[16]; ///< [0x90]
    s32 evtId; ///< [0xD0]
    EvtScriptCode * script; ///< [0xD4]
    s32 scriptPriority; ///< [0xD8]
} CaseEntry;
SIZE_ASSERT(CaseEntry, 0xdc)

typedef struct
{
    s32 n; ///< [0x0]
    CaseEntry * entries; ///< [0x4] array of n length
    u8 unknown_0x8[0x10 - 0x8]; ///< [0x8]
} CaseWork;
SIZE_ASSERT(CaseWork, 0x10)

DECOMP_STATIC(CaseWork casedrv_work)
DECOMP_STATIC(CaseWork * casedrv_wp)

/*
    Allocates entries
*/
void caseInit();

/*
    Clears entries
*/
void caseReInit();

/*
    Creates an entry from a CaseEntDef and returns its id
*/
s32 caseEntry(CaseEntDef * def);

/*
    Deletes an entry by id
*/
void caseDelete(s32 id);

UNKNOWN_FUNCTION(func_80059268)

/*
    Updates all entries
*/
void caseMain();

/*
    Returns an entry by its HitObj
*/
CaseEntry * caseCheckHitObj(HitObj * hitObj);
CaseEntry * caseCheckHitObj2(HitObj * hitObj);

/*
    Returns an entry by id
*/
CaseEntry * caseIdToPtr(s32 id);

UNKNOWN_FUNCTION(func_8005adec)
UNKNOWN_FUNCTION(func_8005ae08)
UNKNOWN_FUNCTION(func_8005ae24)
UNKNOWN_FUNCTION(func_8005ae64)

CPP_WRAPPER_END()
