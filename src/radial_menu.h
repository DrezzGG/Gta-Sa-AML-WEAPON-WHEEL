#pragma once

constexpr int RADIAL_SLOT_COUNT = 10;

struct RadialSlot
{
    bool occupied = false;
    int actionId = -1;
    const char* iconPath = nullptr;
};

struct RadialMenu
{
    bool visible = false;
    RadialSlot slots[RADIAL_SLOT_COUNT];
};

extern RadialMenu g_RadialMenu;
