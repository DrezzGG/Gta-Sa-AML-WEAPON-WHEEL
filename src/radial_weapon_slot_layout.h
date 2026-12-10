
#pragma once

#include <array>
#include <cmath>

namespace RadialWeaponSlotLayout {

constexpr int SLOT_COUNT = 10;
constexpr float PI = 3.14159265358979323846f;

struct Position {
    float x = 0.0f;
    float y = 0.0f;
};

inline std::array<Position, SLOT_COUNT> Calculate(
    float centerX,
    float centerY,
    float radius,
    float startAngle = -90.0f
) {
    std::array<Position, SLOT_COUNT> positions{};

    for (int i = 0; i < SLOT_COUNT; ++i) {
        const float angle =
            (startAngle + (360.0f / SLOT_COUNT) * i)
            * (PI / 180.0f);

        positions[i].x =
            centerX + std::cos(angle) * radius;

        positions[i].y =
            centerY + std::sin(angle) * radius;
    }

    return positions;
}

} // namespace RadialWeapo
nSlotLayout
