
#pragma once

#include "radial_weapon_slots.h"
#include "radial_weapon_selection.h"

namespace RadialWeaponController {

class Controller {
public:
    void Open() {
        if (open)
            return;

        open = true;
        selector.Reset();
    }

    void Close() {
        open = false;
        selector.Reset();
    }

    bool IsOpen() const {
        return open;
    }

    int UpdateTouch(
        float x,
        float y,
        float centerX,
        float centerY,
        const RadialWeaponSlots::WeaponWheel& wheel
    ) {
        if (!open)
            return -1;

        return selector.Update(
            x,
            y,
            centerX,
            centerY,
            wheel
        );
    }

    int ConfirmSelection() const {
        if (!open)
            return -1;

        return selector.GetSelected();
    }

    void Reset() {
        Close();
    }

private:
    bool open = false;
    RadialWeaponSelection::Selector selector;
};

} // namespace RadialWe
aponController
