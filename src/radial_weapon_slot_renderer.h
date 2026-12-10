
#pragma once

#include "radial_weapon_slots.h"
#include "radial_weapon_slot_layout.h"
#include "radial_gl_quad.h"

namespace RadialWeaponSlotRenderer {

inline void Draw(
    GLuint program,
    const RadialWeaponSlots::WeaponWheel& wheel,
    const GLuint* iconTextures,
    unsigned int iconTextureCount,
    float centerX,
    float centerY,
    float radius,
    float iconSize
) {
    if (!program || !iconTextures)
        return;

    const auto positions =
        RadialWeaponSlotLayout::Calculate(
            centerX,
            centerY,
            radius
        );

    const auto& slots = wheel.GetAll();

    for (unsigned int i = 0;
         i < RadialWeaponSlots::SLOT_COUNT;
         ++i) {

        const auto& slot = slots[i];

        if (!slot.occupied)
            continue;

        if (slot.iconId >= iconTextureCount)
            continue;

        const GLuint texture = iconTextures[slot.iconId];

        if (!texture)
            continue;

        RadialGLQuad::Draw(
            program,
            texture,
            positions[i].x - iconSize * 0.5f,
            positions[i].y - iconSize * 0.5f,
            iconSize,
            iconSize,
            1.0f
        );
    }
}

} // namespace RadialWeap
onSlotRenderer
