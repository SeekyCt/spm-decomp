/*
    Game's custom system library
*/

#pragma once

#include <common.h>
#include <stdlib.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::system)

USING(wii::mtx::Mtx34)

enum IntplMode
{
    INTPL_MODE_LINEAR             = 0,  ///< [0x0]
    INTPL_MODE_QUADRATIC_IN       = 1,  ///< [0x1]
    INTPL_MODE_CUBIC_IN           = 2,  ///< [0x2]
    INTPL_MODE_QUARTIC_IN         = 3,  ///< [0x3]
    INTPL_MODE_QUADRATIC_OUT      = 4,  ///< [0x4]
    INTPL_MODE_CUBIC_OUT          = 5,  ///< [0x5]
    INTPL_MODE_QUARTIC_OUT        = 6,  ///< [0x6]
    INTPL_MODE_COS_SLOW_OVERSHOOT = 7,  ///< [0x7]
    INTPL_MODE_COS_FAST_OVERSHOOT = 8,  ///< [0x8]
    INTPL_MODE_9                  = 9,  ///< [0x9]
    INTPL_MODE_COS_BOUNCE         = 10, ///< [0xA]

    INTPL_MODE_COS_IN_OUT = 11, ///< [0xB]
    INTPL_MODE_SIN_OUT    = 12, ///< [0xC]
    INTPL_MODE_COS_IN     = 13  ///< [0xD]
};

typedef f32(IntplUserFunc)(s32, s32, f32, f32);

/*
    The '_NM' variant takes no message
    The variants suffixed '_' take a line number argument (this is still present in mods for
    copy-paste compatability, but ignored). Decomp should not assert without line number overrides.
*/
#ifdef DECOMP

#define SPM_ASSERT_LINE_SHIFT 0

#define SPM_ASSERT_NM_(line, condition) \
    if ((condition) == false) __assert(__FILE__, line+SPM_ASSERT_LINE_SHIFT, #condition);

#define SPM_ASSERT_(line, condition, ...) \
    if ((condition) == false) __assert2(__FILE__, line+SPM_ASSERT_LINE_SHIFT, #condition, __VA_ARGS__);

#else

#define SPM_ASSERT_NM_(line, condition) \
    if (!(condition)) spm::system::__assert(__FILE__, __LINE__, #condition)

#define SPM_ASSERT_(line, condition, ...) \
    if (!(condition)) spm::system::__assert2(__FILE__, __LINE__, #condition, __VA_ARGS__)

#define SPM_ASSERT_NM(condition) \
    if (!(condition)) spm::system::__assert(__FILE__, __LINE__, #condition)

#define SPM_ASSERT(condition, ...) \
    if (!(condition)) spm::system::__assert2(__FILE__, __LINE__, #condition, __VA_ARGS__)

#endif

/*
    Used to check flags
*/
inline bool flag(u32 flags, u32 mask)
{
    return (flags & mask) != 0;
}

/*
    Initialises an unused mutex
*/
void sysInitMutex();

/*
    Gets the root path for the DVD filesystem
*/
const char * getSpmarioDVDRoot();

/*
    Gets the root path for the mapdata folder in the DVD filesystem
*/
const char * getMapdataDvdRoot();

/*
    Assertion failure handlers
*/
s32 NORETURN __assert(const char * filename, s32 line, const char * assertion);
s32 NORETURN ATTRIBUTE_FORMAT(printf, 4, 5)
__assert2(const char * filename, s32 line, const char * assertion, const char * message, ...);

/*
    Rounds a float to an int
*/
STRIPPED(s32 roundi(f32 x))

/*
    Adjusts an angle to be 0 <= x < 360
*/
f32 reviseAngle(f32 angle);

/*
    Gets the straight line distance between two 2D points
*/
f32 distABf(f32 x1, f32 z1, f32 x2, f32 z2);

/*
    Calculates b - a in the range -180 <= x < 180 for 0 <= a, b < 360
*/
f32 compAngle(f32 a, f32 b);

/*
    Gets the angle between two 2D points (atan2)
*/
f32 angleABf(f32 x1, f32 z1, f32 x2, f32 z2);

/*
    Gets the sine and cosine of an angle
*/
void sincosf(f32 x, f32 * sinx, f32 * cosx);

/*
    Translates a point in along a straight line at an angle
*/
void movePos(f32 distance, f32 angle, f32 * x, f32 * z);

DECOMP_STATIC(void fsort(char ** table, size_t size))
void qqsort(char * list, size_t nel, size_t size, void * compare);

#define SYSTEM_RAND_MAX 0x7fff

/*
    Gets a random number 0 <= x <= SYSTEM_RAND_MAX
*/
s32 rand();

/*
    Gets a random number 0 <= x <= limit
*/
s32 irand(s32 limit);
f32 frand(f32 limit);

/*
    Initialises the RNG seed
*/
void sysRandInit();

/*
    Gets the current screen draw token
*/
STRIPPED(u16 sysGetToken())

/*
    Waits until the next screen draw, or max 100ms
*/
void sysWaitDrawSync();

/*
    memcmp/memcpy, done word-by-word rather than byte-by-byte
*/
s32 memcmp_as4(const void * a, const void * b, u32 n);
void memcpy_as4(void * dest, const void * source, u32 n);

/*
    Extracts the rotation of a matrix
*/
void mtxGetRotationElement(Mtx34 mtx, Mtx34 out, char axis1, char axis2);

/*
    Extracts the scale factor of a matrix
*/
void mtxGetScaleElement(Mtx34 mtx, Mtx34 out);

/*
    Converts a millisecond count to frame count
*/
s32 sysMsec2Frame(s32 msec);

/*
    Interpolates a value, see IntplMode above
    Mode can also be an IntplUserFunc pointer
*/
f32 intplGetValue(s32 mode, f32 min, f32 max, s32 progress, s32 progressMax);

CPP_WRAPPER_END()
