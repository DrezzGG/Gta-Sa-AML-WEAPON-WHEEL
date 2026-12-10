#pragma once

#include <array>
#include "radial_asset_path.h"

constexpr int RADIAL_ASSET_COUNT = 10;

struct RadialAssetEntry
{
    std::string path;
    unsigned int textureId = 0;
    bool loaded = false;
};

struct RadialAssetManager
{
    RadialAssetEntry wheel;
    RadialAssetEntry wheelPart;
    RadialAssetEntry selection;

    std::array<RadialAssetEntry, RADIAL_ASSET_COUNT> slots{};

    void SetBaseAssets()
    {
        wheel.path = RadialAssetPath::WHEEL_IMAGE;
        wheelPart.path = RadialAssetPath::WHEEL_PART;
        selection.path = RadialAssetPath::WHEEL_SELECTION;
    }

    void Reset()
    {
        wheel = {};
        wheelPart = {};
        selection = {};

        for (auto& slot : slots)
            slot = {};
    }

    bool IsReady() const
    {
        return wheel.loaded &&
               wheelPart.loaded &&
               selection.loaded;
    }
};

inline RadialAssetManager g_RadialAssets{};
