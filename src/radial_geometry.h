#pragma once

#include <cmath>

struct RadialCircle
{
    float centerX = 0.0f;
    float centerY = 0.0f;
    float radius = 0.0f;

    bool Contains(float x, float y) const
    {
        const float dx = x - centerX;
        const float dy = y - centerY;

        return (dx * dx + dy * dy) <= radius * radius;
    }

    float DistanceFromCenter(float x, float y) const
    {
        const float dx = x - centerX;
        const float dy = y - centerY;

        return std::sqrt(dx * dx + dy * dy);
    }
};

struct RadialGeometry
{
    RadialCircle outer;
    RadialCircle inner;

    bool ContainsSlotArea(float x, float y) const
    {
        return outer.Contains(x, y) &&
               !inner.Contains(x, y);
    }
};
