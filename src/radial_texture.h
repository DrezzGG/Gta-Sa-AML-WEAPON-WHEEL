#pragma once

constexpr int RADIAL_TEXTURE_SLOT_COUNT = 10;

struct RadialTexture
{
    const char* path = nullptr;
    unsigned int textureId = 0;
    bool loaded = false;
};

struct RadialTextureSet
{
    RadialTexture wheel;
    RadialTexture selection;
    RadialTexture slots[RADIAL_TEXTURE_SLOT_COUNT];
};

inline void ResetRadialTexture(RadialTexture& texture)
{
    texture.textureId = 0;
    texture.loaded = false;
}
