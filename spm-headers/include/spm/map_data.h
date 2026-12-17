/*
    Definitions used for loading maps
*/

#include <common.h>
#include <spm/evtmgr.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::map_data)

USING(spm::evtmgr::EvtScriptCode)
USING(wii::mtx::Vec3)

#define MAP_ID_MAX 0x1d4

typedef struct
{
    const char * name; ///< [0x0]
    const char * filename; ///< [0x4]
    const char * fallbackDoorName; ///< [0x8] door name used if entered with a null name, ignored if
                                   ///< this is null
    Vec3 fallbackSpawnPos; ///< [0xC] position to use when entered with a null door name and
                           ///< fallbackDoorName isn't set
    EvtScriptCode * initScript; ///< [0x18] In rel, linked by prolog function
} MapData;
SIZE_ASSERT(MapData, 0x1c)

extern MapData * mapData[MAP_ID_MAX];

/*
    Returns the MapData for a map by name
*/
MapData * mapDataPtr(const char * mapName);

/*
    Returns the init script for a map by anme
*/
EvtScriptCode * mapDataEvtPtr(const char * mapName);

CPP_WRAPPER_END()
