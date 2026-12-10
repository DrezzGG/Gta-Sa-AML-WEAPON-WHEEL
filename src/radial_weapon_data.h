#pragma once

struct RadialWeaponData
{
    int weaponId = -1;
    int slotIndex = -1;

    const char* name = nullptr;
    const char* icon = nullptr;

    bool available = false;
};

inline bool IsValidWeaponData(const RadialWeaponData& data)
{
    return data.weaponId >= 0 &&
           data.slotIndex >= 0 &&
           data.slotIndex < 10 &&
           data.name != nullptr &&
           data.icon != nullptr;
}
