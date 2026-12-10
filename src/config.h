#pragma once

struct ButtonConfig
{
    bool enabled = true;
    float positionX = 90.0f;
    float positionY = 75.0f;
    float size = 12.0f;
    int opacity = 100;
};

struct WheelConfig
{
    bool enabled = true;
    float positionX = 50.0f;
    float positionY = 50.0f;
    float size = 65.0f;
    int opacity = 100;
    int slots = 10;
};

struct DzzConfig
{
    ButtonConfig button;
    WheelConfig wheel;
};

extern DzzConfig g_DzzConfig;
void LoadDzzConfig(const char* path);
