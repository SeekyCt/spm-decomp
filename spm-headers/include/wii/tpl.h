/*
    Revolution SDK TPL format
    Documentation used from http://wiki.tockdom.com/wiki/TPL_(File_Format)
*/

#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/os.h>

CPP_WRAPPER(wii::tpl)

USING(wii::gx::GXTexObj)

// Unions are offsets in files and pointers after loading

enum ImageFormat
{
    IMG_FMT_I4     = 0,  ///< [0x0]
    IMG_FMT_I8     = 1,  ///< [0x1]
    IMG_FMT_IA4    = 2,  ///< [0x2]
    IMG_FMT_IA8    = 3,  ///< [0x3]
    IMG_FMT_RGB565 = 4,  ///< [0x4]
    IMG_FMT_RGB5A3 = 5,  ///< [0x5]
    IMG_FMT_RGBA32 = 6,  ///< [0x6]
    IMG_FMT_7      = 7,  ///< [0x7]
    IMG_FMT_C4     = 8,  ///< [0x8]
    IMG_FMT_C8     = 9,  ///< [0x9]
    IMG_FMT_C14X2  = 10, ///< [0xA]
    IMG_FMT_11     = 11, ///< [0xB]
    IMG_FMT_12     = 12, ///< [0xC]
    IMG_FMT_13     = 13, ///< [0xD]
    IMG_FMT_CMPR   = 14  ///< [0xE]
};

typedef struct
{
    u16 height;
    u16 width;
    u32 format;
    union
    {
        u32 dataOffset;
        void * data;
    };
    u32 wrapS;
    u32 wrapT;
    u32 minFilter;
    u32 magFilter;
    f32 LODBias;
    bool edgeLODEnable;
    u8 minLOD;
    u8 maxLOD;
    bool unpacked;
} ImageHeader;
SIZE_ASSERT(ImageHeader, 0x24)

typedef struct
{
    u16 entryCount;
    bool unpacked;
    u32 format;
    union
    {
        u32 dataOffset;
        void * data;
    };
} PaletteHeader;
SIZE_ASSERT(PaletteHeader, 0xc)

typedef struct
{
    union
    {
        u32 imageOffset;
        ImageHeader * image;
    };
    union
    {
        u32 paletteOffset;
        PaletteHeader * palette;
    };
} ImageTableEntry;
SIZE_ASSERT(ImageTableEntry, 0x8)

typedef struct
{
    u32 version; // 0x20af30
    u32 imageCount;
    union
    {
        u32 imageTableOffset;
        ImageTableEntry * imageTable;
    };
} TPLHeader;
SIZE_ASSERT(TPLHeader, 0xc)

// offset will be a pointer to the table if unpacked
#define IS_TPL_PACKED(tpl) (tpl->imageTableOffset < (u32) tpl)

#define VALIDATE_TPL_VERSION(line, palette) \
    if (palette->version != 0x20af30) \
    { \
        OSPanic(__FILE__, line, "invalid version number for texture palette"); \
    }

/*
    Takes a TPL file and converts all offsets in it to pointers
*/
void TPLBind(TPLHeader * palette);

ImageTableEntry * TPLGet(TPLHeader * palette, u32 id);
void TPLGetGXTexObjFromPalette(TPLHeader * palette, GXTexObj * dest, u32 id);

CPP_WRAPPER_END()
