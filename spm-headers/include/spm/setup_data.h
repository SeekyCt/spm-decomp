/*
    setup_data defines the structure of the dat files in "./setup/"
    and handles the item-spawning side of them
*/
#pragma once

#include <common.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::setup_data)

USING(wii::mtx::Vec3)

// v0-5 unknown, v0-4 don't have support for items, v0 is unused
// Skawo has the size of the enemy structs for other versions and an unusual unknown field in v1
// documented in https://github.com/skawo/Super-Paper-Mario-Level-Editor-Randomizer/

typedef struct
{
    s32 instanceId;  ///< [0x0] ignored if 0
    Unk unknown_0x04; ///< [0x4]
    Unk unknown_0x08; ///< [0x8]
    Unk unknown_0x0c; ///< [0xC]
    s32 unitWork[16]; ///< [0x10]
    Unk unknown_0x50; ///< [0x50]
    Unk unknown_0x54; ///< [0x54]
    Unk unknown_0x58; ///< [0x58]
    f32 gravityRotation;  ///< [0x5C] degrees anti-clockwise about the z-axis
} MiscSetupDataV6;
SIZE_ASSERT(MiscSetupDataV6, 0x60)

typedef struct
{
    Vec3 pos; ///< [0x0]
    s32 type;  ///< [0xC] nTemplateNo, index into npcEnemyTemplates
    MiscSetupDataV6 misc; ///< [0x10]
} SetupEnemyV6;
SIZE_ASSERT(SetupEnemyV6, 0x70)

typedef struct
{
    u16 version; ///< [0x0]
    // padding 0x2-3
    SetupEnemyV6 enemies[100]; ///< [0x4]
} SetupFileV6;
SIZE_ASSERT(SetupFileV6, 0x2bc4)

typedef struct
{
    u16 flags;  ///< [0x0] 0x10 and 0x1 required to spawn, others unused
    u16 type;  ///< [0x2] only 0 is supported, which is a coin
    Vec3 pos; ///< [0x4]
} SetupItem;
SIZE_ASSERT(SetupItem, 0x10)

typedef struct
{
    SetupFileV6 main; ///< [0x0]
    s32 itemCount; ///< [0x2BC4]
    s32 itemVersion;  ///< [0x2BC8] 20051201
    SetupItem items[1];  ///< [0x2BCC] itemCount items
} SetupFileV6WithItems;
OFFSET_ASSERT(SetupFileV6WithItems, items, 0x2bcc)

typedef struct
{
    u16 id;  ///< [0x0] only 0 is used
    u16 itemTeplateId;  ///< [0x2] index into setupItemTemplates
} SetupItemTemplate;
SIZE_ASSERT(SetupItemTemplate, 0x4)

extern SetupItemTemplate setupItemTemplates[1]; // only contains id 0 - a coin

/*
    Takes a pointer to the item list of a setup file & its length and spawns them
*/
void setupSpawnItems(s32 count, SetupItem * items);

/*
    Takes a pointer to a setup file and returns the number of items in it, the
    version of the item data and the pointer to the array of items

    Returns all 0s for setup files that aren't v5 or v6, or for v5 & v6 that
    don't have any item data in them
    (This reads uninitialised memory that happens to be 0 because of disc alignment)
*/
void setupReadItemInfo(void * file, s32 * count, s32 * version, SetupItem ** data);

CPP_WRAPPER_END()
