
#pragma once

#include <GLES2/gl2.h>
#include <cstdint>

namespace RadialGLTexture {

struct Texture {
    GLuint id = 0;
    int width = 0;
    int height = 0;

    bool IsValid() const {
        return id != 0;
    }
};

inline Texture CreateRGBA(
    int width,
    int height,
    const uint8_t* pixels
) {
    Texture result;

    if (width <= 0 || height <= 0 || !pixels)
        return result;

    GLuint texture = 0;

    glGenTextures(1, &texture);
    if (!texture)
        return result;

    glBindTexture(GL_TEXTURE_2D, texture);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_CLAMP_TO_EDGE
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_CLAMP_TO_EDGE
    );

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        pixels
    );

    result.id = texture;
    result.width = width;
    result.height = height;

    return result;
}

inline void Destroy(Texture& texture) {
    if (texture.id) {
        glDeleteTextures(1, &texture.id);
    }

    texture.id = 0;
    texture.width = 0;
    texture.height = 0;
}

} // name
space RadialGLTexture
