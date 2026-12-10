#include <mod/amlmod.h>
#include <mod/logger.h>

#include "config.h"

#include <cstdio>

MYMOD(net.drezz.weaponwheel, Dzz Weapon Wheel, 0.1, DrezzGG)

ON_MOD_LOAD()
{
    logger->SetTag("DzzWheel");

    char configPath[512] = {};

    std::snprintf(
        configPath,
        sizeof(configPath),
        "%s/dzz_weapon_wheel.ini",
        aml->GetConfigPath()
    );

    LoadDzzConfig(configPath);

    logger->Info("Dzz Weapon Wheel loaded");
    logger->Info("Config: %s", configPath);
    logger->Info("Button enabled: %d", g_DzzConfig.button.enabled);
    logger->Info("Wheel enabled: %d", g_DzzConfig.wheel.enabled);
    logger->Info("Wheel slots: %d", g_DzzConfig.wheel.slots);
}
