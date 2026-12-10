
#pragma once

#include <GLES2/gl2.h>

namespace RadialGLQuad {

struct Vertex {
    GLfloat x, y;
    GLfloat u, v;
};

// Posisi memakai koordinat Normalized Device Coordinates.
// x/y = sudut kiri atas, width/height = ukuran quad.
inline void Draw(
    GLuint program,
    GLuint texture,
    GLfloat x,
    GLfloat y,
    GLfloat width,
    GLfloat height,
    GLfloat opacity = 1.0f
) {
    if (!program || !texture) return;

    const Vertex vertices[] = {
        {x,          y,           0.0f, 0.0f},
        {x + width,  y,           1.0f, 0.0f},
        {x,          y + height,  0.0f, 1.0f},
        {x + width,  y + height,  1.0f, 1.0f}
    };

    const GLushort indices[] = {
        0, 1, 2,
        1, 3, 2
    };

    GLint position = glGetAttribLocation(program, "aPosition");
    GLint texCoord = glGetAttribLocation(program, "aTexCoord");

    if (position < 0 || texCoord < 0) return;

    glUseProgram(program);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    GLint sampler = glGetUniformLocation(program, "uTexture");
    GLint alpha = glGetUniformLocation(program, "uOpacity");

    if (sampler >= 0) glUniform1i(sampler, 0);
    if (alpha >= 0) glUniform1f(alpha, opacity);

    glEnableVertexAttribArray(position);
    glEnableVertexAttribArray(texCoord);

    glVertexAttribPointer(
        position, 2, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), &vertices[0].x
    );

    glVertexAttribPointer(
        texCoord, 2, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), &vertices[0].u
    );

    glDrawElements(
        GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices
    );

    glDisableVertexAttribArray(position);
    glDisableVertexAttribArray(texCoord);
}

} // nam
espace RadialGLQuad
