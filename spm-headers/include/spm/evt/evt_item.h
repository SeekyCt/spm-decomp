#pragma once

#include <common.h>
#include <evt_cmd.h>

CPP_WRAPPER(spm::evt_item)

EVT_DECLARE_USER_FUNC(evt_item_event_free_work, 0)

// evt_item_entry(char * name, s32 itemId, s32 unused, f32 x, f32 y, f32 z, s32 behaviour, void
// *pickupScript, EvtVar switchNumber, EvtEntry * ret)
EVT_DECLARE_USER_FUNC(evt_item_entry, 10)

// evt_item_delete(const char * name)
EVT_DECLARE_USER_FUNC(evt_item_delete, 1)

// evt_item_get_position(const char * name, f32 x, f32 y, f32 z)
EVT_DECLARE_USER_FUNC(evt_item_get_position, 4)

// evt_item_set_position(const char* name, f32 x, f32 y, f32 z)
EVT_DECLARE_USER_FUNC(evt_item_set_position, 4)

// evt_item_flag_onoff(bool onOff, char * name, u32 flags)
EVT_DECLARE_USER_FUNC(evt_item_flag_onoff, 3)

// evt_item_icon_flag_onoff(bool onOff, char * name, u32 flags)
EVT_DECLARE_USER_FUNC(evt_item_icon_flag_onoff, 3)

// evt_item_set_alpha(char * name, s32 unused, s32 unused, s32 unused, u8 alpha)
EVT_DECLARE_USER_FUNC(evt_item_set_alpha, 5)

// evt_item_set_scale(char * name, f32 scale)
EVT_DECLARE_USER_FUNC(evt_item_set_scale, 2)

// evt_item_wait_collected(const char *name)
EVT_DECLARE_USER_FUNC(evt_item_wait_collected, 1)

EVT_UNKNOWN_USER_FUNC(evt_item_spawn_thunder)

// evt_item_get_ptr(char * name, EvtEntry * ret)
EVT_DECLARE_USER_FUNC(evt_item_get_ptr, 2)

// evt_item_arc_to(char * name, f32 x, f32 y, f32 z, s32 height, f32 unk, f32 speed)
EVT_DECLARE_USER_FUNC(evt_item_arc_to, 7)

// evt_item_player_hold(const char *name)
EVT_DECLARE_USER_FUNC(evt_item_player_hold, 1)

// evt_item_get_entry_name(EvtEntry * entry, char * ret)
EVT_DECLARE_USER_FUNC(evt_item_get_entry_name, 2)

CPP_WRAPPER_END()
