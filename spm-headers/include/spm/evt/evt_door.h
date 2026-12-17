#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>

CPP_WRAPPER(spm::evt_door)

USING(spm::evtmgr::EvtScriptCode)

enum DokanScriptNum
{
    IN_DOWN  = 0, ///< [0x0]
    IN_UP    = 1, ///< [0x1]
    IN_LEFT  = 2, ///< [0x2]
    IN_RIGHT = 3  ///< [0x3]
};

typedef struct
{
    u32 flags;
    s32 type;
    s32 field2_0x8;
    const char * name;
    const char * openCase1Name;
    const char * openCase2Name;
    const char * closeCase1Name;
    const char * closeCase2Name;
    const char * field8_0x20;
    const char * field9_0x24;
    const char * field10_0x28;
    const char * mapGrpName;
    const char * hitGrpName1;
    const char * hitGrpName2;
    const char * field14_0x38;
    const char * field15_0x3c;
    EvtScriptCode * interactScript;
    const char ** npcNameList;
    const char ** mobjNameList;
    const char ** itemNameList;
    EvtScriptCode * initScript;
    EvtScriptCode * moveScript;
} DoorDesc;
SIZE_ASSERT(DoorDesc, 0x58)

typedef struct
{
    u32 flags; ///< [0x0]
    const char * name_l; ///< [0x4]
    const char * name_r; ///< [0x8]
    const char * hitName2d; ///< [0xC]
    const char * hitName3d; ///< [0x10]
    const char * destMapName; ///< [0x14]
    const char * destDoorName;  ///< [0x18] loading zone; door, pipe, etc.
    u32 doorSfxIdx; ///< [0x1C]
} MapDoorDesc;
SIZE_ASSERT(MapDoorDesc, 0x20)

typedef struct
{
    s32 scriptNumber;  ///< [0x0] DokanScriptNum
    u16 flags; ///< [0x4]
    u16 _pad_6; ///< [0x6]
    const char * name; ///< [0x8]
    const char * mapName; ///< [0xC]
    const char * hitName2d; ///< [0x10]
    const char * hitName3d; ///< [0x14]
    const char * destMapName; ///< [0x19]
    const char * destDoorName; ///< [0x1C]
} DokanDesc;
SIZE_ASSERT(DokanDesc, 0x20)

#define EVT_DOOR_FLAG_DOOR_OPEN 1

typedef struct
{
    u16 flags; ///< [0x0]
    u8 unknown_0x002[0x004 - 0x002]; ///< [0x2]
    DoorDesc * doorDescs; ///< [0x4]
    s32 door_desc_num; ///< [0x8]
    s32 doorCaseIds[96]; ///< [0xC]
    u8 unknown_0x18c[0x2d8 - 0x18c]; ///< [0x18C]
    DoorDesc * activeDoorDesc; ///< [0x2D8]
    DokanDesc * dokanDescs; ///< [0x2DC]
    s32 dokan_desc_num; ///< [0x2E0]
    s32 dokan2dCaseIds[16]; ///< [0x2E4]
    s32 dokan3dCaseIds[16]; ///< [0x324]
    u32 dokanDescUnkBitmask;  ///< [0x364] some kind of bitmask, purpose unknown
    Unk unknown_0x368; ///< [0x368]
    MapDoorDesc * mapDoorDescs; ///< [0x36C]
    s32 map_door_desc_num; ///< [0x370]
    u8 unknown_0x374[0x47c - 0x374]; ///< [0x374]
    s32 mapDoor2dCaseIds[32]; ///< [0x47C]
    s32 mapDoor3dCaseIds[32]; ///< [0x4FC]
} EvtDoorWork;
SIZE_ASSERT(EvtDoorWork, 0x57c)

extern const char * dokanAnimFiles[4];

UNKNOWN_FUNCTION(evtDoorInit)
UNKNOWN_FUNCTION(evt_door_flag_onoff)
UNKNOWN_FUNCTION(func_800e1040)
UNKNOWN_FUNCTION(func_800e1058)
UNKNOWN_FUNCTION(func_800e1070)
UNKNOWN_FUNCTION(evtDoorCheckMapDoorDescExists)
UNKNOWN_FUNCTION(evtDoorCheckMapDoorDescInUnkMask)
DoorDesc * evtDoorGetActiveDoorDesc();
UNKNOWN_FUNCTION(func_800e11d0)
EVT_DECLARE_USER_FUNC(evt_door_wait_flag, 1)
UNKNOWN_FUNCTION(func_800e120c)
UNKNOWN_FUNCTION(evt_door_cmd)
UNKNOWN_FUNCTION(func_800e186c)
UNKNOWN_FUNCTION(func_800e18d0)
UNKNOWN_FUNCTION(func_800e1934)
UNKNOWN_FUNCTION(func_800e1c6c)
UNKNOWN_FUNCTION(func_800e1d34)
UNKNOWN_FUNCTION(func_800e1f34)
UNKNOWN_FUNCTION(func_800e200c)
UNKNOWN_FUNCTION(evt_door_set_active_door_desc)
UNKNOWN_FUNCTION(func_800e21d0)
UNKNOWN_FUNCTION(func_800e21d8)
UNKNOWN_FUNCTION(func_800e21e0)
UNKNOWN_FUNCTION(evt_door_get_desc)
UNKNOWN_FUNCTION(func_800e2500)
UNKNOWN_FUNCTION(roomBottomlesssCb)

// evt_door_set_door_descs(DoorDesc * descs, s32 count)
EVT_DECLARE_USER_FUNC(evt_door_set_door_descs, 1)

// evt_door_enable_disable_door_desc(bool enableDisable, const char * doorName)
EVT_DECLARE_USER_FUNC(evt_door_enable_disable_door_desc, 2)

UNKNOWN_FUNCTION(func_800e2b78)
UNKNOWN_FUNCTION(func_800e3050)
UNKNOWN_FUNCTION(func_800e32a0)
EVT_DECLARE_USER_FUNC(evt_door_set_dokan_exit_anim, 1)
UNKNOWN_FUNCTION(func_800e34f0)

// evt_door_set_dokan_descs(DokanDesc * descs, s32 count)
EVT_DECLARE_USER_FUNC(evt_door_set_dokan_descs, 2)

// evt_door_enable_disable_dokan_desc(bool enabled, const char * name)
EVT_DECLARE_USER_FUNC(evt_door_enable_disable_dokan_desc, 2)

UNKNOWN_FUNCTION(func_800e3ad4)
UNKNOWN_FUNCTION(func_800e3b08)
UNKNOWN_FUNCTION(func_800e3b60)
UNKNOWN_FUNCTION(func_800e3ef4)
UNKNOWN_FUNCTION(func_800e3f74)
UNKNOWN_FUNCTION(func_800e4014)
UNKNOWN_FUNCTION(func_800e40e0)

// evt_door_set_map_door_descs(MapDoorDesc * descs, s32 count)
EVT_DECLARE_USER_FUNC(evt_door_set_map_door_descs, 2)

// evt_door_enable_disable_map_door_desc(bool enabled, const char * name)
EVT_DECLARE_USER_FUNC(evt_door_enable_disable_map_door_desc, 2)

UNKNOWN_FUNCTION(evt_door_add_map_door_desc_to_unk_mask)

// evt_door_set_event(char *door, int unknown, EvtScriptCode * script)
EVT_DECLARE_USER_FUNC(evt_door_set_event, 3)

EVT_DECLARE_USER_FUNC(evt_door_openable_onoff, 1)
UNKNOWN_FUNCTION(evt_door_get_map_door_desc)
EVT_DECLARE_USER_FUNC(evt_door_handle_spawn, 6)
UNKNOWN_FUNCTION(func_800e56b4)
UNKNOWN_FUNCTION(evt_door_get_dokan_descs)
UNKNOWN_FUNCTION(evt_door_get_dokan_desc_num)
UNKNOWN_FUNCTION(evt_door_get_map_door_descs)
UNKNOWN_FUNCTION(evt_door_get_map_door_desc_num)

EVT_DECLARE(lock_pre_open_evt)
EVT_DECLARE(door_init_evt)
EVT_DECLARE(lock_pre_open_evt)
EVT_DECLARE(evt_door_enter_dokan_down_same_map_evt)
EVT_DECLARE(evt_door_enter_dokan_left_same_map_evt)
EVT_DECLARE(evt_door_enter_dokan_right_same_map_evt)
EVT_DECLARE(evt_door_enter_dokan_down_evt)
EVT_DECLARE(evt_door_enter_dokan_up_evt)
EVT_DECLARE(evt_door_enter_dokan_left_evt)
EVT_DECLARE(evt_door_enter_dokan_right_evt)

/* These are really just parts of evt_door_enter_dokan_left_same_map_evt and
 * evt_door_enter_dokan_right_same_map_evt, but they seem to be called unconventionally */
EVT_DECLARE(lbl_80414a80)
EVT_DECLARE(lbl_80414ad0)
EVT_DECLARE(lbl_80414b88)
EVT_DECLARE(lbl_80415154)
EVT_DECLARE(lbl_804151a4)
EVT_DECLARE(lbl_8041525c)

DECOMP_STATIC(EvtDoorWork * evt_door_wp)

CPP_WRAPPER_END()
