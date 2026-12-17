/*
    memory is the game's custom library for handling memory allocation
    Heap 7 is the 'smart' heap, which regularly tries to move allocations forwards in
    the heap so that free space is in a larger block at the end. Allocations are accessed
    by structs instead of direct pointers, since the data location can change.
*/

#pragma once

#include <common.h>
#include <wii/gx.h>
#include <wii/mem.h>

CPP_WRAPPER(spm::filemgr)

struct _FileEntry;

CPP_WRAPPER_END()

CPP_WRAPPER(spm::memory)

USING(spm::filemgr::_FileEntry)
USING(wii::gx::GXTexObj)
USING(wii::mem::MEMHeapHandle)

#ifdef SPM_KR0
    #define MEMORY_C_VERSION 3
#elif (defined SPM_EU0) || (defined SPM_EU1)
    #define MEMORY_C_VERSION 2
#else
    #define MEMORY_C_VERSION 1
#endif

#if MEMORY_C_VERSION >= 3
    #define MEM1_HEAP_COUNT 3
    #define MEM2_HEAP_COUNT 7
    #define HEAP_COUNT 10
#elif MEMORY_C_VERSION == 2
    #define MEM1_HEAP_COUNT 3
    #define MEM2_HEAP_COUNT 6
    #define HEAP_COUNT 9
#else // == 1
    #define MEM1_HEAP_COUNT 5
    #define MEM2_HEAP_COUNT 4
    #define HEAP_COUNT 9
#endif

#define SMART_ALLOCATION_MAX 2048

enum Heap
{
#if MEMORY_C_VERSION == 1
    HEAP_MAIN,        ///< [0x0] MEM1
    HEAP_MAP,         ///< [0x1] MEM1
    HEAP_EXT,         ///< [0x2] MEM1
    HEAP_EFFECT,      ///< [0x3] MEM1
    HEAP_MEM1_UNUSED, ///< [0x4] MEM1
    HEAP_WPAD,        ///< [0x5] MEM2
    HEAP_SOUND,       ///< [0x6] MEM2
    HEAP_SMART,       ///< [0x7] MEM2
    HEAP_MEM2_UNUSED  ///< [0x8] MEM2
#else // >= 2
    HEAP_MAIN,        ///< [0x0] MEM1
    HEAP_MAP,         ///< [0x1] MEM1
    HEAP_MEM1_UNUSED, ///< [0x2] MEM1
    HEAP_EXT,         ///< [0x3] MEM2
    HEAP_EFFECT,      ///< [0x4] MEM2
    HEAP_WPAD,        ///< [0x5] MEM2
    HEAP_SOUND,       ///< [0x6] MEM2
    HEAP_SMART,       ///< [0x7] MEM2
#if MEMORY_C_VERSION >= 3
    HEAP_FONT,        ///< [0x8] MEM2
#endif
    HEAP_MEM2_UNUSED  ///< [0x8 / 0x9] MEM2
#endif
};

enum HeapSizeType
{
    HEAPSIZE_PERCENT_REMAINING = 0, ///< [0x0]
    HEAPSIZE_ABSOLUTE_KB       = 1 ///< [0x1]
};

enum SmartAllocType
{
    SMART_TYPE_0 = 0, ///< [0x0]
    SMART_TYPE_1 = 1, ///< [0x1]
    SMART_TYPE_2 = 2, ///< [0x2]
    SMART_TYPE_3 = 3, ///< [0x3]
    /// [0x4] On smartFree, demotes to type 3 instead of freeing
    /// For smartAutoFree, is freed when type 3 is freed
    SMART_TYPE_4 = 4
};

typedef struct
{
    s32 type;  ///< [0x0] see enum above
    s32 size; ///< [0x4]
} HeapSize;
SIZE_ASSERT(HeapSize, 0x8)

DECOMP_STATIC(HeapSize memory_size_table[HEAP_COUNT])

typedef struct
{
    MEMHeapHandle heapHandle[HEAP_COUNT];  ///< [0x0] pointer to the MEM library's heap struct
    void * heapStart[HEAP_COUNT];  ///< [0x24] pointer to the start of the heap
    void * heapEnd[HEAP_COUNT];  ///< [0x48] pointer to the end of the heap
} MemWork;
#ifdef SPM_KR0
SIZE_ASSERT(MemWork, 0x78)
#else
SIZE_ASSERT(MemWork, 0x6c)
#endif

DECOMP_STATIC(MemWork memory_work)
DECOMP_STATIC(MemWork * memory_wp)

typedef struct _SmartAllocation
{
    void * data;  ///< [0x0] space on the smart heap for the user to put their data, may change
                  ///< during lifetime
    size_t size;  ///< [0x4] size of the space for data on the smart heap
    struct _FileEntry * fileEntry; ///< [0x8] set if this allocation is being used for a file, gives
                                   ///< special behaviour
    u16 flag; ///< [0xC] 1 for in use, 0 otherwise
    u8 type; ///< [0xE] used to group for de-allocation
    u8 unknown_0xf; ///< [0xF] padding?
    size_t spaceAfter; ///< [0x10] space after the data before the next allocated data (or the end
                       ///< of the heap)
    struct _SmartAllocation * next; ///< [0x14] next item in the allocated or free linked list
    struct _SmartAllocation * prev; ///< [0x18] previous item in the allocated or free linked list
} SmartAllocation;
SIZE_ASSERT(SmartAllocation, 0x1c)

typedef struct
{
    void * heapStart; ///< [0x0] pointer to the block of allocated memory to work with
    SmartAllocation allocations[SMART_ALLOCATION_MAX]; ///< [0x4]
    size_t heapStartSpace; ///< [0xE004] free space at the beginning of the heap
    SmartAllocation * allocatedStart; ///< [0xE008] first item in the allocated linked list
    SmartAllocation * allocatedEnd; ///< [0xE00C] last item in the allocated linked list
    SmartAllocation * freeStart; ///< [0xE010] first item in free allocation linked list
    SmartAllocation * freeEnd; ///< [0xE014] last item in free allocation linked list
    u32 freedThisFrame; ///< [0xE018] number of allocations freed this frame
} SmartWork;
SIZE_ASSERT(SmartWork, 0xe01c)

DECOMP_STATIC(SmartWork memory_smartWork)
DECOMP_STATIC(SmartWork * memory_swp)

extern s32 g_bFirstSmartAlloc;

/*
    Initialise heaps
*/
void memInit();

/*
    Clear the contents of a heap
*/
void memClear(s32 heapId);

/*
    Allocate a block of memory from a heap
*/
void * __memAlloc(s32 heapId, size_t size);

/*
    Free a block of memory back to a heap
*/
void __memFree(s32 heapId, void * ptr);

/*
    Initialise the smart heap (requires memInit to have ran)
*/
void smartInit();

/*
    Frees all allocations of a certain type
    Freeing type 3 also frees type 4
*/
void smartAutoFree(s32 type);

/*
    Frees a smart allocation back to the smart heap
*/
void smartFree(SmartAllocation * lp);

/*
    Allocates memory from the smart heap of a certain type
*/
SmartAllocation * smartAlloc(size_t size, u8 type);

/*
    Moves allocations forwards in the heap where possible to collect empty space
    into a larger block at the end
*/
void smartGarbage();

/*
    Sets up a GXTexObj with an image stored behind a smart allocation
*/
GXTexObj * smartTexObj(GXTexObj * texObj, SmartAllocation * imageAllocation);

// New to SPM:

// TODO: C++

/*
    C++ operator new
*/
void * __nw__FUl(size_t size);

/*
    C++ operator delete
*/
void __dl__FPv(void * ptr);

/*
    Frees a block of memory back to heap 0
*/
void __sys_free(void * ptr);

CPP_WRAPPER_END()
