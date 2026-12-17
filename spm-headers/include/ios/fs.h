/*
    /dev/fs
*/

#pragma once

#include <common.h>

CPP_WRAPPER(ios::fs)

enum FsErr
{
    ERR_FS_EINVAL = -101,
    ERR_FS_ENOENT = -106
};

enum FsIoctl
{
    IOCTL_FS_FORMAT         = 1,  ///< [0x1]
    IOCTL_FS_GET_STATS      = 2,  ///< [0x2]
    IOCTL_FS_CREATE_DIR     = 3,  ///< [0x3]
    IOCTL_FS_READ_DIR       = 4,  ///< [0x4]
    IOCTL_FS_SET_ATTR       = 5,  ///< [0x5]
    IOCTL_FS_GET_ATTR       = 6,  ///< [0x6]
    IOCTL_FS_DELETE         = 7,  ///< [0x7]
    IOCTL_FS_RENAME         = 8,  ///< [0x8]
    IOCTL_FS_CREATE_FILE    = 9,  ///< [0x9]
    IOCTL_FS_GET_FILE_STATS = 11, ///< [0xB]
    IOCTL_FS_SHUTDOWN       = 14  ///< [0xE]
};

/*
    GetFileStats output
*/
typedef struct
{
    u32 length; ///< [0x0]
    u32 position; ///< [0x4]
} FsFileStats;
SIZE_ASSERT(FsFileStats, 8)

CPP_WRAPPER_END()
