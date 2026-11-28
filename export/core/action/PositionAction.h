// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef POSITIONACTION_H
#define POSITIONACTION_H

#include "TimedAction.h"

namespace doriax{
    /// Animates the `position` property of its target object, moving it from a start position to an end
    /// position over a fixed duration. Works in both 2D and 3D scenes.
    /// https://docs.doriax.org/reference/classes/positionaction/
    class DORIAX_API PositionAction: public TimedAction{

    public:
        PositionAction(Scene* scene);
        PositionAction(Scene* scene, Entity entity);

        /// Configures the tween. `startPosition` and `endPosition` are world-space coordinates. `duration`
        /// is in seconds.
        void setAction(Vector3 startPosition, Vector3 endPosition, float duration, bool loop=false);
    };
}

#endif //POSITIONACTION_H