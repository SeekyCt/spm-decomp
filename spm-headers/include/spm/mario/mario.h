/*
    mario controls the player characters of the game
*/

#pragma once

#include <common.h>
#include <spm/fairy.h>
#include <spm/hitdrv.h>
#include <spm/mobjdrv.h>
#include <spm/npcdrv.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::mario)

USING(spm::fairy::FairyEntry)
USING(spm::hitdrv::HitObj)
USING(spm::mobjdrv::MobjEntry)
USING(spm::npcdrv::NPCEntry)
USING(wii::mtx::Vec3)
USING(wii::mtx::Vec3i)
USING(wii::mtx::Mtx34)

// Returns an override for the name
typedef const char *(MarioAnimChangeHandler) (const char * newAnimName);

enum PlayerCharacter
{
    PLAYER_MARIO  = 0, ///< [0x0]
    PLAYER_PEACH  = 1, ///< [0x1]
    PLAYER_BOWSER = 2, ///< [0x2]
    PLAYER_LUIGI  = 3  ///< [0x3]
};

typedef struct
{
    f32 jumpFallPhase; ///< [0x0]
    f32 maxJumpFallPhase; ///< [0x4]
    f32 speedY; ///< [0x8]
    f32 initJumpSpeed; ///< [0xC]
    f32 jumpAccel; ///< [0x10]
    f32 param_3; ///< [0x14]
    f32 param_4; ///< [0x18]
    f32 nextSpeedY; ///< [0x1C]
    f32 nextJumpAccel; ///< [0x20]
    f32 nextParam_3; ///< [0x24]
    f32 nextParam_4; ///< [0x28]
    f32 terminalVelocity; ///< [0x2C]
    f32 jumpFallYDifference; ///< [0x30]
} MarioJumpFallPara;
SIZE_ASSERT(MarioJumpFallPara, 0x34)

/*
    Called every frame, fairy is deleted when true is returned
*/
typedef bool(MarioFairyFlagDeleteFunc)(void * data, bool deletionHint);

/*
    Called when deleted, unless deleted from flag delete func
*/
typedef void(MarioFairyDeleteFunc)(void * data, void * param);

/*
    Called every frame, commands unknown
*/
typedef void(MarioFairyMainFunc)(void * data, s32 command);

typedef struct _MarioFairy
{
    /*
        0x8000 deletion hint (for flag delete func)
        0x2 store data in main heap, not map heap
        0x1 active
        Others unknown
    */
    u16 flags; ///< [0x0]
    u8 id; ///< [0x2]
    u8 slotId;  ///< [0x3] index in MarioWork's array this is stored at
    void * data; ///< [0x4]
    MarioFairyFlagDeleteFunc * flagDeleteFunc; ///< [0x8]
    MarioFairyDeleteFunc * deleteFunc; ///< [0xC]
    MarioFairyMainFunc * mainFunc; ///< [0x10]
    struct _MarioFairy * next; ///< [0x14]
    struct _MarioFairy * prev; ///< [0x18]
} MarioFairy;
SIZE_ASSERT(MarioFairy, 0x1c)

struct _MarioStatus;

/*
    Returns true if deleted, false otherwise
    Commands:
        1 start
        2 restart?
*/
typedef bool(MarioStatusMainFunc)(struct _MarioStatus * status, Vec3 * iconPos, s32 command);

/*
    Returns true if it should be deleted, false otherwise
    Return is ignored except in marioStatusDeleteAll
*/
typedef bool(MarioStatusDeleteFunc)(struct _MarioStatus * status, s32 level);

/*
    Called on map change
*/
typedef void(MarioStatusMapChangeFunc)(struct _MarioStatus * status);

typedef struct _MarioStatus
{
    /*
        0x1 active
        Others unknown
    */
    u32 flags; ///< [0x0]
    u32 type;  ///< [0x4] same values as MarioWork.statusFlags
    f32 timer;  ///< [0x8] time remaining, counts down to 0 in increments of marioSpeedScale
    void * userWork; ///< [0xC]
    MarioStatusMainFunc * mainFunc; ///< [0x10]
    MarioStatusDeleteFunc * deleteFunc; ///< [0x14]
    MarioStatusMapChangeFunc * mapChangeFunc; ///< [0x18]
    struct _MarioStatus * prev; ///< [0x1C]
    struct _MarioStatus * next; ///< [0x20]
} MarioStatus;
SIZE_ASSERT(MarioStatus, 0x24)

enum MarioGravityType
{
    MARIO_GRAVITY_DOWN  = 0, ///< [0x0]
    MARIO_GRAVITY_UP    = 1, ///< [0x1]
    MARIO_GRAVITY_LEFT  = 2, ///< [0x2]
    MARIO_GRAVITY_RIGHT = 3, ///< [0x3]
    MARIO_GRAVITY_MAX   = 4  ///< [0x4]
};

/*
    Commands:
        0 start
        1 update
        2 end
*/
typedef void(MarioAcrobatCallback)(s32 command);

typedef struct
{
    f32 min; ///< [0x0]
    f32 max; ///< [0x4]
} MarioPaneBoundary;
SIZE_ASSERT(MarioPaneBoundary, 0x8)

/*
    Returns true if the pane change is allowed
*/
typedef bool(MarioPaneChangeFunc)(s32 newPane);

#define MOT_STAY 0x00 // Standing still
#define MOT_WALK 0x01 // Walking slowly
#define MOT_DASH 0x02 // Walking at full speed
#define MOT_JUMP 0x03 // Jumping normally
#define MOT_CROUCH 0x04 // Crouching
#define MOT_SLIDE 0x05 // Sliding off of a slope
#define MOT_JUMP_EVT 0x06 // Called by evt_mario_jump_to for actions such as jumping on red trampolines & POW Block hits
#define MOT_SPRING 0x07 // Blue trampolines, 7-3 clouds
#define MOT_HIT_SUI 0x08 // Hitting a switch object (mobj_sui)
#define MOT_BOUNCE 0x09 // Jumping off of an NPC
#define MOT_FALL 0x0A // Falling in the air
#define MOT_11 0x0B
#define MOT_12 0x0C
#define MOT_13 0x0D
#define MOT_THUDLEY_AIR 0x0E // In the air while using thudley
#define MOT_THUDLEY_LAND 0x0F // Landing whlie using thudley
#define MOT_HAMMER 0x10 // Using cudge
#define MOT_JABARA 0x11 // Luigi spring jump(?)
#define MOT_SLIT 0x12 // Thin with slim
#define MOT_TALK 0x13 // Talking to an NPC
#define MOT_HAZARD_RESPAWN_UNUSED 0x14 // Synonymous with the below; same mainfunc, always sets mot id to 21
#define MOT_HAZARD_RESPAWN 0x15 // Jumping on spikes and respawning, i.e. 3-3, 3-4, 8-2
#define MOT_HAZARD_RESPAWN_END 0x16 // Almost certainly unused; most of this behavior is just handled by the above anyway
#define MOT_FORCE_RESET 0x17 // ? TTYD name, unused
#define MOT_DEATH 0x18
#define MOT_BOTTOMLESS 0x19 // Respawning from falling
#define MOT_FLIP_AIR 0x1A // Flip into midair
#define MOT_HIT 0x1B // Taking damage from an NPC
#define MOT_DAMAGE 0x1C // Taking damage not from an NPC
#define MOT_SUCK_IN 0x1D // Bleck big portal and Brobot L-Type sucking-in effect
#define MOT_LIFE_SHROOM 0x1E
#define MOT_31 0x1F
#define MOT_32 0x20
#define MOT_33 0x21
#define MOT_34 0x22
#define MOT_35 0x23
#define MOT_GRAB 0x24 // Throwing thoreau
#define MOT_BOMB 0x25 // Placing boomer
#define MOT_FLEEP 0x26 // Using fleep
#define MOT_SHRINK 0x27 // Shrinking with dottie
#define MOT_GROW 0x28 // Growing with dottie
#define MOT_PICCOLO 0x29 // Using piccolo
#define MOT_BARRY 0x2A // Using barry
#define MOT_SPINDASH 0x2B
#define MOT_CARRIE_MOUNT 0x2C // Mounting carrie
#define MOT_CARRIE_DISMOUNT 0x2D // Dismounting carrie
#define MOT_46 0x2E
#define MOT_47 0x2F
#define MOT_48 0x30
#define MOT_49 0x31
#define MOT_50 0x32
#define MOT_51 0x33
#define MOT_52 0x34
#define MOT_53 0x35
#define MOT_54 0x36
#define MOT_55 0x37
#define MOT_56 0x38
#define MOT_57 0x39
#define MOT_58 0x3A
#define MOT_59 0x3B
#define MOT_60 0x3C
#define MOT_61 0x3D
#define MOT_62 0x3E
#define MOT_63 0x3F
#define MOT_64 0x40
#define MOT_65 0x41
#define MOT_66 0x42
#define MOT_67 0x43
#define MOT_MEGA_STAR 0x44
#define MOT_SWIM 0x45 // Off-ground underwater
#define MOT_SPACE_SWIM 0x46 // In space; 4-1/4-3
#define MOT_CHAR_CHANGE 0x47 // Changing character
#define MOT_FAIRY_CHANGE 0x48 // Changing pixl
#define MOT_FLIP 0x49 // Flipping to 2d/3d
#define MOT_GLIDE 0x4A // Peach parasol glide
#define MOT_GUARD 0x4B // Peach parasol guard
#define MOT_FIRE 0x4C // Bowser fire
#define MOT_77 0x4D

// Off ground, in water
#define MARIO_MISC_FLAG_SWIM 0x20000000

// Swimming in space (i.e. 4-1/4-3 state)
#define MARIO_MISC_FLAG_SPACE_SWIM 0x400000

// Squirps enabled
#define MARIO_MISC_FLAG_SQUIRPS 0x200000

// Luvbi enabled
#define MARIO_MISC_FLAG_LUVBI 0x80000

// Near top of water?
#define MARIO_MISC_FLAG_0x400 0x400

// Can jump out of water?
#define MARIO_MISC_FLAG_0x200 0x200

// In water
#define MARIO_MISC_FLAG_WATER 0x100

// Jumping out of water
#define MARIO_MISC_FLAG_WATER_JUMP 0x10

// Where did he go?
#define MARIO_DISP_FLAG_INVISIBLE 0x1

// Locks the current anim pose
#define MARIO_DISP_FLAG_LOCK_POSE 0x2

// Forces Mario to face the toward the screen at all times (back pose disabled)
#define MARIO_DISP_FLAG_FORCE_FRONT_POSE 0x4

// Lock facing direction towards facingTarget
#define MARIO_DISP_FLAG_LOCK_FACING 0x20

// Displays at marioWork->dispCamId rather than CAM_3D
#define MARIO_DISP_FLAG_CAM_ID 0x80

#define MARIO_DISP_FLAG_FLORO_SPROUT 0x800000

// Paper pose on
#define MARIO_DISP_FLAG_PAPER 0x40000000

typedef struct
{
    /*
        General flags
        0x80000000 squashed (regrowing with dottie without space)
        0x40000000 mega star damage (double attack & breaking blocks)
        0x10000000 block motion id change
        0x2000000 bg mode
        0x800000 respawn position locked
        0x8 key off
        0x2 ctrl off
        Others unknown
    */
    u32 flags; ///< [0x0]
    /*
        More general flags, see defines above
    */
    u32 miscFlags; ///< [0x4]
    /*
        Disp flags, see defines above
    */
    u32 dispFlags; ///< [0x8]
    /*
        Trig flags
        0x40000000 blocks clear_hitobj_ride
        0x1000 pose changed
        0x1 motion id changed
    */
    u32 trigFlags; ///< [0xC]
    /*
        Status flags
        0x8000 ghost shroom
        0x4000 pal pills
        0x2000 unused?
        0x1000 coin flower
        0x800 slow flower (including triple xp)
        0x400 speed flower (including triple xp)
        0x200 barrier
        0x100 hp regen
        0x80 electrified
        0x40 double attack
        0x20 halved damage
        0x10 flipped controls
        0x8 de-jumped
        0x4 no skills
        0x2 slow
        0x1 poison
        Others unused
    */
    u32 statusFlags; ///< [0x10]
    /*
        Effect flags
        0x8 slow flower trail
        0x4 speed flower trail
        0x2 stylish trail
        Others unknown
    */
    u8 effectFlags; ///< [0x14]
    u8 unknown_0x15[0x1c - 0x15]; ///< [0x15]
    const char * curPoseName;  ///< [0x1C] current animation name
    const char * paperPoseName; ///< [0x20]
    s16 poseTime;  ///< [0x24] time in current animation
    u8 unknown_0x26[0x28 - 0x26]; ///< [0x26]
    MarioAnimChangeHandler * animChangeHandler; ///< [0x28]
    u16 motionId;  ///< [0x2C] see enum above
    u16 prevMotionId;  ///< [0x2E] see enum above
    u8 unknown_0x30[0x34 - 0x30]; ///< [0x30]
    u8 ctrl; ///< [0x34] freeze the player when > 0 (for cutscenes, talking, etc)
    u8 keyOff; ///< [0x35]
    u8 unknown_0x36[0x38 - 0x36]; ///< [0x36]
    s8 character;  ///< [0x38] see enum above
    u8 unknown_0x39[0x3b - 0x39]; ///< [0x39]
    u8 wallTimer; ///< [0x3B]
    s32 subMotionId;  ///< [0x3C] values vary by motion id
    u8 unknown_0x40[0x44 - 0x40]; ///< [0x40]
    f32 motTime; ///< [0x44]
    f32 invincibilityTimer; ///< [0x48]
    u8 unknown_0x4c[0x50 - 0x4c]; ///< [0x4C]
    f32 airTimer;  ///< [0x50] time in air
    f32 jumpPeakAirTime;  ///< [0x54] value of airTimer when reaching top of jump
    u8 unknown_0x58[0x5c - 0x58]; ///< [0x58]
    Vec3 position; ///< [0x5C]
    u8 unknown_0x68[0x8c - 0x68]; ///< [0x68]
    Vec3 modelTranslation; ///< [0x8C]
    u8 unknown_0x98[0xa4 - 0x98]; ///< [0x98]
    Vec3 pivotPoint; ///< [0xA4]
    Vec3 axisRotation; ///< [0xB0]
    Vec3 scale; ///< [0xBC]
    u8 unknown_0xc8[0xf8 - 0xc8]; ///< [0xC8]
    Vec3 lastJumpStartEndPos; ///< [0xF8] last position before a jump state occurs & upon landing,
                              ///< updates in mot_stay and jump init
    Vec3 lastFallPeakPos; ///< [0x104] last position before beginning to fall
    u8 unknown_0x104[0x120 - 0x110]; ///< [0x110]
    s32 camId; ///< [0x120]
    u8 unknown_0x124[0x128 - 0x124]; ///< [0x124]
    Vec3i framebufferPos; ///< [0x128]
    u8 unknown_0x134[0x148 - 0x134]; ///< [0x134]
    f32 xzSpeed; ///< [0x148] current horizontal speed
    f32 walkSpeed; ///< [0x14C] base walk speed
    f32 dashSpeed; ///< [0x150] base dash speed
    f32 unknown_0x154; ///< [0x154]
    f32 swimSpeed; ///< [0x158] base swim speed
    f32 unknown_0x15C; ///< [0x15C]
    f32 lastGroundSpeed; ///< [0x160] xzSpeed when last on ground
    u8 unknown_0x164[0x168 - 0x164]; ///< [0x164]
    f32 stickLateralMagnitude; ///< [0x168]
    u8 unknown_0x16c[0x174 - 0x16c]; ///< [0x16C]
    f32 directionWorld; ///< [0x174] degrees
    f32 directionView; ///< [0x178] degrees
    u8 unknown_0x17c[0x180 - 0x17c]; ///< [0x17C]
    f32 dispDirectionCurrent; ///< [0x180] rotation of the player's model about y axis, degrees
    f32 dispDirectionTarget; ///< [0x184] dispDirectionCurrent transitions to this target value
    u8 unknown_0x188[0x194 - 0x188]; ///< [0x188]
    f32 hitboxWidth; ///< [0x194]
    f32 hitboxHeight; ///< [0x198]
    f32 baseHitboxWidth; ///< [0x19C]
    f32 baseHitboxHeight; ///< [0x1A0]
    u8 unknown_0x1a4[0x1b4 - 0x1a4]; ///< [0x1A4]
    f32 targetMovingAngle; ///< [0x1B4]
    u8 unknown_0x1b8[0x1bc - 0x1b8]; ///< [0x1B8]
    HitObj * hitObjBalloon; ///< [0x1BC] Wall touching & interactable
    HitObj * hitObjInteract; ///< [0x1C0] Wall touching
    HitObj * hitObjRide; ///< [0x1C4] Floor standing on
    HitObj * hitObjJumpFrom; ///< [0x1C8] Floor last jumped from
    HitObj * hitObjPush; ///< [0x1CC] Wall running into
    HitObj * hitObjWall; ///< [0x1D0] Wall walking into
    HitObj * hitObjHead; ///< [0x1D4] Ceiling being touched
    HitObj * hitObjUnder; ///< [0x1D8] Floor directly under
    HitObj * hitObjShadow; ///< [0x1DC] Floor under where player shadow displays
    HitObj * hitObjHammeredWall; ///< [0x1E0] set for 1 frame and then clears
    HitObj * hitObjLastHammeredWall; ///< [0x1E4] Last hammered wall
    HitObj * hitObjHammeredFloor; ///< [0x1E8] Updates for 1 frame during hammer action on a floor
                                  ///< and then clears, value taken directly from below
    HitObj * hitObjLastHammeredFloor; ///< [0x1EC] Updates only when cudge is used (?)
    HitObj * unused_0x1f0; ///< [0x1F0] Likely an unused hitobj
    HitObj * hitObjWallFront2D; ///< [0x1F4] 2D wall in front of player
    HitObj * hitObjWallBack2D; ///< [0x1F8] 2D wall behind player
    /*
        0 is MOBJ interact
        1 is Bowser fire interact
        Others unknown
    */
    HitObj * hitObjs2[3]; ///< [0x1FC]
    u8 unknown_0x208[0x24c - 0x208]; ///< [0x208]
    /*
        0 is main model
        1 is back model (Mario only)
        5 is paper pose
        7 is slim flip model
        Others unknown
    */
    s32 animPoseIds[8]; ///< [0x24C]
    u8 unknown_0x26c[0x30c - 0x26c]; ///< [0x26C]
    u16 buttonsHeld; ///< [0x30C]
    u16 buttonsPressed; ///< [0x30E]
    u16 buttonsHeldRepeat; ///< [0x310]
    u16 buttonsReleased; ///< [0x312]
    u8 unknown_0x314[0x316 - 0x314]; ///< [0x314]
    u8 pseudoJoystickX; ///< [0x316]
    u8 pseudoJoystickY; ///< [0x317]
    u8 unknown_0x318[0x31c - 0x318]; ///< [0x318]
    /*
        Frames 1/2 has been held
        -1 if not held
        Caps at 100
    */
    s16 held1Time; ///< [0x31E]
    s16 held2Time; ///< [0x320]
    u8 unknown_0x322[0x348 - 0x322]; ///< [0x322]
    s32 sfxIds[4]; ///< [0x348]
    u8 unknown_0x358[0x368 - 0x358]; ///< [0x358]
    /*
        Variables used by many motion ID functions
        None of them have specific data types or use cases
        Known as "MultiVal" in TTYD
    */
    union ///< [0x368]
    {
        u32 motTempU[7];
        s32 motTempS[7];
        f32 motTempF[7];
    };
    u8 unknown_0x384[0x3a4 - 0x384]; ///< [0x384]
    /*
        Info on entity caught with Thoreau
        catchType indicates the type of caught
        0 nothing
        1 NPC
        2 Fairy
        3 MOBJ
    */
    union ///< [0x3A4]
    {
        NPCEntry * npc;
        FairyEntry * fairy;
        MobjEntry * mobj;
    } caught;
    s32 catchType; ///< [0x3A8]
    u8 unknown_0x3ac[0x3c4 - 0x3ac]; ///< [0x3AC]
    f32 unknown_0x3c4; ///< [0x3C4]
    f32 unknown_0x3c8; ///< [0x3C8]
    u8 unknown_0x3cc[0x3d0 - 0x3cc]; ///< [0x3AC]
    f32 xzSpeedFactor; ///< [0x3D0]
    s32 cam3dRelated; ///< [0x3D4]
    Vec3 respawnPosition; ///< [0x3D8]
    u8 unknown_0x3e4[0x3ec - 0x3e4]; ///< [0x3E4]
    HitObj * hitObjRideArray[24]; ///< [0x3EC]
    s32 numHitObjRideArray; ///< [0x44C] number of pointers in the array above
    u8 unknown_0x450[0x694 - 0x450]; ///< [0x450]
    HitObj * hitObjInteractArray[50]; ///< [0x694]
    s32 numHitObjInteractArray; ///< [0x75C] number of pointers in the array above
    u8 unknown_0x760[0x9b8 - 0x760]; ///< [0x760]
    HitObj * hitObjHeadArray[20]; ///< [0x9B8]
    s32 numHitObjHeadArray; ///< [0xA08] number of pointers in the array above
    u8 unknown_0xa0c[0xafc - 0xa0c]; ///< [0xA0C]
    HitObj * hitObjHammerWallArray[16]; ///< [0xAFC]
    HitObj * hitObjHammerWallArray2[16]; ///< [0xB3C]
    s32 numHitObjHammerWallArray; ///< [0xB7C]
    u8 unknown_0xb80[0xcd8 - 0xb80]; ///< [0xB80]
    MarioJumpFallPara jumpFallPara; ///< [0xCD8]
    u8 unknown_0xd0c[0xd58 - 0xd0c]; ///< [0xD0C]
    MarioFairy fairy[10]; ///< [0x5D8]
    MarioFairy * firstFairy; ///< [0xE70]
    MarioFairy * lastFairy; ///< [0xE74]
    u8 unknown_0xe78[0xe80 - 0xe78]; ///< [0xE78]
    MarioStatus statusTbl[32]; ///< [0xE80]
    MarioStatus * firstStatus; ///< [0x1300]
    MarioStatus * lastStatus; ///< [0x1304]
    u8 unknown_0x1308[0x133c - 0x1308]; ///< [0x1308]
    s32 jumpCombo; ///< [0x133C]
    s32 jumpComboScore; ///< [0x1340]
    u8 unknown_0x1344[0x1360 - 0x1344]; ///< [0x1344]
    s32 gravityType; ///< [0x1360] see enum above
    // Unit vectors for each direction under current gravity
    Vec3 gravUnitRight; ///< [0x1364] positive x normally
    Vec3 gravUnitUp; ///< [0x1370] positive y normally
    Vec3 gravUnitForward; ///< [0x137C] positive z normally
    u8 unknown_0x1388[0x1480 - 0x1388]; ///< [0x1388]
    s32 nextCharacter; ///< [0x1480]
    s32 prevPixl; ///< [0x1484]
    s32 curPixl; ///< [0x1488]
    u8 unknown_0x148c[0x1498 - 0x148c]; ///< [0x148C]
    u16 acrobatFlags; ///< [0x1498]
    u8 unknown_0x149a[0x149c - 0x149a]; ///< [0x149A]
    f32 stylishLevel; ///< [0x149C]
    s32 curStylishXp; ///< [0x14A0]
    s32 lastStylishXp; ///< [0x14A4]
    s32 stylishSfxId; ///< [0x14A8]
    s32 stylishCombo; ///< [0x14AC]
    u8 unknown_0x14b0[0x14b4 - 0x14b0]; ///< [0x14B0]
    f32 posLockTimer; ///< [0x14B4] freezes the player in place for the stylish spin animation
    u8 unknown_0x14b8[0x14c0 - 0x14b8]; ///< [0x14B8]
    u32 acrobatJoystickFlags; ///< [0x14C0]
    u8 unknown_0x14c4[0x14dc - 0x14c4]; ///< [0x14C4]
    MarioAcrobatCallback * acrobatCb; ///< [0x14DC]
    s32 acrobatStage; ///< [0x14E0]
    u8 unknown_0x14e4[0x1550 - 0x14e4]; ///< [0x14E4]
    s32 pane; ///< [0x1550] row of the map on z-axis the player is in, -1 if no panes
    MarioPaneBoundary * paneBoundaries; ///< [0x1554] null if no panes
    MarioPaneChangeFunc * paneChangeFunc; ///< [0x1558]
    Vec3 facingTarget; ///< [0x155C]
    u8 unknown_0x1568[0x156c - 0x1568]; ///< [0x1568]
} MarioWork;
SIZE_ASSERT(MarioWork, 0x156c)

DECOMP_STATIC(MarioWork mario_work)

typedef struct
{
    f32 hitboxWidth; ///< [0x0]
    f32 hitboxHeight; ///< [0x4]
    f32 walkSpeed; ///< [0x8]
    f32 dashSpeed; ///< [0xC]
    u8 unknown_0x10[0x14 - 0x10]; ///< [0x10]
} CharacterProperties;
SIZE_ASSERT(CharacterProperties, 0x14)

extern CharacterProperties characterProperties[4]; // index character id

extern const char * marioCharPoseNames[4][2]; // indices are character id, normal/mega

extern const char * marioCharBackPoseNames[4][2];

typedef void(MarioMotFunc)(MarioWork * mp);

typedef struct
{
    MarioMotFunc * mainFunc; ///< [0x0]
    MarioMotFunc * deleteFunc; ///< [0x4]
} MarioMotFuncs;
SIZE_ASSERT(MarioMotFuncs, 0x8)

// used to adjust marioGameSpeedScale for lag
DECOMP_STATIC(s64 mario_mainLastRunTime)

/*
    In normal gameplay, this is 1.0 for every frame
    When lagging, this will increase so the game will try catch up
    Fast & slow flowers also double/half this
*/
DECOMP_STATIC(f32 mario_gameSpeedScale)

UNKNOWN_FUNCTION(func_80121e18)

/*
    Returns marioGameSpeedScale
*/
f32 marioGetGameSpeedScale();

UNKNOWN_FUNCTION(func_80121e58)
UNKNOWN_FUNCTION(func_80121f40)

/*
    Returns a pointer to the MarioWork instance
*/
MarioWork * marioGetPtr();

UNKNOWN_FUNCTION(func_80121f54)
UNKNOWN_FUNCTION(func_8012217c)
UNKNOWN_FUNCTION(func_801222a4)

/*
    Changes the player's model
    0 is normal
    1 is mega
*/
void marioSetAnimGroup(s32 group);

UNKNOWN_FUNCTION(func_8012244c)

/*
    Re-reads the characterProperties for the current character into marioWork
*/
void marioUpdateCharProperties();

/*
    Returns the characterProperties hitboxWidth for the current character
*/
f32 marioGetHitboxWidthRaw();

/*
    Returns the characterProperties hitboxHeight for the current character
*/
f32 marioGetHitboxHeightRaw();

/*
    Returns the characterProperties hitboxHeight for the current character, or 63 for Bowser
*/
f32 marioGetHitboxHeight_BowserSpecial();

/*
    Returns the characterProperties dashSpeed for the current character
*/
f32 marioGetDashSpeedRaw();

/*
    Updates the player on entering a new map
    Handles statuses, animations, position and unflipping from Slim
*/
void marioOnMapChange(f32 spawnX, f32 spawnY, f32 spawnZ);

/*
    Returns whether player movement is enabled based on keyOff
*/
bool marioChkKey();

/*
    Returns whether player movement is enabled based on ctrl
*/
bool marioCtrlOnChk();

/*
    Returns whether player movement is disabled based on ctrl
*/
bool marioCtrlOffChk();

/*
    Returns whether player movement is disabled based on keyOff
*/
bool marioKeyOffChk();

/*
    Disables movement, increasing ctrl by one and returning it
*/
s32 marioCtrlOff();

/*
    Reduces ctrl by one and returns it, enabling movement if it's 0
*/
s32 marioCtrlOn();

/*
    Disables movement, increasing keyOff by one and returning it
    XZ speed is also removed
*/
s32 marioKeyOff();

/*
    Reduces keyOff by one and returns it, enabling movement if it's 0
*/
s32 marioKeyOn();

/*
    Sets up the player to walk in the background of the level
*/
void marioBgModeOn();

/*
    Stops the player walking in the background of the level
*/
void marioBgModeOff();

/*
    Checks if any of the specified conditions in the mask are true
    0x1: marioWork.flags & 0x10000 is on
    0x2: marioWork.flags & 0x20000 is on
    0x4: marioWork.flags & 0x100000 is on
    0x8: motion id is Luigi super jump
*/
bool marioChkSts(u32 mask);

/*
    Removes references to a HitObj from hitObjs1 & hitObjs2
*/
void marioResetHitObj(const char * name);

/*
    Resets marioWork for a new save file
*/
void marioReset();

void marioOfsRotReset();

/*
    Clears sfx ids
*/
void marioSoundInit();

/*
    Asynchronously sets up front & back models for the player
    Returns true if finished
*/
bool marioPoseInit();

/*
    Initialises marioWork
*/
void marioInit();

/*
    Re-initialises marioWork on map unload
*/
void marioReInit();

UNKNOWN_FUNCTION(func_80123f0c)

/*
    Updates respawn position if in a safe location to respawn
*/
void marioUpdateRespawnPos();

UNKNOWN_FUNCTION(func_80124374)

/*
    Updates the player
*/
void marioMain();

UNKNOWN_FUNCTION(func_80125854)
UNKNOWN_FUNCTION(func_80125998)
UNKNOWN_FUNCTION(func_80126034)
UNKNOWN_FUNCTION(func_801265a0)
UNKNOWN_FUNCTION(func_80126618)
UNKNOWN_FUNCTION(func_8012662c)
UNKNOWN_FUNCTION(func_80126688)

/*
    Sets the player's current animation
*/
void marioChgPose(const char * name);
void marioChgPoseTime(const char * name, s16 time);

void marioChgPaper(const char * name);
void marioChgPaper2(const char * name);
void marioSetPaperAnimeLocalTime(s16 time);
void marioPaperOn(const char * name);
void marioPaperOff();
void marioPaperLightOn();
void marioPaperLightOff();

/*
    Returns whether the player's current animation has finished
*/
bool marioIsAnimFinished();

UNKNOWN_FUNCTION(func_80126c98)
UNKNOWN_FUNCTION(func_80126cfc)

/*
    Returns screen coordinates for a point in the 3d world
*/
void marioGetScreenPos(Vec3 * worldPos, f32 * xOut, f32 * yOut, f32 * zOut);

/*
    Returns whether the given screen coordinates are on screen
*/
bool marioChkInScreen(s32 x, s32 y);

/*
    Returns 0.8 for bg mode, 2.0 otherwise
*/
f32 marioGetScale();

UNKNOWN_FUNCTION(func_80126e1c)
UNKNOWN_FUNCTION(func_80126e6c)

/*
    Updates the direction the player is facing
*/
void marioMakeDispDir();

UNKNOWN_FUNCTION(func_801275dc)

/*
    Prepares for rendering the player
*/
void marioPreDisp();

UNKNOWN_FUNCTION(func_80127f5c)
UNKNOWN_FUNCTION(func_801280f8)

/*
    Enables/disables effect flags
*/
void marioEffectFlagOn(u8 mask);
void marioEffectFlagOff(u8 mask);

UNKNOWN_FUNCTION(func_80128378)
UNKNOWN_FUNCTION(func_801289bc)
UNKNOWN_FUNCTION(func_80128d1c)

/*
    Renders the player
*/
void marioDisp();

UNKNOWN_FUNCTION(func_80128f2c)
void marioDrawAfterimg(Vec3 * pos, Mtx34 mtx, u8 alpha);
UNKNOWN_FUNCTION(func_801291f8)

/*
    Converts a front/rear animation name to its rear/front equivalent
*/
DECOMP_STATIC(const char * mario_toRearPose(const char * name))
DECOMP_STATIC(const char * mario_toFrontPose(const char * name))

UNKNOWN_FUNCTION(func_801299f8)
void func_80129d8c();
s32 func_80129db8();
UNKNOWN_FUNCTION(func_80129ddc)
UNKNOWN_FUNCTION(func_80129dfc)
UNKNOWN_FUNCTION(func_8012a064)
UNKNOWN_FUNCTION(func_8012a168)
UNKNOWN_FUNCTION(func_8012a354)

/*
    Calculates the damage the player will do to an enemy
*/
s32 marioCalcDamageToEnemy(s32 damageType, s32 tribeId);

/*
    Plays a random damage sound effect at the player's position
*/
void marioPlayDamageSfx();

/*
    Handles an enemy attack
    Flags:
        0x4 don't display damage number
        0x100 inflict No Jump status
        0x200 inflict Slow status
        0x400 inflict No Skills status
        0x800 inflict Flipped Controls status
        0x1000 play Nastasia attack effect
        0x2000 freeze
        0x4000 sleep
        0x10000 inflict Poison status
        0x1, 0x10, 0x8000 unknown
*/
void marioTakeDamage(Vec3 * position, u32 flags, s32 damage);

/*
    Updates the entity being held with Thoreau
*/
void marioUpdateCatch();

/*
    Calculates the position for the entity being held with Thoreau
*/
void marioCalcCatchPos(Vec3 * posOut);

/*
    Drops the entity being held with Thoreau
*/
void marioDropCatch();

void marioSetInvincibility(f32 frames, s32 flags);

UNKNOWN_FUNCTION(func_8012b018)

/*
    Returns whether the player is in 3d
*/
bool marioCheck3d();

u32 marioCheckIfCanTakeDamage();

UNKNOWN_FUNCTION(func_8012b218)
UNKNOWN_FUNCTION(func_8012b2c4)
UNKNOWN_FUNCTION(func_8012b370)
UNKNOWN_FUNCTION(func_8012b39c)
UNKNOWN_FUNCTION(func_8012b498)
UNKNOWN_FUNCTION(func_8012b4ac)
UNKNOWN_FUNCTION(func_8012b4f8)

/*
    Sets the player's gravity direction, see enum above
*/
void marioSetGravity(s32 dir);

/*
    Returns the player's gravity direction, see enum above
*/
s32 marioGetGravity();

/*
    Returns a downward unit vector for the current gravity
*/
void marioGetGravUnitDown(Vec3 * dest);

/*
    Changes the direction of a vector based on current gravity
*/
void marioApplyGravity(Vec3 * in, Vec3 * out);

/*
    Calculates the dot product of a vector with each direction's unit vector
*/
void marioGravityDotProduct(Vec3 * in, Vec3 * out);

UNKNOWN_FUNCTION(func_8012b7f8)
UNKNOWN_FUNCTION(func_8012ba68)
UNKNOWN_FUNCTION(func_8012bb80)

/*
    Changes the active pane boundaries and updates which pane the player is in
*/
void marioSetPaneBoundaries(MarioPaneBoundary * boundaries);

/*
    Calculates the pane of a vector position
    -1 if no panes are defined or the position doesn't fall within any pane
*/
s32 marioGetPaneForPos(Vec3 * pos);

/*
    Scales the player when they're unable to regrow fully when cancelling Dottie
*/
void marioHandleSquash();

UNKNOWN_FUNCTION(func_8012c0f8)
UNKNOWN_FUNCTION(func_8012c188)
UNKNOWN_FUNCTION(func_8012c218)
UNKNOWN_FUNCTION(func_8012c948)
UNKNOWN_FUNCTION(func_8012ca58)
UNKNOWN_FUNCTION(func_8012caec)
UNKNOWN_FUNCTION(func_8012cb00)
UNKNOWN_FUNCTION(func_8012cb6c)
UNKNOWN_FUNCTION(func_8012cbcc)
UNKNOWN_FUNCTION(func_8012cc38)
UNKNOWN_FUNCTION(func_8012cc98)
UNKNOWN_FUNCTION(func_8012cd9c)
UNKNOWN_FUNCTION(func_8012ce4c)
UNKNOWN_FUNCTION(func_8012cea8)
UNKNOWN_FUNCTION(func_8012cf20)
UNKNOWN_FUNCTION(func_8012cf44)

/*
    Forces respawn position
*/
void marioLockRespawnPos(Vec3 * pos, Unk);

/*
    Re-enables automatic respawn position calculation
*/
void marioUnlockRespawnPos();

/*
    Forces the player model to face towards a point
*/
void marioLockFacingDir(Vec3 * target);

/*
    Re-enables free facing direction for the player model
*/
void marioUnlockFacing();

UNKNOWN_FUNCTION(func_8012d230)
UNKNOWN_FUNCTION(func_8012d494)

/*
    Spawns/removes Squirps following the player
*/
void marioAddTamara();
void marioRemoveTamara();

UNKNOWN_FUNCTION(func_8012d8b4)

/*
    Spawns/removes Luvbi following the player
*/
void marioAddAngeko();
void marioRemoveAngeko();

UNKNOWN_FUNCTION(func_8012d98c)
UNKNOWN_FUNCTION(func_8012d9fc)
bool func_8012dab0();

CPP_WRAPPER_END()