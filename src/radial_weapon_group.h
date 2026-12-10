#pragma once

#include <array>
#include <cstddef>

constexpr int DZZ_RADIAL_GROUP_COUNT = 10;
constexpr int DZZ_MAX_WEAPONS_PER_GROUP = 16;

struct RadialWeaponGroup
{
    int weaponIds[DZZ_MAX_WEAPONS_PER_GROUP]{};
    int count = 0;
    int selectedWeapon = -1;

    bool AddWeapon(int weaponId)
    {
        if (count >= DZZ_MAX_WEAPONS_PER_GROUP)
            return false;

        weaponIds[count++] = weaponId;
        return true;
    }

    bool IsEmpty() const
    {
        return count == 0;
    }
};

struct RadialWeaponGroups
{
    std::array<RadialWeaponGroup, DZZ_RADIAL_GROUP_COUNT> groups{};

    void Clear()
    {
        groups = {};
    }
};

inline RadialWeaponGroups g_RadialWeaponGroups{};
