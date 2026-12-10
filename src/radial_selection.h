#pragma once

#include "radial_layout.h"

struct RadialSelection
{
    int current = -1;
    int previous = -1;

    void Select(int slot)
    {
        if (slot < 0 || slot >= RADIAL_LAYOUT_COUNT)
            return;

        previous = current;
        current = slot;
    }

    void Clear()
    {
        previous = current;
        current = -1;
    }

    bool HasSelection() const
    {
        return current >= 0;
    }

    bool IsSelected(int slot) const
    {
        return current == slot;
    }
};

inline RadialSelection g_RadialSelection{};
