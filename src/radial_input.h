#pragma once

#include <cmath>

#include "radial_layout.h"

struct RadialInput
{
    bool touching = false;
    int hoveredSlot = -1;
    float touchX = 0.0f;
    float touchY = 0.0f;
};

inline int GetHoveredRadialSlot(
    float touchX,
    float touchY,
    float centerX,
    float centerY,
    float innerRadius,
    float outerRadius)
{
    const float dx = touchX - centerX;
    const float dy = touchY - centerY;
    const float distance = std::sqrt(dx * dx + dy * dy);

    if (distance < innerRadius || distance > outerRadius)
        return -1;

    float angle = std::atan2(dy, dx) * 180.0f / RADIAL_PI;
    angle += 90.0f;

    if (angle < 0.0f)
        angle += 360.0f;

    int slot = static_cast<int>(
        std::floor((angle + 18.0f) / 36.0f)
    );

    return slot % RADIAL_LAYOUT_COUNT;
}
