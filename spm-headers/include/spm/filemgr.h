/*
    Functions to access files on the game's disc
*/

#pragma once

#include <common.h>
#include <spm/dvdmgr.h>
#include <wii/tpl.h>

CPP_WRAPPER(spm::memory)

struct _SmartAllocation;

CPP_WRAPPER_END()

CPP_WRAPPER(spm::filemgr)

USING(spm::dvdmgr::DVDEntry)
USING(spm::memory::_SmartAllocation)
USING(wii::dvd::DVDFileInfo)
USING(wii::tpl::TPLHeader)

#define FILE_ENTRY_MAX 1024

enum FileType
{
    FILETYPE_GENERIC  = 0,  ///< [0x0] No relocations
    FILETYPE_1        = 1,  ///< [0x1]
    FILETYPE_2        = 2,  ///< [0x2]
    FILETYPE_3        = 3,  ///< [0x3]
    FILETYPE_TPL      = 4,  ///< [0x4] not used for bg tpls?
    FILETYPE_ANIMPOSE = 5,  ///< [0x5] a/%s (no dash)
    FILETYPE_6        = 6,  ///< [0x6]
    FILETYPE_7        = 7,  ///< [0x7]
    FILETYPE_8        = 8,  ///< [0x8]
    FILETYPE_9        = 9,  ///< [0x9]
    FILETYPE_10       = 10, ///< [0xA]
    FILETYPE_EFFDAT   = 11, ///< [0xB] eff/%s/%s.dat, eff/%seffdata.dat
    FILETYPE_12       = 12  ///< [0xC]
};

enum FileState
{
    FILE_EMPTY           = 0, ///< [0x0]
    FILE_ALLOC_CALLED    = 1, ///< [0x1]
    FILE_WAITING_GARBAGE = 2, ///< [0x2]
    FILE_ASYNC_CALLED    = 3  ///< [0x3]
};

struct _FileEntry;
typedef void(FilemgrCallback)(struct _FileEntry * entry);

typedef struct _FileEntry
{
    u8 state; ///< [0x0]
    s8 fileType; ///< [0x1]
    s16 touchCnt; ///< [0x2]
    u8 unknown_0x4[0x20 - 0x4]; ///< [0x4]
    char path[64];  ///< [0x20] size is uncertain
    u8 unknown_0x60[0xa0 - 0x60]; ///< [0x60]
    u32 length; ///< [0xA0]
    struct _SmartAllocation * sp;  ///< [0xA4] smart pointer to file data
    struct _FileEntry * next;  ///< [0xA8] next entry in free or allocated list
    FilemgrCallback * readDoneCb; ///< [0xAC]
    DVDEntry * dvdEntry; ///< [0xB0]
} FileEntry;
SIZE_ASSERT(FileEntry, 0xb4)

typedef struct
{
    FileEntry * entries;  ///< [0x0] array of 1024 (FILE_ENTRY_MAX)
    FileEntry * allocatedStart;  ///< [0x4] first item in the allocated linked list
    FileEntry * allocatedEnd;  ///< [0x8] last item in the allocated linked list
    FileEntry * freeStart;  ///< [0xC] first item in the free linked list
    FileEntry * freeEnd;  ///< [0x10] last item in the allocated linked list
} FileWork;
SIZE_ASSERT(FileWork, 0x14)

DECOMP_STATIC(FileWork filemgr_work)
DECOMP_STATIC(FileWork * filemgr_afp)

/*
    Initialise entries
*/
void fileInit();

/*
    Takes a TPL file and converts all offsets in it to pointers
*/
void UnpackTexPalette(TPLHeader * palette);

/*
    Takes a TPL file and converts all pointers in it back to offsets
*/
void PackTexPalette(TPLHeader * palette);

/*
    Converts self-pointers in file data to offsets to allow safe moving
*/
DECOMP_STATIC(void fileGarbageDataAdrClear(FileEntry * entry))

/*
    Converts offsets in file data back to self-pointers
*/
DECOMP_STATIC(void fileGarbageDataAdrSet(void * data, s32 fileType))

/*
    Safely moves memory containing file data, preserving any self-pointers
*/
void fileGarbageMoveMem(void * dest, FileEntry * sourceEntry);

void _fileGarbage(s32);

/*
    Reads a file into memory
    Calling on its own will be a synchronous load
    Calling after Asyncf is finished allows accessing data loaded asynchronously
    Returns -1 if there's an error
*/
FileEntry * fileAllocf(s32 fileType, const char * format, ...);
FileEntry * fileAlloc(const char * path, s32 fileType);
DECOMP_STATIC(FileEntry * _fileAlloc(const char * path, s32 fileType, s32 unused))

/*
    Unloads a file
*/
void fileFree(FileEntry * entry);

DECOMP_STATIC(void filemgr_dvdReadDoneCallback(s32 result, DVDFileInfo * fileInfo))

/*
    Loads a file asynchronously
    Returns a null pointer if the file isn't loaded yet
*/
ATTRIBUTE_FORMAT(printf, 3, 4) FileEntry * fileAsyncf(s32 fileType, FilemgrCallback * readDoneCb,
                                                      const char * format, ...);
FileEntry * fileAsync(const char * path, s32 fileType, FilemgrCallback * readDoneCb);

CPP_WRAPPER_END()
