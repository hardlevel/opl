/*
  Minimal OPL build for PS1 testing
  Copyright 2024
*/

#include "include/opl.h"
#include "include/ioman.h"
#include "include/system.h"
#include "include/config.h"
#include "include/util.h"
#include "include/supportbase.h"
#include "include/bdmsupport.h"
#include "include/ethsupport.h"
#include "include/hddsupport.h"
#include "include/appsupport.h"
#include "include/xparam.h"

#include <stdio.h>
#include <kernel.h>
#include <unistd.h>

#ifdef __DEBUG
#include "include/debug.h"
#define LOG_INIT() \
    do {           \
    } while (0)
#define LOG_ENABLE() ioPutRequest(IO_CUSTOM_SIMPLEACTION, &debugSetActive)
#else
#define LOG_INIT() \
    do {           \
    } while (0)
#define LOG_ENABLE() \
    do {             \
    } while (0)
#endif

// Forward declarations for functions from opl.c
static void setDefaults(void);
static int checkLoadConfigBDM(int types);
static int checkLoadConfigHDD(int types);
static void initAllSupport(int force_reinit);
static void reset(void);
static void clearIOModuleT(opl_io_module_t *mod);

// Support modules array (from opl.c)
static opl_io_module_t list_support[MODE_COUNT];

// Global variables
static int frameCounter;

// Minimal init function (adapted from opl.c)
static void miniInit(int mode)
{
    int ret;

    setDefaults();
    configInit(NULL);

    ioInit();
    LOG_ENABLE();

    if (mode == BDM_MODE) {
        bdmInitSemaphore();

        // Force load iLink & mx4sio modules.. we aren't using the gui so this is fine.
        gEnableILK = 1;
        gEnableMX4SIO = 1;
        gEnableBdmHDD = 1;
        bdmLoadModules();

    } else if (mode == HDD_MODE) {
        hddLoadModules();
        hddLoadSupportModules();
    }

    InitConsoleRegionData();

    ret = configReadMulti(CONFIG_ALL);
    if (CONFIG_ALL & CONFIG_OPL) {
        if (!(ret & CONFIG_OPL)) {
            if (mode == BDM_MODE)
                ret = checkLoadConfigBDM(CONFIG_ALL);
            else if (mode == HDD_MODE)
                ret = checkLoadConfigHDD(CONFIG_ALL);
        }

        if (ret & CONFIG_OPL) {
            config_set_t *configOPL = configGetByType(CONFIG_OPL);

            configGetInt(configOPL, CONFIG_OPL_PS2LOGO, &gPS2Logo);
            configGetStrCopy(configOPL, CONFIG_OPL_EXIT_PATH, gExitPath, sizeof(gExitPath));
            configGetInt(configOPL, CONFIG_OPL_HDD_SPINDOWN, &gHDDSpindown);
            if (mode == BDM_MODE) {
                configGetStrCopy(configOPL, CONFIG_OPL_BDM_PREFIX, gBDMPrefix, sizeof(gBDMPrefix));
                configGetInt(configOPL, CONFIG_OPL_BDM_CACHE, &bdmCacheSize);
            } else if (mode == HDD_MODE)
                configGetInt(configOPL, CONFIG_OPL_HDD_CACHE, &hddCacheSize);
        }
    }
}

// Test PS1 functionality
static void testPS1Functionality(void)
{
    printf("OPL Minimal PS1 Test Build\n");
    printf("Testing PS1 game detection and launching...\n");

    // Initialize support for different devices
    initAllSupport(1);

    // Test BDM (USB) support
    if (list_support[BDM_MODE].support) {
        printf("BDM support initialized\n");

        // Try to scan for games
        int count = list_support[BDM_MODE].support->itemUpdate(list_support[BDM_MODE].support);
        printf("Found %d games on BDM\n", count);

        // Look for PS1 games
        for (int i = 0; i < count; i++) {
            const char *name = list_support[BDM_MODE].support->itemGetName(list_support[BDM_MODE].support, i);
            const char *startup = list_support[BDM_MODE].support->itemGetStartup(list_support[BDM_MODE].support, i);
            base_game_info_t *game = (base_game_info_t *)list_support[BDM_MODE].support->itemGet(list_support[BDM_MODE].support, i);
            
            if (game && game->format == GAME_FORMAT_PS1) {
                printf("Found PS1 game: %s (startup: %s)\n", name, startup);

                // Try to launch the first PS1 game found
                config_set_t *configSet = configAlloc(0, NULL, NULL);
                printf("Attempting to launch PS1 game...\n");
                bdmLaunchGame(list_support[BDM_MODE].support, i, configSet);
                break;
            }
        }
    } else {
        printf("BDM support not available\n");
    }

    printf("PS1 test completed\n");
}

int main(int argc, char *argv[])
{
    LOG_INIT();
    printf("OPL Minimal PS1 Test Build starting...\n");

    // Basic initialization
    reset();
    ResetDeckardXParams();

    // Use BDM mode for testing
    miniInit(BDM_MODE);

    // Test PS1 functionality
    testPS1Functionality();

    return 0;
}

// Implementation of missing functions from opl.c

static void setDefaults(void)
{
    for (int i = 0; i < MODE_COUNT; i++)
        clearIOModuleT(&list_support[i]);

    gAutoLaunchGame = NULL;
    gAutoLaunchBDMGame = NULL;
    gAutoLaunchDeviceData = NULL;
    gOPLPart[0] = '\0';
    gHDDPrefix = "pfs0:";
    gBaseMCDir = "mc?:OPL";

    bdmCacheSize = 16;
    hddCacheSize = 8;
    smbCacheSize = 16;

    ps2_ip_use_dhcp = 1;
    gETHOpMode = ETH_OP_MODE_AUTO;
    gPCShareAddressIsNetBIOS = 1;
    gPCShareNBAddress[0] = '\0';
    ps2_ip[0] = 192;
    ps2_ip[1] = 168;
    ps2_ip[2] = 0;
    ps2_ip[3] = 10;
    ps2_netmask[0] = 255;
    ps2_netmask[1] = 255;
    ps2_netmask[2] = 255;
    ps2_netmask[3] = 0;
    ps2_gateway[0] = 192;
    ps2_gateway[1] = 168;
    ps2_gateway[2] = 0;
    ps2_gateway[3] = 1;
    pc_ip[0] = 192;
    pc_ip[1] = 168;
    pc_ip[2] = 0;
    pc_ip[3] = 2;
    ps2_dns[0] = 192;
    ps2_dns[1] = 168;
    ps2_dns[2] = 0;
    ps2_dns[3] = 1;
    gPCPort = 445;
    gPCShareName[0] = '\0';
    gPCUserName[0] = '\0';
    gPCPassword[0] = '\0';
    gSMBVersion = 1; // Default to SMB1
    gNetworkStartup = ERROR_ETH_NOT_STARTED;
    gHDDSpindown = 20;
    gScrollSpeed = 1;
    gExitPath[0] = '\0';
    gDefaultDevice = APP_MODE;
    gAutosort = 1;
    gAutoRefresh = 0;
    gEnableDebug = 0;
    gPS2Logo = 0;
    gHDDGameListCache = 0;
    gEnableWrite = 0;
    gRememberLastPlayed = 0;
    gAutoStartLastPlayed = 9;
    gSelectButton = PAD_CIRCLE; // Default to Japan.
    gBDMPrefix[0] = '\0';
    gETHPrefix[0] = '\0';
    gEnableNotifications = 0;
    gEnableArt = 0;
    gWideScreen = 0;
    gEnableSFX = 0;
    gEnableBootSND = 0;
    gEnableBGM = 0;
    gSFXVolume = 80;
    gBootSndVolume = 80;
    gBGMVolume = 70;
    gDefaultBGMPath[0] = '\0';
    gXSensitivity = 1;
    gYSensitivity = 1;

    gBDMStartMode = START_MODE_DISABLED;
    gHDDStartMode = START_MODE_DISABLED;
    gETHStartMode = START_MODE_DISABLED;
    gAPPStartMode = START_MODE_DISABLED;

    gEnableILK = 0;
    gEnableMX4SIO = 0;
    gEnableBdmHDD = 0;

    frameCounter = 0;

    gVMode = 0;
    gXOff = 0;
    gYOff = 0;
    gOverscan = 0;

    setDefaultColors();

    // Last Played Auto Start
    KeyPressedOnce = 0;
    DisableCron = 1; // Auto Start Last Played counter disabled by default
    CronStart = 0;
    RemainSecs = 0;
}

static int checkLoadConfigBDM(int types)
{
    // Simplified implementation - just return 0 to indicate no config loaded
    return 0;
}

static int checkLoadConfigHDD(int types)
{
    // Simplified implementation - just return 0 to indicate no config loaded
    return 0;
}

static void initAllSupport(int force_reinit)
{
    // Initialize BDM support for testing
    bdmInit(NULL);
    printf("BDM support initialized\n");
}

static void reset(void)
{
    // Simplified reset - just initialize basic modules
    // This is a minimal implementation for testing
    printf("System reset called\n");
}

static void clearIOModuleT(opl_io_module_t *mod)
{
    mod->subMenu = NULL;
    mod->support = NULL;
    mod->menuItem.execCross = NULL;
    mod->menuItem.execCircle = NULL;
    mod->menuItem.execSquare = NULL;
    mod->menuItem.execTriangle = NULL;
    mod->menuItem.hints = NULL;
    mod->menuItem.icon_id = -1;
    mod->menuItem.current = NULL;
    mod->menuItem.submenu = NULL;
    mod->menuItem.pagestart = NULL;
    mod->menuItem.remindLast = 0;
    mod->menuItem.refresh = NULL;
    mod->menuItem.text = NULL;
    mod->menuItem.text_id = -1;
    mod->menuItem.userdata = NULL;
}