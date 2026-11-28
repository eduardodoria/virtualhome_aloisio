// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef SPRITEANIMATION_H
#define SPRITEANIMATION_H

#include "Action.h"

namespace doriax{
    /// Cycles through a sequence of texture atlas frames on its target Sprite, creating flip-book-style
    /// 2D animation. This is distinct from skeletal animation (Animation); `SpriteAnimation` only
    /// advances the active frame of a sprite sheet.
    /// https://docs.doriax.org/reference/classes/spriteanimation/
    class DORIAX_API SpriteAnimation: public Action{

    public:
        SpriteAnimation(Scene* scene);
        SpriteAnimation(Scene* scene, Entity entity);

        /// Configure the frame sequence.
        void setAnimation(std::vector<int> frames, std::vector<int> framesTime, bool loop);
        /// Configure the frame sequence.
        void setAnimation(int startFrame, int endFrame, int interval, bool loop);
    };
}

#endif //SPRITEANIMATION_H