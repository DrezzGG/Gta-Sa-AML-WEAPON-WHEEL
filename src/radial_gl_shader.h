#pragma once

#include <GLES2/gl2.h>

namespace RadialGLShader
{
    static const char* VERTEX_SHADER = R"(
        attribute vec2 aPosition;
        attribute vec2 aTexCoord;

        varying vec2 vTexCoord;

        void main()
        {
            gl_Position = vec4(aPosition, 0.0, 1.0);
            vTexCoord = aTexCoord;
        }
    )";

    static const char* FRAGMENT_SHADER = R"(
        precision mediump float;

        uniform sampler2D uTexture;
        uniform float uOpacity;

        varying vec2 vTexCoord;

        void main()
        {
            vec4 color = texture2D(uTexture, vTexCoord);
            gl_FragColor = vec4(
                color.rgb,
                color.a * uOpacity
            );
        }
    )";

    inline GLuint Compile(GLenum type, const char* source)
    {
        GLuint shader = glCreateShader(type);

        if (!shader)
            return 0;

        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    inline GLuint CreateProgram()
    {
        GLuint vertex = Compile(
            GL_VERTEX_SHADER,
            VERTEX_SHADER
        );

        if (!vertex)
            return 0;

        GLuint fragment = Compile(
            GL_FRAGMENT_SHADER,
            FRAGMENT_SHADER
        );

        if (!fragment)
        {
            glDeleteShader(vertex);
            return 0;
        }

        GLuint program = glCreateProgram();

        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
        glLinkProgram(program);

        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);

        glDeleteShader(vertex);
        glDeleteShader(fragment);

        if (!success)
        {
            glDeleteProgram(program);
            return 0;
        }

        return program;
    }
}
