#pragma once

#include "radial_gl_texture.h"

#include <array>
#include <cstddef>

namespace RadialAssetRegistry {

enum class AssetId : unsigned int {
    GunWheel = 0,
    WheelPart,
    WheelSelect,
    WeaponIcons,
    Count
};

constexpr std::size_t ASSET_COUNT =
    static_cast<std::size_t>(AssetId::Count);

struct AssetEntry {
    RadialGLTexture::Texture texture{};
    bool loaded = false;
};

class Registry {
public:
    Registry() = default;

    Registry(const Registry&) = delete;
    Registry& operator=(const Registry&) = delete;

    bool Set(
        AssetId id,
        const RadialGLTexture::Texture& texture
    ) {
        const std::size_t index = static_cast<std::size_t>(id);

        if (index >= assets.size() || !texture.IsValid())
            return false;

        // Jangan daftarkan satu GL texture pada dua asset berbeda.
        for (std::size_t i = 0; i < assets.size(); ++i) {
            if (i != index &&
                assets[i].loaded &&
                assets[i].texture.id == texture.id) {
                return false;
            }
        }

        AssetEntry& entry = assets[index];

        if (entry.loaded && entry.texture.id != texture.id) {
            RadialGLTexture::Destroy(entry.texture);
        }

        entry.texture = texture;
        entry.loaded = true;

        return true;
    }

    const RadialGLTexture::Texture* Get(
        AssetId id
    ) const {
        const std::size_t index = static_cast<std::size_t>(id);

        if (index >= assets.size() || !assets[index].loaded)
            return nullptr;

        return &assets[index].texture;
    }

    void Clear() {
        for (auto& asset : assets) {
            if (!asset.loaded)
                continue;

            RadialGLTexture::Destroy(asset.texture);
            asset.loaded = false;
        }
    }

private:
    std::array<AssetEntry, ASSET_COUNT> assets{};
};

} // namespace RadialAssetRegistry
