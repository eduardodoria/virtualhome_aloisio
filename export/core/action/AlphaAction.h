// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef ALPHAACTION_H
#define ALPHAACTION_H

#include "TimedAction.h"

namespace doriax{
    /// Animates the `alpha` (opacity) property of its target object from a start value to an end value
    /// over a fixed duration.
    /// https://docs.doriax.org/reference/classes/alphaaction/
    class DORIAX_API AlphaAction: public TimedAction{

    public:
        AlphaAction(Scene* scene);
        AlphaAction(Scene* scene, Entity entity);

        /// Configures the tween. `startAlpha` and `endAlpha` are opacity values in `[0, 1]`. `duration` is
        /// in seconds.
        void setAction(float startAlpha, float endAlpha, float duration, bool loop=false);
    };
}

#endif //ALPHAACTION_H