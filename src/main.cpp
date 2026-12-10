#include <mod/amlmod.h>
#include <mod/#include <mod/amlmod.h>
#include <mod/logger.h>

#include "config.h"

#include <cstdio>

MYMOD(net.drezz.weaponwheel, Dzz Weapon Wheel, 0.1, DrezzGG)

ON_MOD_LOAD()
{
    logger->SetTag("DzzWheel");

    char configPath[512];

    std::snprintf(
        configPath,
        sizeof(configPath),
        "%s/dzz_weapon_wheel.ini",
        aml->GetConfigPath()
    );

    LoadDzzConfig(configPath);

    logger->Info("Dzz Weapon Wheel plugin loaded!");
    logger->Info("Config path: %s", configPath);
    logger->Info("Wheel slots: %d", g_DzzConfig.wheel.slots);
}.h>

MYMOD(net.drezz.weaponwheel, Dzz Weapon Wheel, 0.1, DrezzGG)

ON_MOD_LOAD()
{
    logger->SetTag("DzzWheel");
    logger->Info("Dzz Weapon Wheel plugin loaded!");
}
