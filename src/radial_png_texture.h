#pragma once

#include "radial_png_decoder.h"
#include "radial_gl_texture.h"

#include <cstdint>

namespace RadialPNGTexture {

inline RadialGLTexture::Texture LoadFromMemory(
    const uint8_t* data,
    int dataSize
) {
    RadialPNGDecoder::Image image =
        RadialPNGDecoder::Decode(data, dataSize);

    if (!image.IsValid())
        return {};

    RadialGLTexture::Texture texture =
        RadialGLTexture::CreateRGBA(
            image.width,
            image.height,
            image.pixels
        );

    image.Release();

    return texture;
}

} // namespace RadialPNGTexture
