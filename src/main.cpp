
#include <mod/amlmod.h>
#include <mod/logger.h>

#include "config.h"

#include <cstdio>

MYMOD(net.drezz.weaponwheel, Dzz Weapon Wheel, 0.1, DrezzGG)

static bool CreateDefaultConfig(const char* path)
{
    if (!path)
        return false;

    FILE* existing = std::fopen(path, "r");

    if (existing)
    {
        std::fclose(existing);
        return true;
    }

    FILE* file = std::fopen(path, "w");

    if (!file)
        return false;

    const char* defaults =
        "; Dzz Weapon Wheel Configuration\n"
        "; Position values use screen percentages (0-100).\n"
        "\n"
        "[BUTTON]\n"
        "enabled = 1\n"
        "position_x = 90.0\n"
        "position_y = 75.0\n"
        "size = 12.0\n"
        "opacity = 100\n"
        "\n"
        "[WHEEL]\n"
        "enabled = 1\n"
        "position_x = 50.0\n"
        "position_y = 50.0\n"
        "size = 65.0\n"
        "opacity = 100\n"
        "slots = 10\n";

    const bool success = std::fputs(defaults, file) >= 0;

    std::fclose(file);
    return success;
}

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

    if (CreateDefaultConfig(configPath))
        logger->Info("Configuration file ready");
    else
        logger->Error("Failed to create configuration file: %s", configPath);

    LoadDzzConfig(configPath);

    logger->Info("Dzz Weapon Wheel loaded");
    logger->Info("Config: %s", configPath);
    logger->Info("Button enabled: %d", g_DzzConfig.button.enabled);
    logger->Info("Wheel enabled: %d", g_DzzConfig.wheel.enabled);
    logger->Info("Wheel slots: %d", g_DzzConfig.wheel.slots);
}
