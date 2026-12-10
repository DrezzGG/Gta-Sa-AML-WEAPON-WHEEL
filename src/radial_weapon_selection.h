#pragma once

#include "radial_weapon_slots.h"

#include <cmath>

namespace RadialWeaponSelection {

constexpr float PI = 3.14159265358979323846f;
constexpr float SLOT_ANGLE = 36.0f;

class Selector {
public:
    Selector() : selected(-1) {}

    int Update(
        float touchX,
        float touchY,
        float centerX,
        float centerY,
        const RadialWeaponSlots::WeaponWheel& wheel
    ) {
        const float dx = touchX - centerX;
        const float dy = touchY - centerY;

        if (dx == 0.0f && dy == 0.0f) {
            selected = -1;
            return selected;
        }

        float angle = std::atan2(dy, dx) * (180.0f / PI);
        float relative = angle + 90.0f;

        while (relative < 0.0f)
            relative += 360.0f;

        while (relative >= 360.0f)
            relative -= 360.0f;

        const int index = static_cast<int>(
            std::floor((relative + SLOT_ANGLE * 0.5f) / SLOT_ANGLE)
        ) % RadialWeaponSlots::SLOT_COUNT;

        selected = wheel.Get(index).occupied ? index : -1;
        return selected;
    }

    int GetSelected() const {
        return selected;
    }

    void Reset() {
        selected = -1;
    }

private:
    int selected;
};

} // namespace RadialWeaponSelection
