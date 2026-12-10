
#pragma once

#include "radial_weapon_controller.h"

namespace RadialWheelInputBridge {

struct Rect {
    float x = 0, y = 0;
    float width = 0, height = 0;

    bool Contains(float px, float py) const {
        return px >= x && py >= y &&
               px <= x + width &&
               py <= y + height;
    }
};

class InputBridge {
public:
    bool TouchDown(
        float x, float y,
        const Rect& button,
        RadialWeaponController::Controller& controller
    ) {
        if (!button.Contains(x, y))
            return false;

        pressed = true;
        controller.Open();
        return true;
    }

    int TouchMove(
        float x, float y,
        float centerX, float centerY,
        const RadialWeaponSlots::WeaponWheel& wheel,
        RadialWeaponController::Controller& controller
    ) {
        if (!pressed) return -1;

        return controller.UpdateTouch(
            x, y, centerX, centerY, wheel
        );
    }

    int TouchUp(
        RadialWeaponController::Controller& controller
    ) {
        if (!pressed) return -1;

        const int selected = controller.ConfirmSelection();
        pressed = false;
        controller.Close();

        return selected;
    }

    void Reset() {
        pressed = false;
    }

private:
    bool pressed = false;
};

} // namespace RadialWheelInputBridge
