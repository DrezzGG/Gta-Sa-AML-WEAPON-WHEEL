#pragma once

#include <algorithm>

struct RadialAnimation
{
    float progress = 0.0f;
    float speed = 5.0f;
    bool opening = false;

    void Open()
    {
        opening = true;
    }

    void Close()
    {
        opening = false;
    }

    void Update(float deltaTime)
    {
        const float step = std::max(0.0f, deltaTime) * speed;

        if (opening)
            progress = std::min(1.0f, progress + step);
        else
            progress = std::max(0.0f, progress - step);
    }

    bool IsVisible() const
    {
        return progress > 0.0f;
    }

    bool IsFullyOpen() const
    {
        return progress >= 1.0f;
    }
};
