#pragma once

#include <algorithm>

struct RadialScreen
{
    float width = 0.0f;
    float height = 0.0f;

    void SetSize(float screenWidth, float screenHeight)
    {
        width = std::max(0.0f, screenWidth);
        height = std::max(0.0f, screenHeight);
    }

    float X(float percent) const
    {
        return width * percent / 100.0f;
    }

    float Y(float percent) const
    {
        return height * percent / 100.0f;
    }

    float Scale(float percent) const
    {
        return std::min(width, height) * percent / 100.0f;
    }
};
