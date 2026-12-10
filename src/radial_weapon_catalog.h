#pragma once

constexpr int DZZ_WEAPON_CATALOG_SIZE = 43;

struct WeaponCatalogEntry
{
    int weaponId = -1;
    int groupIndex = -1;

    const char* name = nullptr;
    const char* iconFile = nullptr;

    bool valid = false;
};

struct WeaponCatalog
{
    WeaponCatalogEntry entries[DZZ_WEAPON_CATALOG_SIZE]{};
    int count = 0;

    void Clear()
    {
        for (auto& entry : entries)
            entry = {};

        count = 0;
    }

    bool Add(const WeaponCatalogEntry& entry)
    {
        if (count >= DZZ_WEAPON_CATALOG_SIZE)
            return false;

        entries[count++] = entry;
        return true;
    }
};

inline WeaponCatalog g_WeaponCatalog{};
