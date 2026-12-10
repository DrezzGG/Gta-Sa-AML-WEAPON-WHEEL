
#pragma once

#include "radial_gl_texture.h"

#include <array>
#include <string>

namespace RadialAssetRegistry {

enum class AssetId : unsigned int {
    GunWheel = 0,
    WheelPart,
    WheelSelect,
    WeaponIcons,
    Count
};

struct AssetEntry {
    RadialGLTexture::Texture texture;
    bool loaded = false;
};

class Registry {
public:
    bool Set(
        AssetId id,
        const RadialGLTexture::Texture& texture
    ) {
        const auto index = static_cast<size_t>(id);

        if (index >= assets.size() || !texture.IsValid())
            return false;

        assets[index].texture = texture;
        assets[index].loaded = true;

        return true;
    }

    const RadialGLTexture::Texture* Get(
        AssetId id
    ) const {
        const auto index = static_cast<size_t>(id);

        if (index >= assets.size() || !assets[index].loaded)
            return nullptr;

        return &assets[index].texture;
    }

    void Clear() {
        for (auto& asset : assets) {
            if (asset.loaded) {
                RadialGLTexture::Destroy(asset.texture);
                asset.loaded = false;
            }
        }
    }

private:
    std::array<
        AssetEntry,
        static_cast<size_t>(AssetId::Count)
    > assets{};
};

} // namespace Rad
ialAssetRegistry
