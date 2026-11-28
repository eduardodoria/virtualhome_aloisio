// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef COLORACTION_H
#define COLORACTION_H

#include "TimedAction.h"

namespace doriax{
    /// Animates the `color` property of its target object, interpolating from a start colour to an end
    /// colour over a fixed duration. Both RGB (`Vector3`) and RGBA (`Vector4`) variants are available.
    /// https://docs.doriax.org/reference/classes/coloraction/
    class DORIAX_API ColorAction: public TimedAction{

    public:
        ColorAction(Scene* scene);
        ColorAction(Scene* scene, Entity entity);

        /// Configures the tween. The `Vector3` overload interpolates RGB; the `Vector4` overload includes
        /// alpha. `duration` is in seconds.
        void setAction(Vector3 startColor, Vector3 endColor, float duration, bool loop=false);
        /// Configures the tween. The `Vector3` overload interpolates RGB; the `Vector4` overload includes
        /// alpha. `duration` is in seconds.
        void setAction(Vector4 startColor, Vector4 endColor, float duration, bool loop=false);
    };
}

#endif //COLORACTION_H