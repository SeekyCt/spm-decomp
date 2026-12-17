/*
    mapdrv handles the rendering & collision of the main map model
*/

#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mtx.h>
#include <wii/tpl.h>

CPP_WRAPPER(spm::hitdrv)

struct _HitObj;

CPP_WRAPPER_END()

CPP_WRAPPER(spm::mapdrv)

USING(spm::hitdrv::_HitObj)
USING(wii::gx::GXColor)
USING(wii::mtx::Mtx34)
USING(wii::mtx::Vec3)
USING(wii::tpl::TPLHeader)

extern BOOL __mapdrv_make_dl;

typedef struct
{
    u8 unknown_0x0; ///< [0x0]
    u8 cullMode; ///< [0x1]
    u8 flags; ///< [0x2]
    u8 unknown_0x3; ///< [0x3]
    u32 lightMask; ///< [0x4]
    u32 attr; ///< [0x8]
    u8 unknown_0xc[0x10 - 0xc]; ///< [0xC]
} MapFileJointDrawMode;
SIZE_ASSERT(MapFileJointDrawMode, 0x10)

typedef struct
{
    Unk * material; ///< [0x0]
    Unk * mesh; ///< [0x4]
} MapFileJointPart;
SIZE_ASSERT(MapFileJointPart, 0x8)

typedef struct _MapFileJoint
{
    const char * name; ///< [0x0]
    const char * type; ///< [0x4]
    struct _MapFileJoint * parent; ///< [0x8]
    struct _MapFileJoint * firstChild; ///< [0xC]
    struct _MapFileJoint * nextSibling; ///< [0x10]
    struct _MapFileJoint * prevSibling; ///< [0x14]
    Vec3 scale; ///< [0x18]
    Vec3 rotation; ///< [0x24]
    Vec3 translation; ///< [0x30]
    Vec3 bboxMin; ///< [0x3C]
    Vec3 bboxMax; ///< [0x48]
    u8 unknown_0x54[0x58 - 0x54]; ///< [0x54]
    MapFileJointDrawMode * drawMode; ///< [0x58]
    s32 partTableCount; ///< [0x5C]
    MapFileJointPart partTable[1]; ///< [0x60] Actually a VLA, length is partTableCount
} MapFileJoint;
SIZE_ASSERT(MapFileJoint, 0x68)

typedef struct
{
    u8 unknown_0x0[0x4 - 0x0]; ///< [0x0]
    s32 type; ///< [0x4]
    f32 startZ; ///< [0x8]
    f32 endZ; ///< [0xC]
    GXColor colour; ///< [0x10]
} MapFileFog;
SIZE_ASSERT(MapFileFog, 0x14)

typedef struct
{
    u32 fileSize; ///< [0x0]
    u32 mainDataSize; ///< [0x4]
    u32 relTableCount; ///< [0x8]
    u32 chunkTableCount; ///< [0xC]
    u8 unknown_0x10[0x20 - 0x10]; ///< [0x10]
} MapFileHeader;
SIZE_ASSERT(MapFileHeader, 0x20)

typedef struct
{
    u32 offset;  ///< [0x0] into main data
    u32 nameOffset;  ///< [0x4] into string table
} MapFileChunk;
SIZE_ASSERT(MapFileChunk, 0x8)

typedef struct
{
    MapFileHeader fileHeader; ///< [0x0]
    void * mainData; ///< [0x20]
    Unk * relTable; ///< [0x24]
    MapFileChunk * chunkTable; ///< [0x28]
    u8 unknown_0x2c[0x30 - 0x2c]; ///< [0x2C]
    const char * stringTable; ///< [0x30]
    u8 unknown_0x34[0x3c - 0x34]; ///< [0x34]
    u32 flags; ///< [0x3C]
    void * rawFile; ///< [0x40]
} MapFileContext;
SIZE_ASSERT(MapFileContext, 0x44)

typedef struct
{
    const char * name; ///< [0x0]
    const char * type; ///< [0x4]
    Vec3 position; ///< [0x8]
    Vec3 rotation; ///< [0x14]
    Vec3 scale; ///< [0x20]
    GXColor colour; ///< [0x2C]
    f32 spotAngle; ///< [0x30]
    f32 angleAttenuation; ///< [0x34]
    s32 distanceAttenuationType; ///< [0x38]
    u32 flags; ///< [0x3C]
    s32 version; ///< [0x40]
} MapFileLightEntry;
SIZE_ASSERT(MapFileLightEntry, 0x44)

typedef struct
{
    s32 count; ///< [0x0]
    MapFileLightEntry * entries[1];  ///< [0x4] array of length count
} MapFileLightTable;
OFFSET_ASSERT(MapFileLightTable, entries, 0x4)

typedef struct
{
    const char * meshName; ///< [0x0]
    Vec3 translation; ///< [0x4]
    Vec3 rotation; ///< [0x10]
    Vec3 scale; ///< [0x1C]
    u8 unknown_0x28[0x58 - 0x28]; ///< [0x28]
    s32 frameCount; ///< [0x58]
} MapFileMeshTrack;
SIZE_ASSERT(MapFileMeshTrack, 0x5c)

typedef struct
{
    s32 count; ///< [0x0]
    MapFileMeshTrack * tracks;  ///< [0x4] array of length count
} MapFileMeshTracks;
SIZE_ASSERT(MapFileMeshTracks, 0x8)

typedef struct
{
    const char * name; ///< [0x0]
    u8 unknown_0x4[0x8 - 0x4]; ///< [0x4]
    f32 duration; ///< [0x8]
    MapFileMeshTracks * meshTracks; ///< [0xC]
    Unk * materialTrack; ///< [0x10]
    u8 unknown_0x14[0x20 - 0x14]; ///< [0x14]
} MapFileAnimData;
SIZE_ASSERT(MapFileAnimData, 0x20)

#define MAPOBJ_FLAG0_HIDE 1

typedef struct _MapObj
{
    u32 flag0; ///< [0x0]
    u32 flag4; ///< [0x4]
    u8 blendMode; ///< [0x8]
    u8 unknown_0x9[0xc - 0x9]; ///< [0x9]
    MapFileJoint * joint; ///< [0xC]
    GXColor colour; ///< [0x10]
    u8 unknown_0x14[0x1c - 0x14]; ///< [0x14]
    Vec3 translation; ///< [0x1C]
    Mtx34 modelWorldMtx; ///< [0x28]
    u8 unknown_0x58[0xb8 - 0x58]; ///< [0x58]
    Mtx34 runtimeWorldMtx; ///< [0xB8]
    s16 offscreenId; ///< [0xE8]
    s16 mapEntryId; ///< [0xEA]
    struct _MapObj * parent; ///< [0xEC]
    struct _MapObj * firstChild; ///< [0xF0]
    struct _MapObj * nextSibling; ///< [0xF4]
    u16 gxBboxLeft; ///< [0xF8]
    u16 gxBboxTop; ///< [0xFA]
    u16 gxBboxRight; ///< [0xFC]
    u16 gxBboxBottom; ///< [0xFE]
    void * dl_buf[8];  ///< [0x100] display list pointers
    u32 dl_size[8];  ///< [0x120] display list sizes
    u8 unknown_0x140[0x144 - 0x140]; ///< [0x140]
} MapObj;
SIZE_ASSERT(MapObj, 0x144)

typedef struct
{
    u16 flags; ///< [0x0]
    u8 unknown_0x2[0x10 - 0x2]; ///< [0x2]
    f32 timePlayed; ///< [0x10]
    f32 playRate; ///< [0x14]
    MapFileAnimData * fileData; ///< [0x18]
    u8 unknown_0x1c[0x28 - 0x1c]; ///< [0x1C]
} MapAnimObj;
SIZE_ASSERT(MapAnimObj, 0x28)

typedef void(MapEntryUnloadCb)();

// Internally referred to as a "kind"
typedef struct
{
    s32 mapCount;  ///< [0x0] active MapEntry count (always 1?)
    u16 flags; ///< [0x4]
    char name[16]; ///< [0x6]
    GXColor colour; ///< [0x16]
    GXColor blend1; ///< [0x1A]
    GXColor blend2; ///< [0x1E]
    u8 unknown_0x22[0x24 - 0x22]; ///< [0x22]
    MapFileFog fogDefs[2]; ///< [0x24]
    s32 loadStage;  ///< [0x4C] used for mapLoad
    MapFileContext mapDatContext; ///< [0x50]
    void * mapDat; ///< [0x94]
    u32 mapDatSize; ///< [0x98]
    TPLHeader * tpl; ///< [0x9C]
    u32 tplSize; ///< [0xA0]
    Unk * textureTable; ///< [0xA4]
    MapFileLightTable * lightTable; ///< [0xA8]
    MapFileFog * fogData; ///< [0xAC]
    Unk * materialNameTable; ///< [0xB0]
    Unk * vcdTable; ///< [0xB4]
    MapObj * rootMapObj; ///< [0xB8]
    struct _HitObj * rootHitObj; ///< [0xBC]
    Vec3 bboxCorners[2][8]; ///< [0xC0]
    s32 mapObjCount; ///< [0x180]
    MapObj * mapObjs; ///< [0x184]
    s32 hitObjCount; ///< [0x188]
    struct _HitObj * hitObjs; ///< [0x18C]
    s32 animCount; ///< [0x190]
    MapAnimObj * animData; ///< [0x194]
    u32 dl_size;  ///< [0x198] display list size
    void * dl_buf;  ///< [0x19C] display list buffer
    MapEntryUnloadCb * unloadCb; ///< [0x1A0]
} MapEntry;
SIZE_ASSERT(MapEntry, 0x1a4)

typedef struct
{
    MapEntry entries[2];  ///< [0x0] being an array is a TTYD leftover
    u8 unknown_0x348[0x34c - 0x348]; ///< [0x348]
} MapWorkGroup;
SIZE_ASSERT(MapWorkGroup, 0x34c)

typedef struct
{
    MapWorkGroup groups[2]; ///< [0x0]
    s32 activeGroup; ///< [0x698]
    u8 unknown_0x69c[0x6a0 - 0x69c]; ///< [0x69C]
    s32 dispOff; ///< [0x6A0]
    u8 unknown_0x6a4[0x6a8 - 0x6a4]; ///< [0x6A4]
    GXColor paperAmbColor; ///< [0x6A8]
} MapWork;
SIZE_ASSERT(MapWork, 0x6ac)

DECOMP_STATIC(MapWork mapdrv_work)
DECOMP_STATIC(MapWork * mapdrv_wp)

/*
    Records when a MapObj/HitObj isn't found
    Types:
        0 - MapObj
        1 - HitObj
*/
void mapErrorEntry(s32 type, const char * elementName);

UNKNOWN_FUNCTION(func_8007ecc4)
UNKNOWN_FUNCTION(func_8007ee24)
UNKNOWN_FUNCTION(func_8007eff0)

/*
    Hides/unhides the map
*/
void mapDispOff();
void mapDispOn();

/*
    Returns the pointer to the active group in mapWork
*/
MapWorkGroup * mapGetWork();

/*
    Counts the children of a MapFileJoint and the joint itself
*/
void mapGetJointsSub(MapFileJoint * joint, s32 countOut);
void mapGetJoints(MapFileJoint * joint);

/*
    Returns the bounding box of all MapObjs in the specified map entry
*/
void mapGetBoundingBox(s32 entryId, Vec3 * minOut, Vec3 * maxOut);

/*
    Clears work and sets entry bounding boxes to (-)1000.0
*/
void mapInit();

/*
    Clears entries
*/
void mapReset();

/*
    Initialises textures for a MapObj
*/
void mapBuildTexture(MapObj * mapObj, TPLHeader * tpl, Unk * textureTable);

/*
    Creates a MapObj from a MapFileJoint
*/
MapObj * _mapEnt(MapFileJoint * joint, MapObj * parent, Mtx34 mtx, s32 mapEntryId);

/*
    Creates MapObjs for a joint and its children
*/
MapObj * mapEntrySub(MapFileJoint * joint, MapObj * parent, Mtx34 mtx, bool isRoot, s32 mapEntryId);

/*
    Creates the display list for a map entry
*/
DECOMP_STATIC(void mapdrv_makeDisplayList(s32 mapEntryId))

UNKNOWN_FUNCTION(func_800808f0)

/*
    Gets a MapAnimObj by name
*/
MapAnimObj * mapSearchAnimObj(const char * animName);

/*
    Checks the progress of an animation
*/
void mapCheckAnimation(const char * animName, s32 * finishedOut, f32 * timeRemainingOut);

/*
    Plays an animation which will only progress on the specified system level or lower
*/
void mapPlayAnimationLv(const char * animName, Unk param_2, s32 level);

/*
    Creates the MapAnimObjs for a map entry
*/
void mapEntryAnimation(s32 mapEntryId);

/*
    Ends/pauses/restarts an animation
*/
void mapDeleteAnimation(const char * animName);
void mapPauseAnimation(const char * animName);
void mapReStartAnimation(const char * animName);

/*
    Pauses/restarts all animations
*/
void mapPauseAnimationAll();
void mapReStartAnimationAll();

/*
    Sets the speed of an animation
*/
void mapSetPlayRate(const char * animName, f32 playRate);

/*
    Jumps to a fraction of the way through an animation
*/
void mapSetPlayProgress(const char * animName, f32 playProgress);

/*
    Returns the length of an animation
*/
f32 mapGetPlayDuration(const char * animName);

/*
    Clears the current map, hit, env and light entries
*/
void mapUnload();

/*
    Loads a new map
*/
int mapLoad(const char * name);

UNKNOWN_FUNCTION(func_80083aa4)

void mapCalcAnimMatrix(Mtx34 dest, Mtx34 parentMtx, MapAnimObj * obj, MapFileMeshTrack * track);

UNKNOWN_FUNCTION(func_80083eb4)
UNKNOWN_FUNCTION(func_80084098)
UNKNOWN_FUNCTION(func_80084274)

void mapReCalcMatrix(MapObj * mapObj, Mtx34 dest, bool includeRoot);

/*
    Updates map visuals and collision
*/
void mapMain();

/*
    Renders a MapObj (and its children)
*/
void _mapDispMapObj(s8 cameraId, MapObj * obj);
void _mapDispMapGrp(s8 cameraId, MapObj * obj);
void mapDispMapObj(s8 cameraId, void * param);
void mapDispMapGrp(s8 cameraId, void * param);

/*
    Renders an offscreen MapObj (and its children)
*/
void mapDispMapObj_off(s8 cameraId, void * param);
void mapDispMapGrp_off(s8 cameraId, void * param);

/*
    Renders a MapObj without a material (and its children)
*/
void _mapDispMapObj_NoMaterial(s8 cameraId, MapObj * obj);
void _mapDispMapGrp_NoMaterial(s8 cameraId, MapObj * obj);

/*
    Updates the GX bounding box of a MapObj (and its children)
*/
void mapDispMapObj_bbox(s8 cameraId, void * param);
void mapDispMapGrp_bbox(s8 cameraId, void * param);

/*
    Prepares for & schedules rendering the map
*/
void mapDisp();

void mapSetLight(MapObj *, Unk);
UNKNOWN_FUNCTION(mapSetMaterialTev)
UNKNOWN_FUNCTION(mapSetMaterialLastStageBlend)
UNKNOWN_FUNCTION(mapSetMaterialFog)
UNKNOWN_FUNCTION(mapSetMaterialFogMapObj)
UNKNOWN_FUNCTION(mapSetTextureMatrix)
UNKNOWN_FUNCTION(mapSetMaterial)
void mapSetPaperAmbColor(GXColor colour);
UNKNOWN_FUNCTION(mapResetPaperAmbColor)
UNKNOWN_FUNCTION(mapSetMaterialLight)
UNKNOWN_FUNCTION(mapSetPolygon)
UNKNOWN_FUNCTION(mapSetPolygonVtxDesc)

UNKNOWN_FUNCTION(func_8008b4c8)

MapFileJoint * mapSearchDmdJointSub(MapFileJoint * joint, const char * name);
UNKNOWN_FUNCTION(mapSearchDmdJointSub2)
Unk * mapSearchDmdMaterial(const char * name);

/*
    Gets a MapObj by name
*/
MapObj * mapGetMapObj(const char * name);

/*
    Turns on/off flag0 flags for a MapObj (and its children)
    allowSubName matches MapObjs with the string anywhere in their name (strstr instead of strcmp)
*/
void mapObjFlagOn(bool allowSubName, const char * name, u32 mask);
void mapObjFlagOff(bool allowSubName, const char * name, u32 mask);
void mapFlgOn(MapObj * obj, u32 mask, bool allowSiblings);
void mapFlgOff(MapObj * obj, u32 mask, bool allowSiblings);
void mapGrpFlagOn(bool allowSubName, const char * name, u32 mask);
void mapGrpFlagOff(bool allowSubName, const char * name, u32 mask);

/*
    Turns on/off flag4 flags for a MapObj (and its children)
    allowSubName matches MapObjs with the string anywhere in their name (strstr instead of strcmp)
*/
void mapObjFlag4On(bool allowSubName, const char * name, u32 mask);
void mapObjFlag4Off(bool allowSubName, const char * name, u32 mask);
void mapFlg4On(MapObj * obj, u32 mask, bool allowSiblings);
void mapFlg4Off(MapObj * obj, u32 mask, bool allowSiblings);
void mapGrpFlag4On(bool allowSubName, const char * name, u32 mask);
void mapGrpFlag4Off(bool allowSubName, const char * name, u32 mask);

/*
    Sets the offscreen id of a MapObj (and its children)
*/
void _setOffScrnId(MapObj * obj, s16 ofsId, bool allowSiblings);
void mapObjSetOffscreen(const char * objName, const char * ofsName);
void mapGrpSetOffscreen(const char * objName, const char * ofsName);

/*
    Removes the offscreen id of a MapObj (and its children), checking the name is correct
*/
void mapObjClearOffScreen(const char * objName, const char * ofsName);
void mapGrpClearOffScreen(const char * objName, const char * ofsName);

void func_8008f2a4(const char *);
void func_8008f324(const char *);

/*
    Rotates a MapObj in degrees
*/
void mapObjRotate(const char * objName, f32 x, f32 y, f32 z);

/*
    Moves a MapObj by the specified amount in each direction
*/
void mapObjTranslate(const char * objName, f32 x, f32 y, f32 z);

/*
    Scales a MapObj by the specified amount in each direction
*/
void mapObjScale(const char * objName, f32 x, f32 y, f32 z);

/*
    Gets the centre of a MapObj and its children
*/
void mapObjGetPosSub(MapObj * obj, Vec3 * posOut, s32 * countOut, bool allowSiblings);
void mapObjGetPos(const char * name, Vec3 * posOut);

UNKNOWN_FUNCTION(func_800900cc)
UNKNOWN_FUNCTION(func_80090270)

/*
    Sets the fog parameters for a map group
*/
void mapSetFog(s32 groupId, s32 type, GXColor colour, f32 startZ, s32 endZ);

/*
    Enables/disables fog
*/
void mapFogOn();
void mapFogOff();

/*
    Sets/gets a blend colour of the active group's first map entry
*/
void mapSetBlend(GXColor colour);
void mapSetBlend2(GXColor colour);
void mapGetBlend(GXColor * colour);
void mapGetBlend2(GXColor * colour);

/*
    Ddisables a blend colour of the active group's first map entry
*/
void mapBlendOff();
void mapBlendOff2();

/*
    Sets the colour of the active group's first map entry
*/
void mapSetColor(GXColor colour);

/*
    Sets the colour of a MapObj (and its children)
*/
void mapObjSetColor(const char * name, GXColor colour);
DECOMP_STATIC(void mapdrv_setColor(MapObj * obj, GXColor colour, bool allowSiblings))
void mapGrpSetColor(const char * name, GXColor colour);

UNKNOWN_FUNCTION(spline_maketable)
UNKNOWN_FUNCTION(spline_getvalue)

/*
    Applies relocations to a map.dat file and generates its context
    Returns 0 if successful, -1 if error
*/
s32 Locate(MapFileContext * outCtx, void * mapDat, u32 mapDatSize);

UNKNOWN_FUNCTION(mapTextXLU)

CPP_WRAPPER_END()
