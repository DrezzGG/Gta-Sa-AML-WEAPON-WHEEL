#pragma once

#include <string>
#include <sstream>
#include <algorithm>
#include <cctype>

#include "radial_weapon_names.h"

inline std::string TrimWeaponText(const std::string& text)
{
    const auto first = text.find_first_not_of(" \t\r\n");

    if (first == std::string::npos)
        return "";

    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

inline bool ParseWeaponNameLine(
    const std::string& line,
    WeaponNameList& output)
{
    const size_t separator = line.find_first_of(" \t");

    if (separator == std::string::npos)
        return false;

    const std::string key =
        TrimWeaponText(line.substr(0, separator));

    const std::string name =
        TrimWeaponText(line.substr(separator + 1));

    if (key.empty() || name.empty())
        return false;

    if (key.rfind("WW_", 0) != 0)
        return false;

    return output.Add(key, name);
}
