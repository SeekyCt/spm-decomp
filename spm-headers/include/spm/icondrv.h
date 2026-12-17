/*
    icondrv handles the display of icons such as items and buttons
    Icon entries are handled by names, which must be unique, instead of pointers to entries
*/

#pragma once

#include <common.h>
#include <spm/filemgr.h>
#include <wii/gx.h>
#include <wii/mtx.h>

CPP_WRAPPER(spm::icondrv)

USING(spm::filemgr::FileEntry)
USING(wii::gx::GXTexObj)
USING(wii::gx::GXColor)
USING(wii::mtx::Vec3)
USING(wii::mtx::Mtx34)

// TODO: port
#if !(defined SPM_JP0) && !(defined SPM_JP1) && !(defined SPM_KR0)
enum IconId
{
    ICON_BTN_WII_REMOTE, ///< [0x00]
    ICON_BTN_1_UP, ///< [0x01]
    ICON_BTN_1_DOWN, ///< [0x02]
    ICON_BTN_2_UP, ///< [0x03]
    ICON_BTN_2_DOWN, ///< [0x04]
    ICON_BTN_A_UP, ///< [0x05]
    ICON_BTN_A_DOWN, ///< [0x06]
    ICON_ARROW_GRAY, ///< [0x07]
    ICON_ARROW_RED, ///< [0x08]
    ICON_DPAD_NEUTRAL, ///< [0x09]
    ICON_BTN_A, ///< [0x0A]
    ICON_BTN_POWER, ///< [0x0B]
    ICON_BTN_HOME, ///< [0x0C]
    ICON_BTN_MINUS, ///< [0x0D]
    ICON_BTN_PLUS, ///< [0x0E]
    ICON_BTN_1, ///< [0x0F]
    ICON_BTN_2, ///< [0x10]
    /*
        0x11 - 0x24 are for action commands
    */
    ICON_DPAD_UP_PROMPT = 37, ///< [0x25]
    ICON_DPAD_DOWN_PROMPT, ///< [0x26]
    ICON_DPAD_LEFT_PROMPT, ///< [0x27]
    ICON_DPAD_RIGHT_PROMPT, ///< [0x28]
    ICON_DPAD_NEUTRAL_PROMPT, ///< [0x29]
    ICON_DPAD_UP_PROMPT_FLASH, ///< [0x2A]
    ICON_DPAD_DOWN_PROMPT_FLASH, ///< [0x2B]
    ICON_DPAD_LEFT_PROMPT_FLASH, ///< [0x2C]
    ICON_DPAD_RIGHT_PROMPT_FLASH, ///< [0x2D]
    ICON_BTN_1_PRESSING, ///< [0x2E]
    ICON_BTN_2_PRESSING, ///< [0x2F]
    ICON_BTN_A_PRESSING, ///< [0x30]
    ICON_PURE_HEART_RED, ///< [0x31]
    ICON_PURE_HEART_ORANGE, ///< [0x32]
    ICON_PURE_HEART_YELLOW, ///< [0x33]
    ICON_PURE_HEART_GREEN, ///< [0x34]
    ICON_PURE_HEART_CYAN, ///< [0x35]
    ICON_PURE_HEART_BLUE, ///< [0x36]
    ICON_PURE_HEART_PURPLE, ///< [0x37]
    ICON_PURE_HEART_WHITE, ///< [0x38]
    ICON_STG1_KEY, ///< [0x39]
    ICON_STG2_KEY, ///< [0x3A]
    ICON_STG3_KEY, ///< [0x3B]
    ICON_UNUSED_GRAY_KEY, ///< [0x3C]
    ICON_UNUSED_GRAY_KEY_NEGATIVE, ///< [0x3D]
    ICON_FISHBOWL_FULL, ///< [0x3E]
    ICON_FISHBOWL_EMPTY, ///< [0x3F]
    ICON_STG4_TREASURE_MAP, ///< [0x40]
    ICON_STG4_STAR_KEY, ///< [0x41]
    ICON_BLUE_CHOCO, ///< [0x42]
    ICON_RED_CHOCO, ///< [0x43]
    ICON_YELLOW_CHOCO, ///< [0x44]
    ICON_GREEN_CHOCO, ///< [0x45]
    ICON_PURPLE_CHOCO, ///< [0x46]
    ICON_WATER_TABLET, ///< [0x47]
    ICON_STONE_TABLET, ///< [0x48]
    ICON_FIRE_TABLET, ///< [0x49]
    ICON_STG5_KEY, ///< [0x4A]
    ICON_STG5_KEY_CARD, ///< [0x4B]
    ICON_FLORO_SPROUT, ///< [0x4C]
    ICON_DIET_BOOK, ///< [0x4D]
    ICON_STG7_KEY, ///< [0x4E]
    ICON_BLUE_APPLE, ///< [0x4F]
    ICON_ORANGE_APPLE, ///< [0x50]
    ICON_RED_APPLE, ///< [0x51]
    ICON_PINK_APPLE, ///< [0x52]
    ICON_BLACK_APPLE, ///< [0x53]
    ICON_STG7_KEY2, ///< [0x54]
    ICON_BLUE_ORB, ///< [0x55]
    ICON_YELLOW_ORB, ///< [0x56]
    ICON_RED_ORB, ///< [0x57]
    ICON_STG8_KEY, ///< [0x58]
    ICON_GOLDEN_APPLE, ///< [0x59]
    ICON_STG7_PEACH, ///< [0x5A]
    ICON_SPACE_HELMET, ///< [0x5B]
    ICON_STG4_DIMENSION_KEY, ///< [0x5C]
    ICON_MACHI_KEY, ///< [0x5D]
    ICON_CRYSTAL_BALL, ///< [0x5E]
    ICON_TRAINING_MACHINE, ///< [0x5F]
    ICON_YOU_KNOW_WHAT, ///< [0x60]
    ICON_PAPER, ///< [0x61]
    ICON_AUTOGRAPH, ///< [0x62]
    ICON_GOLDEN_CARD, ///< [0x63]
    ICON_MUSHROOM, ///< [0x64]
    ICON_SUPER_MUSHROOM, ///< [0x65]
    ICON_ULTRA_MUSHROOM, ///< [0x66]
    ICON_FAST_FLOWER, ///< [0x67]
    ICON_SLOW_FLOWER, ///< [0x68]
    ICON_COIN_FLOWER, ///< [0x69]
    ICON_MEGA_STAR, ///< [0x6A]
    ICON_PAL_PILLS, ///< [0x6B]
    ICON_FIRE_BURST, ///< [0x6C]
    ICON_ICE_STORM, ///< [0x6D]
    ICON_THUNDER_RAGE, ///< [0x6E]
    ICON_SHOOTING_STAR, ///< [0x6F]
    ICON_POW_BLOCK, ///< [0x70]
    ICON_SHELL_SHOCK, ///< [0x71]
    ICON_GOLD_BAR, ///< [0x72]
    ICON_GOLD_BAR_X3, ///< [0x73]
    ICON_BLOCK_BLOCK, ///< [0x74]
    ICON_COURAGE_SHELL, ///< [0x75]
    ICON_UNUSED_BOO_SHEET, ///< [0x76]
    ICON_MIGHTY_TONIC, ///< [0x77]
    ICON_VOLT_SHROOM, ///< [0x78]
    ICON_GHOST_SHROOM, ///< [0x79]
    ICON_SLEEPY_SHEEP, ///< [0x7A]
    ICON_STOPWATCH, ///< [0x7B]
    ICON_SHROOM_SHAKE, ///< [0x7C]
    ICON_SUPER_SHROOM_SHAKE, ///< [0x7D]
    ICON_ULTRA_SHROOM_SHAKE, ///< [0x7E]
    ICON_LONG_LAST_SHAKE, ///< [0x7F]
    ICON_DRIED_SHROOM, ///< [0x80]
    ICON_LIFE_SHROOM, ///< [0x81]
    ICON_RETURN_PIPE, ///< [0x82]
    ICON_MYSTERY_BOX, ///< [0x83]
    ICON_HP_PLUS, ///< [0x84]
    ICON_POWER_PLUS, ///< [0x85]
    ICON_CATCH_CARD, ///< [0x86]
    ICON_CATCH_CARD_SP, ///< [0x87]
    ICON_CAUGHT_CARD_COMMON, ///< [0x88]
    ICON_CAUGHT_CARD_SUPER, ///< [0x89]
    ICON_CAUGHT_CARD_SPECIAL, ///< [0x8A]
    ICON_TIPPI, ///< [0x8B]
    ICON_THOREAU, ///< [0x8C]
    ICON_BOOMER, ///< [0x8D]
    ICON_SLIM, ///< [0x8E]
    ICON_FLEEP, ///< [0x8F]
    ICON_DOTTIE, ///< [0x90]
    ICON_PICCOLO, ///< [0x91]
    ICON_CUDGE, ///< [0x92]
    ICON_THUDLEY, ///< [0x93]
    ICON_BARRY, ///< [0x94]
    ICON_DASHELL, ///< [0x95]
    ICON_CARRIE, ///< [0x96]
    ICON_COIN, ///< [0x97]
    ICON_MULTIPLY_BIG, ///< [0x98]
    ICON_MULTIPLY_SMALL, ///< [0x99]
    ICON_SLASH_BIG, ///< [0x9A]
    ICON_SLASH_SMALL, ///< [0x9B]
    ICON_0_BIG, ///< [0x9C]
    ICON_0_SMALL, ///< [0x9D]
    ICON_1_BIG, ///< [0x9E]
    ICON_1_SMALL, ///< [0x9F]
    ICON_2_BIG, ///< [0xA0]
    ICON_2_SMALL, ///< [0xA1]
    ICON_3_BIG, ///< [0xA2]
    ICON_3_SMALL, ///< [0xA3]
    ICON_4_BIG, ///< [0xA4]
    ICON_4_SMALL, ///< [0xA5]
    ICON_5_BIG, ///< [0xA6]
    ICON_5_SMALL, ///< [0xA7]
    ICON_6_BIG, ///< [0xA8]
    ICON_6_SMALL, ///< [0xA9]
    ICON_7_BIG, ///< [0xAA]
    ICON_7_SMALL, ///< [0xAB]
    ICON_8_BIG, ///< [0xAC]
    ICON_8_SMALL, ///< [0xAD]
    ICON_9_BIG, ///< [0xAE]
    ICON_9_SMALL, ///< [0xAF]
    ICON_PLUS, ///< [0xB0]
    ICON_MINUS, ///< [0xB1]
    ICON_FINGER_POINT_VERTICAL, ///< [0xB2]
    ICON_FINGER_POINT_HORIZONTAL, ///< [0xB3]
#if defined(SPM_EU0) || defined(SPM_EU1)
    ICON_HUD_HP_JP, ///< [0xB4]
    ICON_HUD_HP_US, ///< [0xB5]
    ICON_HUD_HP_DE, ///< [0xB6] KP
    ICON_HUD_HP_FR, ///< [0xB7] PC
    ICON_HUD_HP_SP, ///< [0xB8] PC
    ICON_HUD_HP_IT, ///< [0xB9] PV
    ICON_HUD_SCORE_JP, ///< [0xBA]
    ICON_HUD_SCORE_US, ///< [0xBB]
    ICON_HUD_SCORE_DE, ///< [0xBC] Punkte
    ICON_HUD_SCORE_FR, ///< [0xBD] Score
    ICON_HUD_SCORE_SP, ///< [0xBE] Puntos
    ICON_HUD_SCORE_IT, ///< [0xBF] Punti
    ICON_HUD_COINS_JP, ///< [0xC0]
    ICON_HUD_COINS_US, ///< [0xC1]
    ICON_HUD_COINS_DE, ///< [0xC2] Muenzen
    ICON_HUD_COINS_FR, ///< [0xC3] Pie`ces
    ICON_HUD_COINS_SP, ///< [0xC4] Monedas
    ICON_HUD_COINS_IT, ///< [0xC5] Monete
#else
    ICON_HUD_HP,
    ICON_HUD_SCORE_JP,
    ICON_HUD_COINS_JP,
    ICON_HUD_SCORE_US,
    ICON_HUD_COINS_US,
#endif
    ICON_UNK_WIDE_GRAY_BOX, ///< [0xC6]
    ICON_UNK_SMALL_GRAY_SQUARE, ///< [0xC7]
    ICON_UNK_SMALL_MAGENTA_SQUARE, ///< [0xC8]
    ICON_UNK_SMALL_RED_SQUARE, ///< [0xC9]
    ICON_UNK_SMALL_RED_ORANGE_SQUARE, ///< [0xCA]
    ICON_UNK_SMALL_ORANGE_SQUARE, ///< [0xCB]
    ICON_UNK_SMALL_ORANGE_YELLOW_SQUARE, ///< [0xCC]
    ICON_UNK_SMALL_YELLOW_SQUARE, ///< [0xCD]
    ICON_UNK_SMALL_GREEN_SQUARE, ///< [0xCE]
    ICON_UNK_SMALL_CYAN_SQUARE, ///< [0xCF]
    ICON_UNK_SMALL_BLUE_SQUARE, ///< [0xD0]
    ICON_UNK_SMALL_PURPLE_SQUARE, ///< [0xD1]
    ICON_POISON_SHROOM, ///< [0xD2]
    ICON_SLIMY_SHROOM, ///< [0xD3]
    ICON_GRADUAL_SYRUP, ///< [0xD4]
    ICON_DAYZEE_SYRUP, ///< [0xD5]
    ICON_PEACHY_PEACH, ///< [0xD6]
    ICON_KEEL_MANGO, ///< [0xD7]
    ICON_PRIMORDIAL_FRUIT, ///< [0xD8]
    ICON_GOLDEN_LEAF, ///< [0xD9]
    ICON_TURTLEY_LEAF, ///< [0xDA]
    ICON_CAKE_MIX, ///< [0xDB]
    ICON_WHACKA_BUMP, ///< [0xDC]
    ICON_HORSETAIL, ///< [0xDD]
    ICON_FRESH_PASTA_BUNCH, ///< [0xDE]
    ICON_HOT_SAUCE, ///< [0xDF]
    ICON_INKY_SAUCE, ///< [0xE0]
    ICON_DAYZEE_TEAR, ///< [0xE1]
    ICON_SAP_SOUP, ///< [0xE2]
    ICON_SLIMY_EXTRACT, ///< [0xE3]
    ICON_BONE_IN_CUT, ///< [0xE4]
    ICON_FRIED_SHROOM_DISH, ///< [0xE5]
    ICON_ROAST_SHROOM_DISH, ///< [0xE6]
    ICON_SHROOM_STEAK, ///< [0xE7]
    ICON_HONEY_SHROOM, ///< [0xE8]
    ICON_HONEY_SUPER, ///< [0xE9]
    ICON_SHROOM_BROTH, ///< [0xEA]
    ICON_MUSHROOM_CREPE, ///< [0xEB]
    ICON_SHROOM_CAKE, ///< [0xEC]
    ICON_CHOCOLATE_CAKE, ///< [0xED]
    ICON_HEARTFUL_CAKE, ///< [0xEE]
    ICON_MOUSSE, ///< [0xEF]
    ICON_PEACH_TART, ///< [0xF0]
    ICON_HORSETAIL_TART, ///< [0xF1]
    ICON_SWEET_COOKIE_SNACK, ///< [0xF2]
    ICON_KOOPA_DUMPLING, ///< [0xF3]
    ICON_SAP_MUFFIN, ///< [0xF4]
    ICON_TOWN_SPECIAL, ///< [0xF5]
    ICON_MANGO_PUDDING, ///< [0xF6]
    ICON_LOVE_PUDDING, ///< [0xF7]
    ICON_COUPLES_CAKE, ///< [0xF8]
    ICON_FRUIT_PARFAIT, ///< [0xF9]
    ICON_SNOW_CONE, ///< [0xFA]
    ICON_SNOW_BUNNY, ///< [0xFB]
    ICON_BERRY_SNOW_BUNNY, ///< [0xFC]
    ICON_HONEY_CANDY, ///< [0xFD]
    ICON_ELECTRO_POP, ///< [0xFE]
    ICON_HERB_TEA, ///< [0xFF]
    ICON_KOOPA_TEA, ///< [0x100]
    ICON_SPAGHETTI_PLATE, ///< [0x101]
    ICON_SPICY_PASTA_DISH, ///< [0x102]
    ICON_INK_PASTA_DISH, ///< [0x103]
    ICON_KOOPASTA_DISH, ///< [0x104]
    ICON_LOVE_NOODLE_DISH, ///< [0x105]
    ICON_FRIED_EGG, ///< [0x106]
    ICON_EGG_BOMB, ///< [0x107]
    ICON_DYLLIS_DYNAMITE, ///< [0x108]
    ICON_SPIT_ROAST, ///< [0x109]
    ICON_METEOR_MEAL, ///< [0x10A]
    ICON_OMELETTE_PLATE, ///< [0x10B]
    ICON_SPICY_SOUP, ///< [0x10C]
    ICON_HOT_DOG, ///< [0x10D]
    ICON_HEALTHY_SALAD, ///< [0x10E]
    ICON_DYLLIS_DINNER, ///< [0x10F]
    ICON_DYLLIS_SPECIAL, ///< [0x110]
    ICON_DYLLIS_DELUXE, ///< [0x111]
    ICON_SPACE_FOOD, ///< [0x112]
    ICON_EMERGENCY_RATION, ///< [0x113]
    ICON_DANGEROUS_DELIGHT, ///< [0x114]
    ICON_TRIAL_STEW, ///< [0x115]
    ICON_MISTAKE, ///< [0x116]
    ICON_MISTAKE_PURPLE, ///< [0x117]
    ICON_FRESH_VEGGIE, ///< [0x118]
    ICON_SMELLY_HERB, ///< [0x119]
    ICON_HONEY_JAR, ///< [0x11A]
    ICON_POWER_STEAK, ///< [0x11B]
    ICON_BIG_EGG, ///< [0x11C]
    ICON_MILD_COCOA_BEAN, ///< [0x11D]
    ICON_WARM_COCOA, ///< [0x11E]
    ICON_ODD_DINNER, ///< [0x11F]
    ICON_INKY_SOUP, ///< [0x120]
    ICON_GINGERBREAD_HOUSE, ///< [0x121]
    ICON_VOLCANO_SHROOM, ///< [0x122]
    ICON_KOOPA_PILAF, ///< [0x123]
    ICON_SPICY_DINNER, ///< [0x124]
    ICON_SHROOM_PUDDING, ///< [0x125]
    ICON_HEAVY_MEAL, ///< [0x126]
    ICON_PRIMORDIAL_DINNER, ///< [0x127]
    ICON_GORGEOUS_STEAK, ///< [0x128]
    ICON_GOLDEN_MEAL, ///< [0x129]
    ICON_LUXURIOUS_SET, ///< [0x12A]
    ICON_ROAST_WHACKA_BUMP, ///< [0x12B]
    ICON_DYLLIS_BREAKFAST, ///< [0x12C]
    ICON_DYLLIS_LUNCH, ///< [0x12D]
    ICON_SKY_JUICE, ///< [0x12E]
    ICON_STAMINA_JUICE, ///< [0x12F]
    ICON_CHOCO_PASTA_DISH, ///< [0x130]
    ICON_SHROOM_DELICACY, ///< [0x131]
    ICON_ROAST_HORSETAIL, ///< [0x132]
    ICON_SAP_SYRUP, ///< [0x133]
    ICON_HAMBURGER, ///< [0x134]
    ICON_PEACH_JUICE, ///< [0x135]
    ICON_STANDARD_CHOCOLATE, ///< [0x136]
    ICON_FRUITY_CAKE, ///< [0x137]
    ICON_FRUITY_HAMBURGER, ///< [0x138]
    ICON_FRUITY_PUNCH, ///< [0x139]
    ICON_FRUITY_SHROOM, ///< [0x13A]
    ICON_BLOCK_MEAL, ///< [0x13B]
    ICON_VEGGIE_SET, ///< [0x13C]
    ICON_WEIRD_EXTRACT, ///< [0x13D]
    ICON_AWESOME_SNACK, ///< [0x13E]
    ICON_MANGO_JUICE, ///< [0x13F]
    ICON_MEAT_PASTA_DISH, ///< [0x140]
    ICON_MIXED_SHAKE, ///< [0x141]
    ICON_MIRACLE_DINNER, ///< [0x142]
    ICON_MEGATON_DINNER, ///< [0x143]
    ICON_LOVELY_CHOCOLATE, ///< [0x144]
    ICON_CURSOR, ///< [0x145]
    ICON_UNK_ORANGE_THING, ///< [0x146]
    ICON_MAPS_RED_X, ///< [0x147]
    ICON_MAP1, ///< [0x148]
    ICON_MAP2, ///< [0x149]
    ICON_MAP3, ///< [0x14A]
    ICON_MAP4, ///< [0x14B]
    ICON_UNK_SMALL_RED_CURSOR, ///< [0x14C]
    ICON_C_STICK, ///< [0x14D]
    ICON_POINTING_ARROW, ///< [0x14E]
    ICON_STATUS_POISON, ///< [0x14F]
    ICON_STATUS_FLIPPED, ///< [0x150]
    ICON_STATUS_DEJUMPED, ///< [0x151]
    ICON_STATUS_SLOW, ///< [0x152]
    ICON_STATUS_NO_SKILLS, ///< [0x153]
    ICON_UNK_WHITE_ROUNDED_SQUARE, ///< [0x154]
    ICON_STAR_MEDAL, ///< [0x155]
    ICON_GOLD_MEDAL, ///< [0x156]
    ICON_HUD_RUBIES_JP, ///< [0x157]
    ICON_HUD_RUBIES_US, ///< [0x158]
#if defined(SPM_EU0) || defined(SPM_EU1)
    ICON_HUD_RUBIES_DE, ///< [0x159]
    ICON_HUD_RUBIES_FR, ///< [0x15A]
    ICON_HUD_RUBIES_SP, ///< [0x15B]
    ICON_HUD_RUBIES_IT, ///< [0x15C]
#endif
    ICON_COLON, ///< [0x15D]
    ICON_HUD_CLOCK, ///< [0x15E]
    ICON_2_PROMPT, ///< [0x15F]
    ICON_MSG_RPG_STAR, ///< [0x160]
    ICON_UNK_DATE_HEART, ///< [0x161]
    ICON_UNK_DATE_CAT, ///< [0x162]
    ICON_COOKING_DISK_Y, ///< [0x163]
    ICON_COOKING_DISK_R, ///< [0x164]
    ICON_COOKING_DISK_B, ///< [0x165]
    ICON_COOKING_DISK_G, ///< [0x166]
    ICON_COOKING_DISK_W, ///< [0x167]
    ICON_COOKING_DISK_PI, ///< [0x168]
    ICON_COOKING_DISK_PU, ///< [0x169]
    ICON_MARIO, ///< [0x16A]
    ICON_PEACH, ///< [0x16B]
    ICON_BOWSER, ///< [0x16C]
    ICON_LUIGI, ///< [0x16D]
    ICON_ROOMDISP_STATIC, ///< [0x16E]
    ICON_ROOMDISP_SIDE, ///< [0x16F]
    ICON_ROOMDISP_EDGES, ///< [0x170]
    ICON_ROOMDISP_SPECIAL_FRAME, ///< [0x171]
    ICON_ROOMDISP_SPECIAL_FRAME2, ///< [0x172]
    ICON_POINTS_JP, ///< [0x173]
    ICON_TIME_JP, ///< [0x174]
    ICON_ROUND_JP, ///< [0x175]
    ICON_REMAINING_JP, ///< [0x176]
    ICON_POINTS_US, ///< [0x177]
    ICON_TIME_US, ///< [0x178]
    ICON_ROUND_US, ///< [0x179]
    ICON_REMAINING_US, ///< [0x17A]
#if defined(SPM_EU0) || defined(SPM_EU1)
    ICON_POINTS_DE, ///< [0x17B]
    ICON_TIME_DE, ///< [0x17C]
    ICON_ROUND_DE, ///< [0x17D]
    ICON_REMAINING_DE, ///< [0x17E]
    ICON_POINTS_FR, ///< [0x17F]
    ICON_TIME_FR, ///< [0x180]
    ICON_ROUND_FR, ///< [0x181]
    ICON_REMAINING_FR, ///< [0x182]
    ICON_POINTS_SP, ///< [0x183]
    ICON_TIME_SP, ///< [0x184]
    ICON_ROUND_SP, ///< [0x185]
    ICON_REMAINING_SP, ///< [0x186]
    ICON_POINTS_IT, ///< [0x187]
    ICON_TIME_IT, ///< [0x188]
    ICON_ROUND_IT, ///< [0x189]
    ICON_REMAINING_IT, ///< [0x18A]
#endif
    ICON_FLIPSIDE_TOKEN, ///< [0x18B]
    ICON_HUD_FLIPSIDE_TOKENS_JP, ///< [0x18C]
    ICON_HUD_FLIPSIDE_TOKENS_US, ///< [0x18D]
#if defined(SPM_EU0) || defined(SPM_EU1)
    ICON_HUD_FLIPSIDE_TOKENS_DE, ///< [0x18E]
    ICON_HUD_FLIPSIDE_TOKENS_FR, ///< [0x18F]
    ICON_HUD_FLIPSIDE_TOKENS_SP, ///< [0x190]
    ICON_HUD_FLIPSIDE_TOKENS_IT, ///< [0x191]
#endif
    ICON_UNK_BLACK_ROUNDED_BOX, ///< [0x192]
    ICON_UNK_WHITE_ROUNDED_SQUARE2, ///< [0x193]
    ICON_UNK_SMALL_BLACK_ROUNDED_BOX, ///< [0x194]
    ICON_UNK_SMALL_WHITE_ROUNDED_SQUARE, ///< [0x195]
    ICON_UNK_SMALL_BLACK_BOX, ///< [0x196]
    ICON_UNK_SMALL_WHITE_SQUARE, ///< [0x197]
    ICON_UNK_BLACK_ROUNDED_BOX2, ///< [0x198]
    ICON_UNK_WHITE_ROUNDED_SQUARE3, ///< [0x199]
    ICON_MANSION_PATROL_CROSSHAIR, ///< [0x19A]
    ICON_MANSION_PATROL_RED_X, ///< [0x19B]
    ICON_MG_MARIO_LIVES, ///< [0x19C]
    ICON_MG_LUIGI_LIVES, ///< [0x19D]
    ICON_MG_PEACH_LIVES, ///< [0x19E]
    ICON_MG_BOWSER_LIVES, ///< [0x19F]
#if defined(SPM_US0) || defined(SPM_US1) || defined(SPM_US2)
    ICON_UNK_PINK_CIRCLE,
    ICON_UNK_BLUE_CIRCLE,
#endif
    ICON_FORGET_ME_NOT_CARD_BACK, ///< [0x1A0]
    ICON_FORGET_ME_NOT_CARD_OCHUNKS, ///< [0x1A1]
    ICON_FORGET_ME_NOT_CARD_NASTASIA, ///< [0x1A2]
    ICON_FORGET_ME_NOT_CARD_BLECK, ///< [0x1A3]
    ICON_FORGET_ME_NOT_CARD_DIMENTIO, ///< [0x1A4]
    ICON_FORGET_ME_NOT_CARD_MIMI, ///< [0x1A5]
    ICON_FORGET_ME_NOT_CARD_TIPPI, ///< [0x1A6]
    ICON_FORGET_ME_NOT_CARD_MERLUVLEE, ///< [0x1A7]
    ICON_FORGET_ME_NOT_CARD_MERLON, ///< [0x1A8]
    ICON_FORGET_ME_NOT_CARD_BESTOVIUS, ///< [0x1A9]
    ICON_FORGET_ME_NOT_CARD_PEACH, ///< [0x1AA]
    ICON_FORGET_ME_NOT_CARD_MARIO, ///< [0x1AB]
    ICON_FORGET_ME_NOT_CARD_LUIGI, ///< [0x1AC]
    ICON_FORGET_ME_NOT_CARD_BOWSER, ///< [0x1AD]
    ICON_FORGET_ME_NOT_CARD_MUSHROOM, ///< [0x1AE]
    ICON_FORGET_ME_NOT_CARD_GHOST_SHROOM, ///< [0x1AF]
    ICON_FORGET_ME_NOT_CARD_STAR, ///< [0x1B0]
    ICON_MSG_MERLUMINA, ///< [0x1B1]
    ICON_HUD_PLUS_BAR, ///< [0x1B2]
    ICON_HUD_MINUS_BAR, ///< [0x1B3]
    ICON_DPAD_DOWN_SMALL ///< [0x1B4]
};
#endif

#define MAX_ICONOBJ_NAME 16

typedef struct
{
    u16 texId; ///< [0x0]
    u16 frames; ///< [0x2]
} WiconEntryStage;
SIZE_ASSERT(WiconEntryStage, 0x4)

typedef struct
{
    u32 flags; ///< [0x0]
    Vec3 position; ///< [0x4]
    f32 scale; ///< [0x10]
    Vec3 rotation; ///< [0x14]
    GXColor colour; ///< [0x20]
    char name[MAX_ICONOBJ_NAME]; ///< [0x24]
    s16 iconId; ///< [0x34]
    u8 unknown_0x36[0x38 - 0x36]; ///< [0x36]
    s32 offscreenId; ///< [0x38]
    u8 unknown_0x3c[0x3f - 0x3c]; ///< [0x3C]
    u8 alpha; ///< [0x3F]
    u16 texWidth; ///< [0x40]
    u16 texHeight; ///< [0x42]
    u16 stageCount; ///< [0x44]
    u16 curStageId; ///< [0x44]
    WiconEntryStage curStage; ///< [0x48]
} IconEntry;
SIZE_ASSERT(IconEntry, 0x4c)

typedef struct
{
    s32 num;  ///< [0x0] 0x100
    IconEntry * entries;  ///< [0x4] array of num
    FileEntry * wiconTpl;  ///< [0x8] wicon.tpl from dvd root
    FileEntry * wiconBin;  ///< [0xC] wicon.bin from dvd root
} IconWork;
SIZE_ASSERT(IconWork, 0x10)

DECOMP_STATIC(IconWork icondrv_work)
DECOMP_STATIC(IconWork * icondrv_wp)

/*
    Initialise data used by icon functions
*/
void iconInit();
void iconReInit();

/*
    Loads icon files if not loaded and displays icons
*/
void iconMain();

/*
    Set up an icon to be displayed
*/
void iconEntry(const char * name, s32 iconId);
void iconEntry2D(const char * name, s32 iconId);

/*
    Stops an icon being displayed
*/
void iconDelete(const char * name);

/*
    Renders an icon
*/
void iconDisp(s8 cameraId, IconEntry * entry);

UNKNOWN_FUNCTION(func_80072da0)

void iconDispGxAlpha(f32 scale, Vec3 * position, u32 flags, s32 iconId, u8 alpha);

/*
    Flags:
        16: seems to be required to display
         8: flip y
         4: flip x
        Others unknown
*/
void iconDispGx(f32 scale, const Vec3 * position, u32 flags, s32 iconId);

void iconDispGx2(Mtx34 param_1, Unk param_2, s32 iconId);
void iconDispGxCol(Mtx34 param_1, u32 flags, s32 iconId, GXColor color);
void iconGetTexObj(GXTexObj * dest, s32 iconId);
void iconGetTexObj2(GXTexObj * dest, s32 iconId, Unk param_3, Unk param_4);
void iconGetWidthHeight(s16 * width, s16 * height, s32 iconId);
void iconGX(Mtx34 param_1, IconEntry * entry);
IconEntry * iconNameToPtr(const char * name);
void iconSetPos(const char * name, f32 x, f32 y, f32 z);
void iconFlagOn(const char * name, u32 flag);
void iconFlagOff(const char * name, u32 flag);
void iconSetScale(const char * name, f32 scale);
void iconSetAlpha(const char * name, u8 alpha);
void iconNumberDispGx(Mtx34 param_1, s32 number, s32 keta, Unk param_4, void * param_5,
                      Unk param_6);

UNKNOWN_FUNCTION(func_80074f80)
UNKNOWN_FUNCTION(func_80074fe8)

CPP_WRAPPER_END()
