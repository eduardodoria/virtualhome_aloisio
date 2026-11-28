// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef SCALEACTION_H
#define SCALEACTION_H

#include "TimedAction.h"

namespace doriax{
    /// Animates the `scale` property of its target object, interpolating between a start scale and an
    /// end scale over a fixed duration.
    /// https://docs.doriax.org/reference/classes/scaleaction/
    class DORIAX_API ScaleAction: public TimedAction{

    public:
        ScaleAction(Scene* scene);
        ScaleAction(Scene* scene, Entity entity);

        /// Configures the tween. `startScale` and `endScale` are scale vectors. `duration` is in seconds.
        void setAction(Vector3 startScale, Vector3 endScale, float duration, bool loop=false);
    };
}

#endif //SCALEACTION_H