#pragma once

#include "radial_menu.h"
#include "radial_layout.h"
#include "radial_gl_quad.h"

#include <GLES2/gl2.h>

// Draw-only radial UI. This class does not read game state, install hooks,
// or trigger gameplay actions. The host supplies textures and screen-space
// coordinates from its own safe UI layer.
namespace RadialMenuRenderer
{
    inline void Draw(
        const RadialMenu& menu,
        GLuint program,
        const GLuint* slotTextures,
        unsigned int textureCount,
        float centerX,
        float centerY,
        float radius,
        float iconSize,
        float opacity = 1.0f)
    {
        if (!menu.visible || !program || !slotTextures ||
            radius <= 0.0f || iconSize <= 0.0f)
            return;

        for (int i = 0; i < RADIAL_SLOT_COUNT; ++i)
        {
            const RadialSlot& slot = menu.slots[i];
            if (!slot.occupied || slot.actionId < 0 ||
                static_cast<unsigned int>(slot.actionId) >= textureCount)
                continue;

            const GLuint texture = slotTextures[slot.actionId];
            if (!texture)
                continue;

            const RadialPosition position =
                GetRadialPosition(i, centerX, centerY, radius);

            RadialGLQuad::Draw(
                program,
                texture,
                position.x - iconSize * 0.5f,
                position.y - iconSize * 0.5f,
                iconSize,
                iconSize,
                opacity
            );
        }
    }
}
