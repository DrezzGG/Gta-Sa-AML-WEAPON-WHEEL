#pragma once

struct RadialTouch
{
    bool active = false;
    bool justPressed = false;
    bool justReleased = false;

    float x = 0.0f;
    float y = 0.0f;

    void Begin(float touchX, float touchY)
    {
        active = true;
        justPressed = true;
        justReleased = false;
        x = touchX;
        y = touchY;
    }

    void Move(float touchX, float touchY)
    {
        if (!active)
            return;

        x = touchX;
        y = touchY;
    }

    void End()
    {
        active = false;
        justPressed = false;
        justReleased = true;
    }

    void ClearFrame()
    {
        justPressed = false;
        justReleased = false;
    }
};

inline RadialTouch g_RadialTouch{};
