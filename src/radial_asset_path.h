#pragma once

#include <string>

namespace RadialAssetPath
{
    constexpr const char* WEAPON_DIRECTORY =
        "files/drezz/WW/";

    constexpr const char* WHEEL_IMAGE =
        "files/drezz/WW/gun_wheel.png";

    constexpr const char* WHEEL_PART =
        "files/drezz/WW/wheel_part.png";

    constexpr const char* WHEEL_SELECTION =
        "files/drezz/WW/wheel_selectg.png";

    inline std::string WeaponIcon(const char* filename)
    {
        if (!filename || !*filename)
            return {};

        return std::string(WEAPON_DIRECTORY) + filename;
    }
}
