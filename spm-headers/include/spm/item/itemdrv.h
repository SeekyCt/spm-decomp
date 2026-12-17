/*
    itemdrv handles in-world items
*/

#pragma once

#include <common.h>
#include <spm/camdrv.h>
#include <spm/effdrv.h>
#include <spm/evtmgr.h>
#include <spm/filemgr.h>
#include <spm/hitdrv.h>
#include <spm/icondrv.h>
#include <spm/memory.h>
#include <spm/winmgr.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mobjdrv)

struct _MobjEntry;

CPP_WRAPPER_END()

CPP_WRAPPER(spm::itemdrv)

USING(spm::camdrv::CameraId)
USING(spm::effdrv::EffEntry)
USING(spm::evtmgr::EvtScriptCode)
USING(spm::evtmgr::EvtVar)
USING(spm::filemgr::FileEntry)
USING(spm::hitdrv::HitCheckQuery)
USING(spm::hitdrv::HitObj)
USING(spm::icondrv::IconEntry)
USING(spm::memory::SmartAllocation)
USING(spm::mobjdrv::_MobjEntry)
USING(spm::winmgr::WinmgrEntry)
USING(spm::winmgr::WinmgrSelect)
USING(wii::mtx::Vec2)
USING(wii::mtx::Vec3)

#define ITEM_NAME_MAX 12

enum FLAG_ENUM ItemFlag
{
    /// [0x1]
    /// Slot used
    ITEM_FLAG_ACTIVE = (1 << 0),
    /// [0x2]
    ITEM_FLAG_UNCOLLECTABLE = (1 << 1),
    /// [0x4]
    /// Changes animpose camid to backdrop when pouch item collected
    ITEM_FLAG_DISPLAY_ANIMPOSE_COLLECTED = (1 << 2),
    /// [0x8]
    ITEM_FLAG_COLLECT = (1 << 3),
    /// [0x10]
    /// Will not move & only spin after spawning from a block (e.g. Happy Flower)
    ITEM_FLAG_BLK_STAY_STILL = (1 << 4),
    /// [0x20]
    /// Movement tends toward X axis (Not meaningful for  some action types)
    ITEM_FLAG_SPAWNED_2D = (1 << 5),
    /// [0x40]
    /// ^ but Z axis
    ITEM_FLAG_SPAWNED_3D = (1 << 6),
    /// [0x80]
    ITEM_FLAG_BACKGROUND = (1 << 7),
    /// [0x100]
    ITEM_FLAG_FLICKER = (1 << 8),
    /// [0x200]
    /// Can perish based on item->perishTime
    ITEM_FLAG_PERISHABLE = (1 << 9),
    /// [0x400]
    /// Can be despawned to free itementry space if there's an overflow
    ITEM_FLAG_LOW_PRIO = (1 << 10),
    /// [0x800]
    ITEM_FLAG_INVISIBLE = (1 << 11),
    /// [0x1000]
    ITEM_FLAG_SPIN = (1 << 12),
    /// [0x2000]
    ITEM_FLAG_ASCENDING_FROM_BLK = (1 << 13),
    /// [0x4000]
    ITEM_FLAG_HAPPY_COIN = (1 << 14),
    /// [0x8000]
    ITEM_FLAG_NO_XP_GAIN = (1 << 15),
    /// [0x10000]
    /// Never assigned, trig flag
    ITEM_FLAG_BLK_REVERSE_MOVE_DIR = (1 << 16),
    /// [0x20000]
    /// Clears when a leaping pouchitem bounces on a floor or ceiling
    ITEM_FLAG_LEAP_UNCOLLECTABLE = (1 << 17),
    /// [0x40000]
    /// Caught by Thoreau
    ITEM_FLAG_CAUGHT = (1 << 18),
    /// [0x80000]
    /// Prevents an item from being grabbed by Thoreau
    ITEM_FLAG_DISABLE_CATCH = (1 << 19),
    /// [0x100000]
    ITEM_FLAG_DISABLE_3D = (1 << 20),
    /// [0x200000]
    ITEM_FLAG_DISABLE_2D = (1 << 21),
    /// [0x400000]
    /// Slows down falling speed
    ITEM_FLAG_HIT_WATER_SURFACE = (1 << 22),
    /// [0x800000]
    /// Stops animating entirely, becomes uncollectable
    ITEM_FLAG_FREEZE = (1 << 23),
    /// [0x1000000]
    ITEM_FLAG_DISABLE_SHADOW = (1 << 24),
    /// [0x2000000] Can still animate, but physics will not update
    ITEM_FLAG_PAUSE_PHYSICS = (1 << 25),
    /// [0x4000000] Disables catch, collection, and searching
    ITEM_FLAG_SHOP_DISPLAY = (1 << 26),
    /// [0x8000000] Controls red pulse effect when an item is highlighted with Tippi
    ITEM_FLAG_SEARCH_HIGHLIGHT = (1 << 27),
    /// [0x10000000]
    ITEM_FLAG_GRAV_DOWN = (1 << 28),
    /// [0x20000000]
    ITEM_FLAG_GRAV_UP = (1 << 29),
    /// [0x40000000]
    ITEM_FLAG_GRAV_LEFT = (1 << 30),
    /// [0x80000000]
    ITEM_FLAG_GRAV_RIGHT = (1 << 31)
};

enum ItemAction
{
    ITEM_ACTION_NULL            = 0,  ///< [0x0]
    ITEM_ACTION_FALL            = 1,  ///< [0x1]
    ITEM_ACTION_BLK_COIN_LEAP   = 2,  ///< [0x2]
    ITEM_ACTION_BLK_ITEM_MOVE   = 3,  ///< [0x3]
    ITEM_ACTION_MEGA_STAR_LEAP  = 4,  ///< [0x4]
    ITEM_ACTION_ITEM_LEAP       = 5,  ///< [0x5]
    ITEM_ACTION_GOLD_BAR_TOSS   = 6,  ///< [0x6]
    ITEM_ACTION_DELETE          = 7,  ///< [0x7]
    ITEM_ACTION_POUCH_ITEM_GET  = 8,  ///< [0x8]
    ITEM_ACTION_ITEM_GET        = 9,  ///< [0x9]
    ITEM_ACTION_CAUGHT          = 10, ///< [0xA]
    ITEM_ACTION_DROP_FROM_CATCH = 11, ///< [0xB]
    ITEM_ACTION_SPACE_ITEM_TOSS = 12  ///< [0xC]
};

typedef struct
{
    /** [0x00]
        See ItemFlag enum */
    u32 flags;
    char name[ITEM_NAME_MAX]; ///< [0x4]
    s16 type; ///< [0x10]
    s16 behaviour; ///< [0x12]
    Vec3 position; ///< [0x14]
    f32 scale; ///< [0x20]
    IconEntry * icon; ///< [0x24]
    s32 animPoseId; ///< [0x28]
    EvtVar switchNumber; ///< [0x2C]
    EvtScriptCode * pickupScript; ///< [0x30]
    /** [0x34]
        See ItemAction enum */
    s16 action;
    s16 actionState; ///< [0x36]
    f32 spawnBlkYPos; ///< [0x38]
    f32 moveAngle; ///< [0x3C]
    f32 moveAngle2; ///< [0x40]
    Vec2 moveSpeed; ///< [0x44]
    f32 moveSpeedBounceDecay; ///< [0x4C]
    u64 time_0x50; ///< [0x50]
    u64 time_0x58; ///< [0x58]
    u64 time_0x60; ///< [0x60]
    u64 time_0x68; ///< [0x68]
    u64 perishTimer; ///< [0x70]
    Unk32 unknown_0x78; ///< [0x78]
    u32 flagsBackup; ///< [0x7C]
    s32 coinSwId; ///< [0x80]
    u8 numLeapSfxPlayed; ///< [0x84]
} ItemEntry;
SIZE_ASSERT(ItemEntry, 0x88)

typedef struct
{
    bool active; ///< [0x0]
    bool isBigCoin; ///< [0x1]
    u8 pad_0x02[2]; ///< [0x2]
    Vec3 position; ///< [0x4]
    f32 fallSpeed; ///< [0x10]
    /** [0x14]
        Sparkle effect */
    EffEntry * eff;
    /** [0x18]
        Ptr to the coin itself */
    ItemEntry * item;
} HappyCoinEntry;
SIZE_ASSERT(HappyCoinEntry, 0x1c)

typedef struct
{
    bool active; ///< [0x0]
    u8 pad_0x01[3]; ///< [0x1]
    /** [0x04]
        Data is HappyCoinEntry * entries[num] */
    SmartAllocation * entries;
    s32 num; ///< [0x8]
    /** [0x0C]
        AnimPose ID for the happy flower element overlaid onto Happy Coins */
    s32 flowerAnimPoseId;
    u64 time; ///< [0x10]
} CoinRainWork;
SIZE_ASSERT(CoinRainWork, 0x18)

typedef struct
{
    /** [0x00]
        0x100 */
    s32 num;
    /** [0x04]
        Array of num */
    ItemEntry * entries;
    EffEntry * itemGetEff; ///< [0x8]
    WinmgrSelect * invFullSelect; ///< [0xC]
    s32 winmgrEntryId; ///< [0x10]
    /** [0x14]
        All unused vars? */
    u8 unknown_0x14[0x20 - 0x14];
    /** [0x20]
        Updated when an item is collected, but never actually used */
    char marioPrevPoseName[64];
    s32 msgBoxPausewinId; ///< [0x60]
    s32 tutorialMsgWindowId; ///< [0x64]
    CoinRainWork coinRain; ///< [0x68]
} ItemWork;
SIZE_ASSERT(ItemWork, 0x80)

DECOMP_STATIC(ItemWork itemdrv_work)
DECOMP_STATIC(ItemWork * itemdrv_wp)

/*
    Returns a pointer to the ItemWork instance
*/
ItemWork * itemGetWork();

/*
    Initialise data used by item functions
*/
void itemInit();
void itemReInit();

/*
    Disp callback for items using an animpose id instead of an icon entry
*/
void itemAnimPoseDisp(CameraId camId, ItemEntry * entry);

/*
    Handles the effect on the player and sound effects of picking up a non-pouch item
*/
void itemCollectEffect(Vec3 * position, s32 type);

/*
    Pauses/unpauses physics updates for all items
*/
void itemPausePhysics();
void itemUnpausePhysics();

/*
    Updates item behavior every frame
*/
void itemMain();

/*
    Spawns an item
    Switch number is the script variable (usually GSWF) indicating if it's already been collected
*/
ItemEntry * itemEntry(const char * name, s32 type, s32 behaviour, f32 x, f32 y, f32 z,
                      EvtScriptCode * pickupScript, EvtVar switchNumber);

/*
    Despawns an item
*/
void itemDelete(const char * name);

/*
    Gets an ItemEntry by name
*/
ItemEntry * itemNameToPtr(const char * name);

/*
    Plays the "leap" sound effect when an item hits the ground
*/
void itemPlayLeapSfx(ItemEntry * entry);

/*
    Handles simple falling physics for items in action type ITEM_ACTION_FALL
*/
void itemFall(ItemEntry * entry);

/*
    Handles physics for multiple complex action types
*/
void itemLeap(ItemEntry * entry);

/*
    Handles an item spawning and rising from inside a block
    Also handles simple moving physics for item types such as Mushrooms and Fast/Slow Flowers
*/
void itemSpawnBlkItem(ItemEntry * entry);

/*
    Handles physics for when an item is dropped or thrown from a full inventory in space (4-1/4-3)
*/
void itemLeapSpace(ItemEntry * entry);

/*
    Displays the text shown when a pouch item is obtained
    dispFunc callback for the WinmgrEntry used in itemCollectPouchItem
*/
void itemGetDisp(WinmgrEntry * window);

/*
    Handles pickup behavior for pouch items
*/
s32 itemCollectPouchItem(ItemEntry * entry);

/*
    Handles most of the pickup behaviour for non-inventory items (deletion, xp, switchNumber etc)
    Calls itemCollectEffect for the rest
*/
s32 itemCollect(s32 entryId, ItemEntry * entry);

/*
    Returns true if the item with the provided name exists & is in action id
    ITEM_ACTION_POUCH_ITEM_GET
*/
bool itemCheckCollected(const char * name);

/*
    Converts an item type name to the id for that item type
    Type names are the name field from items.txt with the following prefixes
        - ITEM_ID_USE_ for items with ids in the range 65-119 (inclusive)
        - ITEM_ID_COOK_ for items with ids in the range 120-215 (inclusive)
        - ITEM_ID_CARD_ for items with ids in the range 282-537 (inclusive)
    (Items that don't fall within any of these ranges can not be used)
*/
s32 itemTypeNameToId(const char * typeName);

/*
    Returns true if an interacted hitobj should cause an item to register collision detection
    Used as a callback for various item collision check functions
*/
bool itemCheckValidCollision(HitCheckQuery * hcp, HitObj * hitObj);

/*
    Checks for certain collision interactions
*/
HitObj * itemCheckWall(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 * moveAngleOut, f32 p6,
                       f32 p7, f32 moveAngleIn);
HitObj * itemCheckFloor(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 p5);
HitObj * itemCheckCeiling(ItemEntry * entry, f32 * x, f32 * y, f32 * z, f32 p5);

/*
    Normalizes an item's position about a detected nearby ceiling's position
    Prevents items tossed from a full inventory from being thrown through a ceiling
*/
HitObj * itemCheckNearbyCeiling(ItemEntry * item);

/*
    Extremely buggy; implementation is effectively completely unused in retail
*/
void itemBlkGiveContainingItem(_MobjEntry * mobj);

/*
    Checks if any valid items in the world are interacting with Thoreau in his grab state
*/
ItemEntry * itemCheckCaught(f32 * distance, f32 x, f32 y, f32 z, f32 sclX, f32 sclY);

/*
    Sets up an item to be caught by Thoreau
*/
void itemCatch(ItemEntry * entry);

/*
    Collects an item after grabbing it with Thoreau
*/
void itemCollectFromCatch(ItemEntry * entry);

/*
    Drops an item after grabbing it with Thoreau
    Achieved by bouncing on an enemy after grabbing an item
*/
void itemDropFromCatch(ItemEntry * entry);

/*
    Sets the current animation of an item
    Only works for item entries with an animPoseId
*/
void itemSetAnim(const char * itemName, const char * animName);

/*
    Gets the gravity rotation of an item in degrees
*/
f32 itemGetGravRotation(ItemEntry * entry);

/*
    Checks for the existence of any items in the world with the specified item type
*/
bool itemCheckForType(s32 type);

/*
    Sets position, fall speed, and sparkle effects for a coin rain Happy Coin
*/
void itemActivateHappyCoin(s32 entryId, HappyCoinEntry * entry);

/*
    Initiates Happy Flower coin rain
*/
void itemCoinRainInit();

/*
    Ends coin rain
*/
void itemCoinRainEnd();

/*
    Disp callback for the flower element on a Happy Coin
*/
void itemCoinRainDisp(CameraId camId, Unk param_2);

/*
    Updates coin rain state & happy coin entries
*/
void itemCoinRainMain();

/*
    Removes a happy coin's flower element when collected
*/
void itemDeleteHappyCoinEff(ItemEntry * entry);

CPP_WRAPPER_END()
