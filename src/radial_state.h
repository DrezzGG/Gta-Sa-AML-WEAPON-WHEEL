#pragma once

#include "radial_animation.h"
#include "radial_input.h"
#include "radial_menu.h"
#include "radial_touch_button.h"

enum class RadialState
{
    CLOSED,
    OPENING,
    OPEN,
    CLOSING
};

struct RadialController
{
    RadialState state = RadialState::CLOSED;

    RadialAnimation animation;
    RadialInput input;
    RadialTouchButton button;

    void Open()
    {
        if (state == RadialState::CLOSED ||
            state == RadialState::CLOSING)
        {
            state = RadialState::OPENING;
            animation.Open();
        }
    }

    void Close()
    {
        if (state != RadialState::CLOSED)
        {
            state = RadialState::CLOSING;
            animation.Close();
        }
    }

    void Update(float deltaTime)
    {
        animation.Update(deltaTime);

        if (animation.IsFullyOpen())
            state = RadialState::OPEN;
        else if (!animation.IsVisible())
            state = RadialState::CLOSED;
    }

    bool IsVisible() const
    {
        return state != RadialState::CLOSED;
    }
};

inline RadialController g_RadialController{};
