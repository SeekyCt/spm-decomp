/*
    Revolution SDK MEM Library
*/

#pragma once

#include <common.h>
#include <wii/os.h>

CPP_WRAPPER(wii::mem)

USING(wii::os::OSMutex)

typedef struct _MEMAllocation
{
    u16 magic;  ///< [0x0] 'UD' / 'FR'
    u16 flags; ///< [0x2]
    u32 size; ///< [0x4]
    struct _MEMAllocation * prev; ///< [0x8]
    struct _MEMAllocation * next; ///< [0xC]
} MEMAllocation;
SIZE_ASSERT(MEMAllocation, 0x10)

typedef struct _MEMEXPHeap
{
    u32 magic;  ///< [0x0] 'EXPH'
    struct _MEMEXPHeap * prevHeap; ///< [0x4]
    struct _MEMEXPHeap * nextHeap; ///< [0x8]
    u8 unknown_0xc[0x18 - 0xc]; ///< [0xC]
    void * start; ///< [0x18]
    void * end; ///< [0x1C]
    u8 unknown_0x20[0x3c - 0x20]; ///< [0x20]
    MEMAllocation * firstFree; ///< [0x3C]
    MEMAllocation * lastFree; ///< [0x40]
    MEMAllocation * firstUsed; ///< [0x44]
    MEMAllocation * lastUsed; ///< [0x48]
    u8 unknown_0x4c[0x50 - 0x4c]; ///< [0x4C]
} MEMEXPHeap;
SIZE_ASSERT(MEMEXPHeap, 0x50)

typedef struct
{
    void * alloc; ///< [0x0]
    void * free; ///< [0x4]
} MEMAllocatorFunc;
SIZE_ASSERT(MEMAllocatorFunc, 8)

typedef struct
{
    MEMAllocatorFunc * func; ///< [0x0]
    void * heap; ///< [0x4]
    u32 heapP0; ///< [0x8]
    u32 heapP1; ///< [0xC]
} MEMAllocator;
SIZE_ASSERT(MEMAllocator, 0x10)

typedef struct
{
    void * prevObject; ///< [0x0]
    void * nextObject; ///< [0x4]
} MEMLink;
SIZE_ASSERT(MEMLink, 0x8)

typedef struct
{
    void * headObject; ///< [0x0]
    void * tailObject; ///< [0x4]
    u16 numObjects; ///< [0x8]
    u16 offset; ///< [0xA]
} MEMList;
SIZE_ASSERT(MEMList, 0xc)

typedef struct
{
    u32 signature; ///< [0x0]
    MEMLink link; ///< [0x4]
    MEMList childList; ///< [0xC]
    void * heapStart; ///< [0x18]
    void * heapEnd; ///< [0x1C]
    OSMutex mutex; ///< [0x20]
    u8 unknown_0x38[0x3c - 0x38]; ///< [0x38]
} MEMiHeapHead;
SIZE_ASSERT(MEMiHeapHead, 0x3c)

#define MEM_FLAG_FILL_0 (1 << 0) // initialise allocated memory as 0
#define MEM_FLAG_THREAD_CONTROL (1 << 2) // use mutexes for access when handling heap

typedef MEMiHeapHead * MEMHeapHandle;

UNKNOWN_FUNCTION(FindContainHeap_)
UNKNOWN_FUNCTION(MEMiInitHeapHead)
UNKNOWN_FUNCTION(MEMiFinalizeHeap)
MEMHeapHandle MEMFindContainHeap(void * ptr);
UNKNOWN_FUNCTION(AllocUsedBlockFromFreeBlock_)
UNKNOWN_FUNCTION(AllocFromHead_)
UNKNOWN_FUNCTION(AllocFromTail_)
UNKNOWN_FUNCTION(RecycleRegion_)
MEMHeapHandle MEMCreateExpHeapEx(void * memory, size_t size, s32 flags);
void MEMDestroyExpHeap(MEMHeapHandle handle);
void * MEMAllocFromExpHeapEx(MEMHeapHandle handle, size_t size, u32 alignment);
void MEMFreeToExpHeap(MEMHeapHandle handle, void * ptr);
size_t MEMGetAllocatableSizeForExpHeapEx(MEMHeapHandle handle, u32 alignment);
size_t MEMGetSizeForMBlockExpHeap(void * ptr);
UNKNOWN_FUNCTION(MEMCreateFrmHeapEx)
UNKNOWN_FUNCTION(MEMDestroyFrmHeap)
UNKNOWN_FUNCTION(MEMAllocFromFrmHeapEx)
UNKNOWN_FUNCTION(MEMFreeToFrmHeap)
UNKNOWN_FUNCTION(MEMGetAllocatableSizeForFrmHeapEx)
UNKNOWN_FUNCTION(AllocatorAllocForExpHeap_)
UNKNOWN_FUNCTION(AllocatorFreeForExpHeap_)
UNKNOWN_FUNCTION(AllocatorAllocForFrmHeap_)
UNKNOWN_FUNCTION(AllocatorFreeForFrmHeap_)
void * MEMAllocFromAllocator(MEMAllocator * allocator, size_t size);
UNKNOWN_FUNCTION(MEMFreeToAllocator)
void MEMInitAllocatorForExpHeap(MEMAllocator * allocator, MEMHeapHandle heap, u32 alignment);
UNKNOWN_FUNCTION(MEMInitAllocatorForFrmHeap)
UNKNOWN_FUNCTION(MEMInitList)
UNKNOWN_FUNCTION(MEMAppendListObject)
UNKNOWN_FUNCTION(MEMRemoveListObject)
UNKNOWN_FUNCTION(MEMGetNextListObject)

CPP_WRAPPER_END()
