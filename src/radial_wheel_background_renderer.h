
#pragma once

#include "radial_asset_registry.h"
#include "radial_gl_quad.h"

namespace RadialWheelBackgroundRenderer {

inline bool DrawTexture(
    GLuint program,
    const RadialAssetRegistry::Registry& registry,
    RadialAssetRegistry::AssetId asset,
    float centerX,
    float centerY,
    float width,
    float height,
    float opacity = 1.0f
) {
    const auto* texture = registry.Get(asset);

    if (!program || !texture || !texture->IsValid())
        return false;

    RadialGLQuad::Draw(
        program,
        texture->id,
        centerX - width * 0.5f,
        centerY - height * 0.5f,
        width,
        height,
        opacity
    );

    return true;
}

inline bool DrawWheel(
    GLuint program,
    const RadialAssetRegistry::Registry& registry,
    float centerX,
    float centerY,
    float size
) {
    return DrawTexture(
        program,
        registry,
        RadialAssetRegistry::AssetId::WheelPart,
        centerX,
        centerY,
        size,
        size
    );
}

} // namespace RadialWheelBackgroundRenderer
