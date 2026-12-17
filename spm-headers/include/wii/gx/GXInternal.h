#pragma once

#include <common.h>
#include <wii/gx/GXTypes.h>

CPP_WRAPPER(wii::gx)

/**
 * GX internal structures.
 *
 * Wouldn't be necessary if the public ones didn't include padding; but they do,
 * so there has to be different structure definitions.
 */

/**
 * Declare a public structure from the corresponding internal structure.
 * (Implementation size is included to require that such a structure already
 * exists.)
 */
#define GX_PUBLIC_STRUCT_DECL(name, size)                                      \
    typedef struct _##name {                                                   \
        u32 dummy[((size) - sizeof(name##Impl) + sizeof(name##Impl)) /         \
                  sizeof(u32)];                                                \
    } name

typedef struct _GXFifoObjImpl
{
    void * base; ///< [+0x0]
    void * end; ///< [+0x4]
    u32 size; ///< [+0x8]
    void * hiWatermark; ///< [+0xC]
    void * loWatermark; ///< [+0x10]
    void * readPtr; ///< [+0x14]
    void * writePtr; ///< [+0x18]
    u32 count; ///< [+0x1C]
    u8 wrap; ///< [+0x20]
} GXFifoObjImpl;

typedef struct _GXLightObjImpl
{
    char UNK_0x0[0xC];
    GXColor color; ///< [+0xC]
    f32 aa; ///< [+0x10]
    f32 ab; ///< [+0x14]
    f32 ac; ///< [+0x18]
    f32 ka; ///< [+0x1C]
    f32 kb; ///< [+0x20]
    f32 kc; ///< [+0x24]
    f32 posX; ///< [+0x28]
    f32 posY; ///< [+0x2C]
    f32 posZ; ///< [+0x30]
    f32 dirX; ///< [+0x34]
    f32 dirY; ///< [+0x38]
    f32 dirZ; ///< [+0x3C]
} GXLightObjImpl;

typedef struct _GXTexObjImpl
{
    u8 todo;
} GXTexObjImpl;

typedef struct _GXTlutObjImpl
{
    u8 todo;
} GXTlutObjImpl;

typedef struct _GXTexRegionImpl
{
    u8 todo;
} GXTexRegionImpl;

typedef struct _GXTlutRegionImpl
{
    u8 todo;
} GXTlutRegionImpl;

CPP_WRAPPER_END()
