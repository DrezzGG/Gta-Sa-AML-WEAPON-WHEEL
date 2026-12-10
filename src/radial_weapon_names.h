#pragma once

#include <array>
#include <string>

constexpr int DZZ_WEAPON_NAME_COUNT = 43;

struct WeaponNameEntry
{
    std::string key;
    std::string name;
    bool valid = false;
};

struct WeaponNameList
{
    std::array<WeaponNameEntry, DZZ_WEAPON_NAME_COUNT> entries{};
    int count = 0;

    void Clear()
    {
        entries = {};
        count = 0;
    }

    bool Add(const std::string& key, const std::string& name)
    {
        if (count >= DZZ_WEAPON_NAME_COUNT ||
            key.empty() || name.empty())
            return false;

        entries[count++] = {key, name, true};
        return true;
    }

    const WeaponNameEntry* Find(const std::string& key) const
    {
        for (int i = 0; i < count; ++i)
        {
            if (entries[i].valid && entries[i].key == key)
                return &entries[i];
        }

        return nullptr;
    }
};

inline WeaponNameList g_WeaponNames{};
