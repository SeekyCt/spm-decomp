#pragma once

#include <common.h>
#include <evt_cmd.h>
#include <spm/evtmgr.h>
#include <spm/npcdrv.h>

CPP_WRAPPER(spm::npc_tile)

USING(spm::npcdrv::NPCEntry)
USING(spm::evtmgr::EvtEntry)

typedef struct
{
    u8 unknown_0x0[0x14 - 0x0]; ///< [0x0]
    f32 xRotationLimiter; ///< [0x14]
    f32 yRotationLimiter; ///< [0x18]
    f32 zRotationLimiter; ///< [0x1C]
    u8 unknown_0x20[0x5c - 0x20]; ///< [0x0]
    f32 rotationSpeedScale; ///< [0x5C]
    f32 rotationSpeed1; ///< [0x60]
    f32 rotationSpeed2; ///< [0x64]
    u8 unknown_0x68[0xf0 - 0x68]; ///< [0x0]
} TileoidWork;
SIZE_ASSERT(TileoidWork, 0xf0)

void npc_tile_init_work(EvtEntry * evtEntry);

s32 npc_tile_setup_work(EvtEntry * evtEntry);

EVT_DECLARE(npc_tile_common_onspawn_evt)

CPP_WRAPPER_END()
