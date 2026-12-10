#pragma once

#include <cmath>

constexpr int RADIAL_LAYOUT_COUNT = 10;
constexpr float RADIAL_PI = 3.14159265358979323846f;

struct RadialPosition
{
    float x = 0.0f;
    float y = 0.0f;
};

inline RadialPosition GetRadialPosition(
    int slot,
    float centerX,
    float centerY,
    float radius)
{
    if (slot < 0 || slot >= RADIAL_LAYOUT_COUNT)
        return {centerX, centerY};

    const float angle =
        (-90.0f + slot * 360.0f / RADIAL_LAYOUT_COUNT)
        * RADIAL_PI / 180.0f;

    return {
        centerX + std::cos(angle) * radius,
        centerY + std::sin(angle) * radius
    };
}
