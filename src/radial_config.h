#pragma once

struct RadialConfig
{
    bool enabled = true;

    float centerX = 50.0f;
    float centerY = 50.0f;
    float radius = 30.0f;

    float buttonX = 90.0f;
    float buttonY = 75.0f;
    float buttonSize = 12.0f;

    int opacity = 100;
    float animationSpeed = 5.0f;
};

inline RadialConfig g_RadialConfig{};
