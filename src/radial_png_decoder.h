
#pragma once

#define STBI_NO_STDIO
#define STBI_ONLY_PNG

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <cstdint>
#include <cstdlib>

namespace RadialPNGDecoder {

struct Image {
    uint8_t* pixels = nullptr;
    int width = 0;
    int height = 0;
    int channels = 0;

    bool IsValid() const {
        return pixels != nullptr &&
               width > 0 &&
               height > 0;
    }

    void Release() {
        if (pixels) {
            stbi_image_free(pixels);
        }

        pixels = nullptr;
        width = 0;
        height = 0;
        channels = 0;
    }
};

inline Image Decode(
    const uint8_t* data,
    int dataSize
) {
    Image image;

    if (!data || dataSize <= 0)
        return image;

    int originalChannels = 0;

    image.pixels = stbi_load_from_memory(
        data,
        dataSize,
        &image.width,
        &image.height,
        &originalChannels,
        4
    );

    if (!image.pixels) {
        image.width = 0;
        image.height = 0;
        return image;
    }

    image.channels = 4;
    return image;
}

} // namespace 
RadialPNGDecoder
