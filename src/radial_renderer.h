#pragma once

#include "radial_layout.h"
#include "radial_texture.h"
#include "radial_screen.h"

struct RadialDrawItem
{
    float x = 0.0f;
    float y = 0.0f;
    float size = 0.0f;
    float opacity = 1.0f;

    unsigned int textureId = 0;
    bool visible = false;
};

struct RadialRenderer
{
    RadialDrawItem wheel;
    RadialDrawItem selection;
    RadialDrawItem slots[RADIAL_LAYOUT_COUNT];

    void Reset()
    {
        wheel = {};
        selection = {};

        for (int i = 0; i < RADIAL_LAYOUT_COUNT; ++i)
            slots[i] = {};
    }
};
