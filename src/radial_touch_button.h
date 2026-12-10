#pragma once

struct RadialTouchButton
{
    float x = 90.0f;
    float y = 75.0f;
    float width = 12.0f;
    float height = 12.0f;
    float opacity = 1.0f;

    bool enabled = true;
    bool pressed = false;

    bool Contains(float touchX, float touchY) const
    {
        if (!enabled)
            return false;

        const float left = x - width * 0.5f;
        const float right = x + width * 0.5f;
        const float top = y - height * 0.5f;
        const float bottom = y + height * 0.5f;

        return touchX >= left && touchX <= right &&
               touchY >= top && touchY <= bottom;
    }
};
