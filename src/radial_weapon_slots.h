
#pragma once

#include <array>
#include <cstdint>

namespace RadialWeaponSlots {

constexpr unsigned int SLOT_COUNT = 10;

struct Slot {
    int weaponId = -1;
    unsigned int iconId = 0;
    bool occupied = false;
};

class WeaponWheel {
public:
    WeaponWheel() {
        Clear();
    }

    void Clear() {
        for (auto& slot : slots) {
            slot = Slot{};
        }
    }

    bool Set(
        unsigned int index,
        int weaponId,
        unsigned int iconId
    ) {
        if (index >= SLOT_COUNT || weaponId < 0)
            return false;

        slots[index].weaponId = weaponId;
        slots[index].iconId = iconId;
        slots[index].occupied = true;

        return true;
    }

    const Slot& Get(unsigned int index) const {
        static const Slot empty{};

        if (index >= SLOT_COUNT)
            return empty;

        return slots[index];
    }

    const std::array<Slot, SLOT_COUNT>& GetAll() const {
        return slots;
    }

private:
    std::array<Slot, SLOT_COUNT> slots{};
};

} // namespace R
adialWeaponSlots
