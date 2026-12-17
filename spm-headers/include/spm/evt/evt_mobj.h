/*
    Functions used to spawn map objects with the user_func instruction in evt scripts,
    and the functions the objects use internally
*/

#pragma once

#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/mobjdrv.h>

CPP_WRAPPER(spm::evt_mobj)

USING(spm::evtmgr::EvtEntry)
USING(spm::mobjdrv::MobjEntry)

// evt_mobj_sui handles switches, specifically those with a distinctive yellow stand
// clang-format off
enum MobjSuiType
{
    MOBJ_SUI_BLUE         =  0, ///< [0x0]  Blue Switch
    MOBJ_SUI_RED          =  1, ///< [0x1]  Red Switch
    MOBJ_SUI_BLUE_BIG     =  2, ///< [0x2]  Big Blue Switch, requires Thudley to hit
    MOBJ_SUI_RED_BIG      =  3, ///< [0x3]  Big Red Switch, requires Thudley to hit
    MOBJ_SUI_BLUE_2D      =  4, ///< [0x4]  2D-only Blue Switch
    MOBJ_SUI_RED_2D       =  5, ///< [0x5]  2D-only Red Switch
    MOBJ_SUI_BLUE_3D      =  6, ///< [0x6]  3D-only Blue Switch
    MOBJ_SUI_RED_3D       =  7, ///< [0x7]  3D-only Red Switch
    MOBJ_SUI_ZUN          =  8, ///< [0x8]  Unfinished; red switch with a spinning heart & blue hit effect, disappears on hit
    MOBJ_SUI_RED_NO1      =  9, ///< [0x9]  Red Switch with a 1 on the side in 3D
    MOBJ_SUI_RED_NO2      = 10, ///< [0xA]  Red Switch with a 2 on the side in 3D
    MOBJ_SUI_RED_NO3      = 11, ///< [0xB]  Red Switch with a 3 on the side in 3D
    MOBJ_SUI_RED_NO4      = 12, ///< [0xC]  Red Switch with a 4 on the side in 3D
    MOBJ_SUI_BLUE_SMALL   = 13, ///< [0xD]  Very small Blue Switch, player needs similar Z axis to hit
    MOBJ_SUI_RED_SMALL    = 14, ///< [0xE]  Very small Red Switch, player needs similar Z axis to hit
    MOBJ_SUI_STG3_BLUE    = 15, ///< [0xF]  3-3 Switch in the light blue state, toggles to pink on hit
    MOBJ_SUI_STG3_PINK    = 16, ///< [0x10] 3-3 Switch in the pink state, toggles to light blue on hit
    MOBJ_SUI_STG3_BLUE_2D = 17  ///< [0x11] 2D-only Blue Switch, like type 0x04 but with the tile texture
};
// clang-format on

// evt_mobj_blk handles blocks
enum MobjBlkType
{
    MOBJ_BLK_BRICK_BREAKABLE    = 0,  ///< [0x0]
    MOBJ_BLK_QUESTION           = 1,  ///< [0x1]
    MOBJ_BLK_BRICK_COIN         = 2,  ///< [0x2]
    MOBJ_BLK_BRICK_MULTICOIN    = 3,  ///< [0x3]
    MOBJ_BLK_USED               = 4,  ///< [0x4]
    MOBJ_BLK_LADDER             = 5,  ///< [0x5]
    MOBJ_BLK_BREAKABLE_TILE     = 6,  ///< [0x6]
    MOBJ_BLK_BRICK_RED          = 7,  ///< [0x7]
    MOBJ_BLK_BRICK_2D           = 8,  ///< [0x8]
    MOBJ_BLK_BRICK_3D           = 9,  ///< [0x9]
    MOBJ_BLK_QUESTION_2D        = 10, ///< [0xA]
    MOBJ_BLK_QUESTION_3D        = 11, ///< [0xB]
    MOBJ_BLK_SWITCH_BLUE_2D     = 12, ///< [0xC]
    MOBJ_BLK_SWITCH_BLUE_3D     = 13, ///< [0xD]
    MOBJ_BLK_SWITCH_RED_2D      = 14, ///< [0xE]
    MOBJ_BLK_SWITCH_RED_3D      = 15, ///< [0xF]
    MOBJ_BLK_FLIP_2D            = 16, ///< [0x10]
    MOBJ_BLK_FLIP_3D            = 17, ///< [0x11]
    MOBJ_BLK_SWITCH_RED_NO1     = 18, ///< [0x12]
    MOBJ_BLK_SWITCH_RED_NO2     = 19, ///< [0x13]
    MOBJ_BLK_SWITCH_RED_NO3     = 20, ///< [0x14]
    MOBJ_BLK_SWITCH_RED_NO4     = 21, ///< [0x15]
    MOBJ_BLK_THROWABLE          = 22, ///< [0x16]
    MOBJ_BLK_COLOUR             = 23, ///< [0x17]
    MOBJ_BLK_SWITCH_RED         = 24, ///< [0x18]
    MOBJ_BLK_SWITCH_BLUE        = 25, ///< [0x19]
    MOBJ_BLK_GRAVITY_VERTICAL   = 26, ///< [0x1A]
    MOBJ_BLK_GRAVITY_HORIZONTAL = 27, ///< [0x1B]
    MOBJ_BLK_BLECK_SWITCH_1     = 28, ///< [0x1C]
    MOBJ_BLK_BLECK_SWITCH_2     = 29, ///< [0x1D]
    MOBJ_BLK_BLECK_SWITCH_3     = 30, ///< [0x1E]
    MOBJ_BLK_BLECK_SWITCH_4     = 31  ///< [0x1F]
};

// evt_mobj_hunmer_blk handles the Yellow Blocks that require Cudge to be broken
enum MobjHunmerBlkType
{
    MOBJ_HUNMER_BLK_SMALL = 0, ///< [0x0] Unused
    MOBJ_HUNMER_BLK       = 1, ///< [0x1]
    MOBJ_HUNMER_BLK_STG5  = 2, ///< [0x2] Big yellow block, front masked like Floro Caverns
    MOBJ_HUNMER_BLK_MACHI = 3  ///< [0x3] Big yellow block, front masked like a brick in Flipside
                               ///<       Outskirts
};

// evt_mobj_thako handles chests
enum MobjThakoType
{
    MOBJ_THAKO         = 0, ///< [0x0]
    MOBJ_THAKO_BIG     = 1, ///< [0x1]
    MOBJ_THAKO_DAN     = 2, ///< [0x2]
    MOBJ_THAKO_DAN_BIG = 3  ///< [0x3]
};

/*
    Saves the game
*/
EVT_DECLARE(mobj_save_blk_sysevt)

// evt_mobj_entry(const char * name, const char * animPoseName)
EVT_DECLARE_USER_FUNC(evt_mobj_entry, 2)

// evt_mobj_delete(const char * name)
EVT_DECLARE_USER_FUNC(evt_mobj_delete, 1)

EVT_UNKNOWN_USER_FUNC(evt_mobj_exec_cancel)

// evt_mobj_hit_onoff(bool on, const char * name)
EVT_DECLARE_USER_FUNC(evt_mobj_hit_onoff, 2)

UNKNOWN_FUNCTION(func_800f3714)

// evt_mobj_get_joint_names(const char * name, const char * a2Name, const char * a3Name)
EVT_DECLARE_USER_FUNC(evt_mobj_get_joint_names, 3)

// evt_mobj_flag_onoff(bool on, bool flag4, const char * name, u32 mask)
EVT_DECLARE_USER_FUNC(evt_mobj_flag_onoff, 4)

UNKNOWN_FUNCTION(func_800f38d8)
UNKNOWN_FUNCTION(func_800f3980)

// evt_mobj_get_position(const char * name, f32& x, f32& y, f32& z)
EVT_DECLARE_USER_FUNC(evt_mobj_get_position, 4)

// evt_mobj_set_position(const char * name, f32 x, f32 y, f32 z)
EVT_DECLARE_USER_FUNC(evt_mobj_set_position, 4)

// evt_mobj_set_scale(const char * name, f32 xScale, f32 yScale, f32 zScale)
EVT_DECLARE_USER_FUNC(evt_mobj_set_scale, 4)

// evt_mobj_set_rotation(const char * name, f32 xRotation, f32 yRotation, f32 zRotation)
EVT_DECLARE_USER_FUNC(evt_mobj_set_rotation, 4)

// evt_mobj_set_anim(const char * mobjName, const char * animName)
EVT_DECLARE_USER_FUNC(evt_mobj_set_anim, 2)

// evt_mobj_wait_animation_end(const char * name, UNUSED)
EVT_DECLARE_USER_FUNC(evt_mobj_wait_animation_end, 2)

UNKNOWN_FUNCTION(evt_mobj_set_interact_script)
UNKNOWN_FUNCTION(evt_mobj_set_item)
UNKNOWN_FUNCTION(func_800f3fa8)
UNKNOWN_FUNCTION(func_800f4018)
EVT_DECLARE_USER_FUNC(evt_mobj_check, 2)
UNKNOWN_FUNCTION(func_800f429c)
s32 mobj_sui(MobjEntry * mobj);
s32 mobj_sui_stg3(MobjEntry * mobj);

// evt_mobj_sui(s32 type, const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * hitScript, EvtVar/bool inactive, void * stg3SuiNames)
// stg3SuiNames is an instanceName array exclusively used for sui types 15/16 (Pink/Blue) to toggle
// other switches with types 15/16
EVT_DECLARE_USER_FUNC(evt_mobj_sui, 8)

UNKNOWN_FUNCTION(mobj_jump_kumo)
UNKNOWN_FUNCTION(mobj_big_jump_kumo)
UNKNOWN_FUNCTION(evt_mobj_jump_kumo)
UNKNOWN_FUNCTION(mobj_jumpstand)

// evt_mobj_jumpstand(s32 type, const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * interactScript, EvtVar inactive
EVT_DECLARE_USER_FUNC(evt_mobj_jumpstand, 8)

UNKNOWN_FUNCTION(mobj_hunmer_blk)

// evt_mobj_hunmer_blk(s32 type, const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * interactScript, EvtVar inactive)
EVT_DECLARE_USER_FUNC(evt_mobj_hunmer_blk, 7)

s32 mobj_zyo(MobjEntry * entry);
UNKNOWN_FUNCTION(func_800f5a48)

// evt_mobj_zyo(const char * name, s32 lockItemId, f32 x, f32 y, f32 z, f32 yRotation,
//              EvtScriptCode * interactScript, EvtScriptCode * openScript, EvtVar inactive)
// The interactScript normally handles window selection logic (although this is NOT hardcoded),
// openScript handles what happens after the lock is opened.
EVT_DECLARE_USER_FUNC(evt_mobj_zyo, 9)

s32 mobj_thako(MobjEntry * entry);

// evt_mobj_thako(s32 type, const char * name, f32 x, f32 y, f32 z, EvtScriptCode * interactScript,
//              EvtScriptCode * openScript, s32 item, EvtVar/bool opened)
EVT_DECLARE_USER_FUNC(evt_mobj_thako, 9)

UNKNOWN_FUNCTION(mobj_kan)

/*
    Spawns a sign mobj

    rotation:
        0 for facing 2d camera
        1 for perpendicular to 2d camera
*/

// evt_mobj_kan(bool rotation, const char * name, f32 x, f32 y, f32 z,
//              EvtScriptCode * interactScript, EvtVar UNUSED)
EVT_DECLARE_USER_FUNC(evt_mobj_kan, 7)

UNKNOWN_FUNCTION(mobj_arrow)

// evt_mobj_arrow(const char * name, f32 x, f32 y, f32 z, UNK arg5)
EVT_DECLARE_USER_FUNC(evt_mobj_arrow, 5)

/*
    Gets the item id for a mobj_blk to drop

    If using a fixed item, returns that
    If using a chance table, returns a random id from that
*/
UNKNOWN_FUNCTION(mobj_blk_decideItem)

s32 mobj_blk(MobjEntry * entry);
s32 mobj_blk_multicoin(MobjEntry * entry);
s32 mobj_blk_breakable(MobjEntry * entry);
s32 mobj_blk_used(MobjEntry * entry);
s32 mobj_blk_ladder(MobjEntry * entry);
s32 mobj_blk_flip(MobjEntry * entry);
s32 mobj_blk_switch(MobjEntry * entry);
s32 mobj_blk_throwable(MobjEntry * entry);
s32 mobj_blk_colour(MobjEntry * entry);
s32 mobj_blk_gravity(MobjEntry * entry);
s32 mobj_blk_bleck_switch(MobjEntry * entry);

/*
    Spawns a block mobj (question, brick & variants)

    types:
        0 = brick block
        1 = question block
        the rest unknown

    6th param can be 2 things:
        s32 itemId
        or
        ChanceEntry * chanceTable
        Format is an array of the following struct, terminated by one with an id of 0
        struct ChanceEntry
        {
            s32 itemId;
            s32 chance;
        }
*/
// evt_mobj_blk(s32 type, char * instanceName, f32 x, f32 y, f32 z,
//              s32 itemId / ChanceEntry * chanceTable, EvtScript * hitScript, bool inactive)
EVT_DECLARE_USER_FUNC(evt_mobj_blk, 8)

UNKNOWN_FUNCTION(mobj_eria_block)

// evt_mobj_eria_block(const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * interactScript, bool inactive)
EVT_DECLARE_USER_FUNC(evt_mobj_eria_block, 6)

UNKNOWN_FUNCTION(func_800f97f0)
UNKNOWN_FUNCTION(func_800f9b14)
UNKNOWN_FUNCTION(mobj_fire_block)

// evt_mobj_fire_block(const char * instanceName, f32 x, f32 y, f32 z,
//              s32 numFire, f32 angle, f32 moveDir, UNUSED arg8, bool stationary
// arg8 is technically EvtScriptCode * interactScript, but it's unused and nonfunctional
EVT_DECLARE_USER_FUNC(evt_mobj_fire_block, 9)

UNKNOWN_FUNCTION(mobj_hip_kui)

// evt_mobj_hip_kui(s32 type, const char * instanceName, f32 x, f32 y, f32 z,
//              EvtScriptCode * descendScript, EvtScriptCode * ascendScript, bool state
// type 0 is a medium height post, 1 is tall. state is 1 when ground pounded, else 0
// descendScript activates when ground pounding a post from up --> down; ascendScript activates down
// --> up
EVT_DECLARE_USER_FUNC(evt_mobj_hip_kui, 8)

UNKNOWN_FUNCTION(mobj_kaze)
UNKNOWN_FUNCTION(mobjGetKazePosition)
UNKNOWN_FUNCTION(updateKazePosition)
UNKNOWN_FUNCTION(mobjDeleteKaze)
UNKNOWN_FUNCTION(evt_mobj_kaze)
UNKNOWN_FUNCTION(mobj_save_blk)

/*
    Spawns a save block mobj
*/
// evt_mobj_save_blk(char * instanceName, f32 x, f32 y, f32 z, EvtScriptCode * interactScript)
EVT_DECLARE_USER_FUNC(evt_mobj_save_blk, 5)

CPP_WRAPPER_END()
