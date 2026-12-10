#pragma once

#include <array>

constexpr int DZZ_WEAPON_ICON_SLOTS = 10;

struct WeaponIcon
{
    int weaponId = -1;
    const char* textureName = nullptr;
    bool available = false;
    bool loaded = false;
};

struct WeaponIconSet
{
    std::array<WeaponIcon, DZZ_WEAPON_ICON_SLOTS> slots{};

    void Clear()
    {
        for (auto& slot : slots)
            slot = {};
    }

    void Set(
        int index,
        int id,
        const char* texture)
    {
        if (index < 0 || index >= DZZ_WEAPON_ICON_SLOTS)
            return;

        slots[index].weaponId = id;
        slots[index].textureName = texture;
        slots[index].available = true;
    }
};

inline WeaponIconSet g_WeaponIcons{};
