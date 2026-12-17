#include <common.h>
#include <spm/evtmgr_cmd.h>
#include <spm/guide.h>
#include <spm/mario/mario.h>
#include <spm/mario/mario_pouch.h>
#include <spm/memory.h>
#include <spm/nandmgr.h>
#include <spm/npcdrv.h>
#include <spm/system.h>
#include <wii/cx.h>
#include <wii/nand.h>
#include <wii/os.h>
#include <wii/sc.h>
#include <wii/tpl.h>
#include <msl/stdio.h>
#include <msl/string.h>

extern "C" {

#define flag(value, mask) (value & mask) // needed for assert

// TODO: the built-in align define causes code not to match
#define ATTRIBUTE_ALIGN(n)
#include "assets/saveImages.tpl.lz.inc"
#undef ATTRIBUTE_ALIGN

static NandWork work;
static NandWork * wp = &work;

// Calculates the sum of all bytes in the save file
static u32 nandCalcChecksum(SaveFile * save);

// Callbacks for nand wrappers
static void genericCallback(s32 result, NANDCommandBlock * commandBlock);
static void checkCallback(s32 result, NANDCommandBlock * commandBlock);

// Wrappers for async NAND SDK functions
static void nand_check();
static void nand_get_home_dir(char * homedir);
static void nand_change_dir(const char * dir);
static void nand_create(const char * path);
static void nand_delete(const char * path);
static void nand_seek(NANDFileInfo * fileInfo, u32 offset, u8 mode);
static void nand_open(const char * path, NANDFileInfo * fileInfo, u8 mode);
static void nand_read(NANDFileInfo * fileInfo, void * data, u32 length);
static void nand_write(NANDFileInfo * fileInfo, void * data, u32 length);
static void nand_close(NANDFileInfo * fileInfo);

#if defined SPM_KR0
// TODO: encoding is confusing on KR0
// Most NANDInitBanner calls are no longer wide strings (@wstringBase0 isn't used), but the TC case
// seems to be explicitly converting to one. Also, these strings in particular seem to be UTF-8??
// "슈퍼 페이퍼 마리오"
static char title[] = "\xEC\x8A\x88\xED\x8D\xBC\x20\xED\x8E\x98\xEC\x9D\xB4\xED\x8D\xBC\x20\xEB\xA7"
                      "\x88\xEB\xA6\xAC\xEC\x98\xA4";
// "팔랑팔랑 마리오의 차원 대모험!"
static char comment[] =
    "\xED\x8C\x94\xEB\x9E\x91\xED\x8C\x94\xEB\x9E\x91\x20\xEB\xA7\x88\xEB\xA6\xAC\xEC\x98\xA4\xEC"
    "\x9D\x98\x20\xEC\xB0\xA8\xEC\x9B\x90\x20\xEB\x8C\x80\xEB\xAA\xA8\xED\x97\x98\x21";
#endif

#if !(defined SPM_JP1 || defined SPM_US1 || defined SPM_KR0)
// For some reason nandInit won't match without this
void dummy(s32 x);
void dummy(s32 x)
{
    memcpy(&wp->saves[x], 0, 0);
}
#endif

void nandInit()
{
    TPLHeader * tpl;
    s32 i;

    // Init work
    memset(wp, 0, sizeof(*wp));
    wp->openingBufferSize = 0x4000;
    wp->openingBuffer = __memAlloc(HEAP_MAIN, wp->openingBufferSize);
    wp->saves = (SaveFile *) __memAlloc(HEAP_MAIN, sizeof(SaveFile) * 4);
    wp->tempSaveFile = __memAlloc(HEAP_MAIN, NAND_TEMP_SAVE_SIZE);
    wp->banner = (NANDBanner *) __memAlloc(HEAP_MAIN, sizeof(*wp->banner));

    // Create banner

#if defined SPM_JP0 || defined SPM_JP1 || defined SPM_US0 || defined SPM_US1 || defined SPM_US2
    #undef SPM_ASSERT_LINE_SHIFT
    #define SPM_ASSERT_LINE_SHIFT -30
    if (gp->language == SC_LANGUAGE_JP)
    {
        NANDInitBanner(wp->banner, 0x10, L"スーパーペーパーマリオ",
                       L"ペラペラマリオの超次元大冒険！");
    }
    else
    {
        NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE, L"Super Paper Mario",
                       L"Interdimensional adventure!");
    }
#elif defined SPM_KR0
    #undef SPM_ASSERT_LINE_SHIFT
    #define SPM_ASSERT_LINE_SHIFT 37
    switch (gp->language)
    {
        case SC_LANGUAGE_JP:
            NANDInitBanner(wp->banner, 0x10, (const wchar_t *) "スーパーペーパーマリオ",
                           (const wchar_t *) "ペラペラマリオの超次元大冒険！");
            break;

        case SC_LANGUAGE_EN:
        case SC_LANGUAGE_GE:
        case SC_LANGUAGE_SC:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE,
                           (const wchar_t *) "Super Paper Mario",
                           (const wchar_t *) "An interdimensional adventure!");
            break;

        case SC_LANGUAGE_FR:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE,
                           (const wchar_t *) "Super Paper Mario",
                           (const wchar_t *) "Ein interdimensionales Abenteuer");
            break;

        case SC_LANGUAGE_SP:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE,
                           (const wchar_t *) "Super Paper Mario",
                           (const wchar_t *) "Une aventure interdimensionnelle");
            break;

        case SC_LANGUAGE_IT:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE,
                           (const wchar_t *) "Super Paper Mario",
                           (const wchar_t *) "\xA1Una aventura interdimensional!");
            break;

        case SC_LANGUAGE_DU:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE,
                           (const wchar_t *) "Super Paper Mario",
                           (const wchar_t *) "Un'avventura interdimensionale!");
            break;

        case SC_LANGUAGE_TC:
            // TODO: move to a header, probably nw4r?
            void func_8033E648(wchar16_t *, size_t * sizeOut, const char * str, Unk32);

            size_t length = 0;
            func_8033E648(0, &length, title, 0);
            wp->unknown_0x1c0 = (wchar16_t *) __memAlloc(0, length * 4);
            memset(wp->unknown_0x1c0, 0, length * 4);
            func_8033E648(wp->unknown_0x1c0, &length, title, 0);
            wp->unknown_0x1c0[length] = '\0';

            func_8033E648(0, &length, comment, 0);
            wp->unknown_0x1c4 = (wchar16_t *) __memAlloc(0, length * 4);
            memset(wp->unknown_0x1c4, 0, length * 4);
            func_8033E648(wp->unknown_0x1c4, &length, comment, 0);
            wp->unknown_0x1c4[length] = '\0';
            NANDInitBanner(wp->banner, 0x10, wp->unknown_0x1c0, wp->unknown_0x1c4);
            break;
    }

#else
    switch (gp->language)
    {
        case SC_LANGUAGE_JP:
            // Some broken japanese strings?
            NANDInitBanner(wp->banner, 0x10,
                           L"\x30FB\x0058\x30FB\x005B\x30FB\x0070\x30FB\x005B\x30FB\x0079\x30FB"
                           L"\x005B\x30FB\x0070\x30FB\x005B\x30FB\x007D\x30FB\x30FB\x30FB\x0049",
                           L"\x30FB\x0079\x30FB\x30FB\x30FB\x0079\x30FB\x30FB\x30FB\x007D\x30FB"
                           L"\x30FB\x30FB\x0049\x30FB\xFF8C\x30FB\xFF74\x30FB\x30FB\x30FB\xFF73"
                           L"\x30FB\x30FB\x30FB\x0060\x30FB\xFF6F\x30FB\x0049");
            break;

        case SC_LANGUAGE_EN:
        case SC_LANGUAGE_GE:
        case SC_LANGUAGE_SC:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE, L"Super Paper Mario",
                           L"An interdimensional adventure!");
            break;

        case SC_LANGUAGE_FR:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE, L"Super Paper Mario",
                           L"Ein interdimensionales Abenteuer");
            break;

        case SC_LANGUAGE_SP:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE, L"Super Paper Mario",
                           L"Une aventure interdimensionnelle");
            break;

        case SC_LANGUAGE_IT:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE, L"Super Paper Mario",
                           L"\xA1Una aventura interdimensional!");
            break;

        case SC_LANGUAGE_DU:
            NANDInitBanner(wp->banner, NAND_BANNER_FLAG_BOUNCE, L"Super Paper Mario",
                           L"Un'avventura interdimensionale!");
            break;
    }
#endif

    // Setup banner icons
    tpl = (TPLHeader *) __memAlloc(HEAP_MAIN, CXGetUncompressedSize(&lz_saveImagesTpl));
    CXUncompressLZ(&lz_saveImagesTpl, tpl);
    TPLBind(tpl);
    memcpy(wp->banner->bannerTexture, tpl->imageTable[0].image->data,
           sizeof(wp->banner->bannerTexture));
    memcpy(wp->banner->iconTextures[0], tpl->imageTable[1].image->data,
           sizeof(wp->banner->iconTextures[0]));
    memcpy(wp->banner->iconTextures[1], tpl->imageTable[1].image->data,
           sizeof(wp->banner->iconTextures[1]));
    memcpy(wp->banner->iconTextures[2], tpl->imageTable[2].image->data,
           sizeof(wp->banner->iconTextures[2]));
    NAND_SET_ICON_SPEED(wp->banner, 0, 3);
    NAND_SET_ICON_SPEED(wp->banner, 1, 3);
    NAND_SET_ICON_SPEED(wp->banner, 2, 2);
    NAND_SET_ICON_SPEED(wp->banner, 3, 0);
    __memFree(0, tpl);
    wp->bannerSize = sizeof(NANDBanner) - (5 * sizeof(wp->banner->iconTextures[0]));

    // Init save files
    for (i = 0; i < SAVE_FILE_COUNT; i++)
        nandClearSave(i);
}

void nandMain()
{
    switch (wp->task)
    {
        case NANDMGR_TASK_CHECK:
            nandCheckMain();
            break;

#ifndef NANDMGR_MERGE_WRITE_BANNER
        case NANDMGR_TASK_WRITE_BANNER:
            nandWriteBannerMain();
            break;
#endif

        case NANDMGR_TASK_WRITE_ALL_SAVES:
            nandWriteAllSavesMain();
            break;

        case NANDMGR_TASK_WRITE_SAVE:
            nandWriteSaveMain();
            break;

        case NANDMGR_TASK_WRITE_BANNER_LOAD_ALL_SAVES:
            nandWriteBannerLoadAllSavesMain();
            break;

        case NANDMGR_TASK_DELETE_SAVE:
            nandDeleteSaveMain();
            break;

#ifndef NANDMGR_MERGE_WRITE_BANNER
        case NANDMGR_TASK_NONE:
            return;
#endif
    }
}

bool nandIsExec()
{
    if (wp->flag & NAND_FLAG_Exec)
        return true;
    else if (wp->flag & NAND_FLAG_Waiting)
        return true;
    else
        return false;
}

s32 nandGetCode()
{
    return wp->code;
}

SaveFile * nandGetSaveFiles()
{
    return wp->saves;
}

void nandCheck()
{
    // "Already running"
    SPM_ASSERT_(300, !flag(wp->flag, NAND_FLAG_Exec), "すでに実行中");

    wp->flag = NAND_FLAG_Exec;
    wp->task = NANDMGR_TASK_CHECK;
    wp->code = NAND_CODE_OK;
    wp->stage = 0;
    wp->saveId = 0;
}

#if defined SPM_KR0
    #undef SPM_ASSERT_LINE_SHIFT
    #define SPM_ASSERT_LINE_SHIFT 37
#endif

#ifndef NANDMGR_MERGE_WRITE_BANNER
void nandWriteBanner()
{
    // "Already running"
    SPM_ASSERT_(313, !flag(wp->flag, NAND_FLAG_Exec), "すでに実行中");

    wp->flag = NAND_FLAG_Exec;
    wp->task = NANDMGR_TASK_WRITE_BANNER;
    wp->code = NAND_CODE_OK;
    wp->stage = 0;
    wp->saveId = 0;
}
#endif

void nandWriteAllSaves()
{
    // "Already running"
    SPM_ASSERT_(326, !flag(wp->flag, NAND_FLAG_Exec), "すでに実行中");

    wp->flag = NAND_FLAG_Exec;
    wp->task = NANDMGR_TASK_WRITE_ALL_SAVES;
    wp->code = NAND_CODE_OK;
    wp->stage = 0;
    wp->saveId = 0;
}

void nandWriteSave(s32 saveId)
{
    // "Already running"
    SPM_ASSERT_(339, !flag(wp->flag, NAND_FLAG_Exec), "すでに実行中");

    wp->flag = NAND_FLAG_Exec;
    wp->task = NANDMGR_TASK_WRITE_SAVE;
    wp->code = NAND_CODE_OK;
    wp->stage = 0;
    wp->saveId = saveId;
}

void nandWriteBannerLoadAllSaves()
{
    // "Already running"
    SPM_ASSERT_(352, !flag(wp->flag, NAND_FLAG_Exec), "すでに実行中");

    wp->flag = NAND_FLAG_Exec;
    wp->task = NANDMGR_TASK_WRITE_BANNER_LOAD_ALL_SAVES;
    wp->code = NAND_CODE_OK;
    wp->stage = 0;
    wp->saveId = 0;
}

void nandDeleteSave(s32 saveId)
{
    // The function actually deletes all saves
    (void) saveId;

    // "Already running"
    SPM_ASSERT_(365, !flag(wp->flag, NAND_FLAG_Exec), "すでに実行中");

    wp->flag = NAND_FLAG_Exec;
    wp->task = NANDMGR_TASK_DELETE_SAVE;
    wp->code = NAND_CODE_OK;
    wp->stage = 0;
    wp->saveId = 0; // deleting save 0 makes all saves considered deleted
}

void nandCopySave(s32 sourceId, s32 destId)
{
    memcpy(&wp->saves[destId], &wp->saves[sourceId], sizeof(SaveFile));
}

void nandClearSave(s32 saveId)
{
    SaveFile * save;

    save = &wp->saves[saveId];

    memset(save, 0, sizeof(*save));

    save->flags |= SAVE_FLAG_1;

    save->checksum = 0;
    save->checksumNOT = 0xffffffff;
    save->checksum = nandCalcChecksum(save);
    save->checksumNOT = ~save->checksum;
}

void nandUpdateSave(s32 saveId)
{
    SaveFile * save;
    MarioWork * mp;
    SpmarioGlobals * _gp;
    s32 temp;

    save = &wp->saves[saveId];
    mp = marioGetPtr();

    memset(save, 0, sizeof(SaveFile));

    _gp = gp; // a sign of inlining?
    _gp->lastSaveUpdateTime = OSGetTime();
    _gp->savePosition.x = mp->position.x;
    _gp->savePosition.y = mp->position.y;
    _gp->savePosition.z = mp->position.z;

    evtSetValue(NULL, GSWF(401), (mp->miscFlags & MARIO_MISC_FLAG_SQUIRPS) != 0);
    evtSetValue(NULL, GSWF(402), (mp->miscFlags & MARIO_MISC_FLAG_LUVBI) != 0);

    temp = (guideGetWork()->flag0 & GUIDE_FLAG0_DISABLE);
    evtSetValue(NULL, GSWF(403), temp == 0);

    evtSetValue(NULL, GSWF(404), (mp->dispFlags & MARIO_DISP_FLAG_FLORO_SPROUT) != 0);
    evtSetValue(NULL, GSW(23), mp->character);

    gp->flags &= ~SPMARIO_FLAG_1;
    gp->flags &= ~SPMARIO_FLAG_2;
    gp->flags &= ~SPMARIO_FLAG_4;
    gp->flags &= ~SPMARIO_FLAG_8;

    gp->discIsEjected = 0;
    gp->gameSpeed = 1.0f;

    memcpy(&save->spmarioGlobals, gp, sizeof(save->spmarioGlobals));
    memcpy(&save->pouch, pouchGetPtr(), sizeof(save->pouch));
    memcpy(&save->unknown_0x21b0, npcGetWorkPtr()->unknown_0x728, sizeof(save->unknown_0x21b0));

    save->flags &= ~SAVE_FLAG_1;
    save->flags &= ~SAVE_FLAG_CORRUPT;

    save->checksum = 0;
    save->checksumNOT = 0xffffffff;
    save->checksum = nandCalcChecksum(save);
    save->checksumNOT = ~save->checksum;
}

void nandLoadSave(s32 saveId)
{
    SpmarioGlobals * _gp;
    s32 lastSaveLoaded;
    s32 language;
#ifdef NANDMGR_PRESERVE_FPS
    s32 fps;
#endif
    SaveFile * save;

    // Get save file
    save = &wp->saves[saveId];

    // Backup globals not read from save
    language = gp->language;
#ifdef NANDMGR_PRESERVE_FPS
    fps = gp->fps;
#endif
    lastSaveLoaded = gp->lastSaveLoaded;

    memcpy(gp, &save->spmarioGlobals, sizeof(save->spmarioGlobals));
    memcpy(pouchGetPtr(), &save->pouch, sizeof(save->pouch));
    memcpy(npcGetWorkPtr()->unknown_0x728, &save->unknown_0x21b0, sizeof(save->unknown_0x21b0));
    gp->discIsEjected = 0;
    _gp = gp; // Sign of inlining?
    _gp->lastSaveLoadTime = OSGetTime();
    _gp->gameSpeed = 1.0f;

    // Restore globals not read from save
    gp->lastSaveLoaded = lastSaveLoaded;
    gp->language = language;
#ifdef NANDMGR_PRESERVE_FPS
    gp->fps = fps;
#endif

    gp->unknown_0xe0 = 0;
}

#ifdef NANDMGR_SAVING_DISABLE_API
void nandDisableSaving()
{
    wp->flag |= NAND_FLAG_NoSave;
}

void nandEnableSaving()
{
    wp->flag &= ~NAND_FLAG_NoSave;
}

bool nandCheckSaving()
{
    return (wp->flag & NAND_FLAG_NoSave) != 0;
}
#endif

void nandCheckMain()
{
    // Hack to stop this function being inlined
    (void) 0;

    if (wp->flag & NAND_FLAG_Waiting)
        return;

    if (wp->code != NAND_CODE_OK)
    {
        wp->task = NANDMGR_TASK_NONE;
        wp->flag &= ~NAND_FLAG_Exec;
        wp->flag |= NAND_FLAG_Error;
    }
    else
    {
        switch (wp->stage)
        {
            case 0:
                nand_check();
                break;

            case 1:
                wp->task = NANDMGR_TASK_NONE;
                wp->flag &= ~NAND_FLAG_Exec;
                break;
        }

        wp->stage++;
    }
}

#ifndef NANDMGR_MERGE_WRITE_BANNER
void nandWriteBannerMain()
{
    if (wp->flag & NAND_FLAG_Waiting)
        return;

    if ((wp->code != NAND_CODE_OK) && (wp->code != NAND_CODE_EXISTS))
    {
        wp->task = NANDMGR_TASK_NONE;
        wp->flag &= ~NAND_FLAG_Exec;
        wp->flag |= NAND_FLAG_Error;
        return;
    }

    switch (wp->stage)
    {
        case 0:
            nand_get_home_dir(wp->homedir);
            break;

        case 1:
            nand_change_dir(wp->homedir);
            break;

        case 2:
            nand_create("banner.bin");
            break;

        case 3:
            nand_open("banner.bin", &wp->fileInfo, NAND_MODE_WRITE);
            break;

        case 4:
            nand_write(&wp->fileInfo, wp->banner, wp->bannerSize);
            break;

        case 5:
            nand_close(&wp->fileInfo);
            break;

        case 6:
            wp->task = NANDMGR_TASK_NONE;
            wp->flag &= ~NAND_FLAG_Exec;
            break;
    }

    wp->stage += 1;
}
#endif

void nandWriteAllSavesMain()
{
    char filename[NAND_PATH_LENGTH];

    if (wp->flag & NAND_FLAG_Waiting)
        return;

    if (wp->code != NAND_CODE_OK)
    {
        if (wp->code == NAND_CODE_EXISTS)
        {
            wp->code = NAND_CODE_OK;
            wp->stage = 6;
        }
        else
        {
            wp->task = NANDMGR_TASK_NONE;
            wp->flag &= ~NAND_FLAG_Exec;
            wp->flag |= NAND_FLAG_Error;
            return;
        }
    }

    switch (wp->stage)
    {
        case 0:
            nand_get_home_dir(wp->homedir);
            break;

        case 1:
            nand_change_dir(wp->homedir);
            break;

        case 2:
            sprintf(filename, "wiimario%02d", wp->saveId);
            nand_create(filename);
            break;

        case 3:
            sprintf(filename, "wiimario%02d", wp->saveId);
            nand_open(filename, &wp->fileInfo, NAND_MODE_WRITE);
            break;

        case 4:
            nandClearSave(wp->saveId);
            memset(wp->tempSaveFile, 0, NAND_TEMP_SAVE_SIZE);
            memcpy(wp->tempSaveFile, wp->saves + wp->saveId, sizeof(SaveFile));
            nand_write(&wp->fileInfo, wp->tempSaveFile, sizeof(SaveFile));
            break;

        case 5:
            nand_close(&wp->fileInfo);
            break;

#ifndef NANDMGR_MERGE_WRITE_BANNER
        case 6:
            wp->saveId += 1;
            if (wp->saveId < SAVE_FILE_COUNT)
            {
                wp->stage = 2;
                return;
            }
            wp->task = NANDMGR_TASK_NONE;
            wp->flag &= ~NAND_FLAG_Exec;
            break;
#else
        case 6:
            wp->saveId += 1;
            if (wp->saveId < SAVE_FILE_COUNT)
            {
                wp->stage = 2;
                return;
            }
            wp->stage = 10;

        case 10:
            nand_create("banner.bin");
            break;

        case 11:
            nand_open("banner.bin", &wp->fileInfo, NAND_MODE_WRITE);
            break;

        case 12:
            nand_write(&wp->fileInfo, wp->banner, wp->bannerSize);
            break;

        case 13:
            nand_close(&wp->fileInfo);
            break;

        case 14:
            wp->task = NANDMGR_TASK_NONE;
            wp->flag &= ~NAND_FLAG_Exec;
            break;
#endif
    }

    wp->stage += 1;
}

void nandWriteSaveMain()
{
    char filename[NAND_PATH_LENGTH];

    if (wp->flag & NAND_FLAG_Waiting)
        return;

    if (wp->code != NAND_CODE_OK)
    {
        wp->task = NANDMGR_TASK_NONE;
        wp->flag &= ~NAND_FLAG_Exec;
        wp->flag |= NAND_FLAG_Error;
        return;
    }

    switch (wp->stage)
    {
        case 0:
            nand_get_home_dir(wp->homedir);
            break;

        case 1:
            nand_change_dir(wp->homedir);
            break;

        case 2:
            sprintf(filename, "wiimario%02d", wp->saveId);
            nand_open(filename, &wp->fileInfo, NAND_MODE_WRITE);
            break;

        case 3:
            memset(wp->tempSaveFile, 0, NAND_TEMP_SAVE_SIZE);
            memcpy(wp->tempSaveFile, wp->saves + wp->saveId, sizeof(SaveFile));
            nand_write(&wp->fileInfo, wp->tempSaveFile, sizeof(SaveFile));
            break;

        case 4:
            nand_close(&wp->fileInfo);
            break;

        case 5:
            wp->task = NANDMGR_TASK_NONE;
            wp->flag &= ~NAND_FLAG_Exec;
            break;
    }

    wp->stage += 1;
}

void nandWriteBannerLoadAllSavesMain()
{
    char filename[NAND_PATH_LENGTH];
    SaveFile * save;
    s32 i;

    if (wp->flag & NAND_FLAG_Waiting)
        return;

    if (wp->code != NAND_CODE_OK)
    {
        if ((wp->saveId < SAVE_FILE_COUNT && wp->stage >= 7) &&
            (wp->code == NAND_CODE_5 || wp->code == NAND_CODE_15))
        {
            wp->flag |= NAND_FLAG_Error;
        }
        else
        {
            wp->task = NANDMGR_TASK_NONE;
            wp->flag &= ~NAND_FLAG_Exec;
            wp->flag |= NAND_FLAG_Error;
            return;
        }
    }

    switch (wp->stage)
    {
        case 0:
            nand_get_home_dir(wp->homedir);
            break;

        case 1:
            nand_change_dir(wp->homedir);
            break;

        case 2:
            nand_open("banner.bin", &wp->fileInfo, NAND_MODE_READ | NAND_MODE_WRITE);
            wp->tempBanner = __memAlloc(HEAP_MAIN, wp->bannerSize);
            break;

        case 3:
            nand_read(&wp->fileInfo, wp->tempBanner, wp->bannerSize);
            break;

        case 4:
            if (memcmp(wp->tempBanner, wp->banner, wp->bannerSize) != 0)
            {
                nand_seek(&wp->fileInfo, 0, 0);
            }
            else
            {
                wp->stage = 6;
                return;
            }
            break;

        case 5:
            nand_write(&wp->fileInfo, wp->banner, wp->bannerSize);
            break;

        case 6:
            __memFree(0, wp->tempBanner);
            nand_close(&wp->fileInfo);
            break;

        case 7:
            sprintf(filename, "wiimario%02d", wp->saveId);
            nand_open(filename, &wp->fileInfo, NAND_MODE_READ);
            break;

        case 8:
            memset(wp->tempSaveFile, 0, NAND_TEMP_SAVE_SIZE);
            nand_read(&wp->fileInfo, wp->tempSaveFile, NAND_TEMP_SAVE_SIZE);
            break;

        case 9:
            nand_close(&wp->fileInfo);
            break;

        case 10:
            memcpy(wp->saves + wp->saveId, wp->tempSaveFile, sizeof(SaveFile));
            wp->saveId += 1;
            if (wp->saveId < SAVE_FILE_COUNT)
            {
                wp->stage = 7;
                return;
            }

            save = wp->saves;
            for (i = 0; i < SAVE_FILE_COUNT; save++, i++)
            {
                if (save->checksum != nandCalcChecksum(save))
                {
                    save->flags &= ~SAVE_FLAG_1;
                    save->flags |= SAVE_FLAG_CORRUPT;
                }
            }

            wp->task = NANDMGR_TASK_NONE;
            wp->flag &= ~NAND_FLAG_Exec;
            break;
    }

    wp->stage += 1;
}

void nandDeleteSaveMain()
{
    char filename[NAND_PATH_LENGTH];

    if (wp->flag & NAND_FLAG_Waiting)
        return;

    if (wp->code != NAND_CODE_OK)
    {
        wp->task = NANDMGR_TASK_NONE;
        wp->flag &= ~NAND_FLAG_Exec;
        wp->flag |= NAND_FLAG_Error;
        return;
    }

    switch (wp->stage)
    {
        case 0:
            nand_get_home_dir(wp->homedir);
            break;

        case 1:
            nand_change_dir(wp->homedir);
            break;

        case 2:
            sprintf(filename, "wiimario%02d", wp->saveId);
            nand_delete(filename);
            break;

        case 3:
            wp->task = NANDMGR_TASK_NONE;
            wp->flag &= ~NAND_FLAG_Exec;
            break;
    }

    wp->stage += 1;
}

static u32 nandCalcChecksum(SaveFile * save)
{
    u32 checksum;
    u32 i;

    checksum = 0;
    for (i = 0; i < sizeof(*save); i++)
        checksum += ((u8 *) save)[i];

    return checksum;
}

static void genericCallback(s32 result, NANDCommandBlock * commandBlock)
{
    (void) commandBlock;

    if (result > 0)
        result = NAND_CODE_OK;

    wp->flag &= ~NAND_FLAG_Waiting;
    wp->code = result;
}

static void checkCallback(s32 result, NANDCommandBlock * commandBlock)
{
    (void) commandBlock;

    wp->flag &= ~NAND_FLAG_Waiting;
    wp->code = result;

    if (wp->code != NAND_CODE_OK)
        return;

    if (wp->answer & (NAND_ANSWER_FLAG_2 | NAND_ANSWER_FLAG_8))
        wp->code = NAND_CODE_11;
    if (wp->answer & (NAND_ANSWER_FLAG_1 | NAND_ANSWER_FLAG_4))
        wp->code = NAND_CODE_9;
}

static void nand_check()
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    wp->answer = 0;
    while (NANDCheckAsync(NAND_BLOCK_COUNT, NAND_INODE_COUNT, &wp->answer, &checkCallback,
                          &wp->commandBlock) == NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}

static void nand_get_home_dir(char * homedir)
{
    s32 tries;
    s32 code;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (code = NANDGetHomeDir(homedir), code == NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            code = NAND_CODE_FATAL;
            break;
        }
    }
    wp->code = code;
    wp->flag &= ~NAND_FLAG_Waiting;
}

static void nand_change_dir(const char * dir)
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (NANDChangeDirAsync(dir, genericCallback, &wp->commandBlock) == NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}

static void nand_create(const char * path)
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (NANDCreateAsync(path, NAND_PERMISSION_READ_WRITE, 0, genericCallback,
                           &wp->commandBlock) == NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}

static void nand_delete(const char * path)
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (NANDDeleteAsync(path, genericCallback, &wp->commandBlock) == NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}

static void nand_open(const char * path, NANDFileInfo * fileInfo, u8 mode)
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (NANDSafeOpenAsync(path, fileInfo, mode, wp->openingBuffer, wp->openingBufferSize,
                             genericCallback, &wp->commandBlock) == NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}

static void nand_seek(NANDFileInfo * fileInfo, u32 offset, u8 mode)
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (NANDSeekAsync(fileInfo, offset, mode, genericCallback, &wp->commandBlock) ==
           NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}

static void nand_read(NANDFileInfo * fileInfo, void * data, u32 length)
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (NANDReadAsync(fileInfo, data, length, genericCallback, &wp->commandBlock) ==
           NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}

static void nand_write(NANDFileInfo * fileInfo, void * data, u32 length)
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (NANDWriteAsync(fileInfo, data, length, genericCallback, &wp->commandBlock) ==
           NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}

static void nand_close(NANDFileInfo * fileInfo)
{
    s32 tries;

    wp->flag |= NAND_FLAG_Waiting;
    tries = 0;
    while (NANDSafeCloseAsync(fileInfo, genericCallback, &wp->commandBlock) == NAND_CODE_BUSY)
    {
        if (++tries > NAND_ATTEMPTS_MAX)
        {
            wp->code = NAND_CODE_FATAL;
            wp->flag &= ~NAND_FLAG_Waiting;
            break;
        }
    }
}
}
