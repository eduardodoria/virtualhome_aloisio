// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef ROTATIONACTION_H
#define ROTATIONACTION_H

#include "TimedAction.h"

namespace doriax{
    /// Animates the `rotation` property of its target object using quaternion spherical linear
    /// interpolation (slerp) between a start and end rotation. A slerp takes the short way between two
    /// rotations, so it never turns more than half a turn; setSpinAction turns by any angle instead,
    /// for full spins.
    /// https://docs.doriax.org/reference/classes/rotationaction/
    class DORIAX_API RotationAction: public TimedAction{

    public:
        RotationAction(Scene* scene);
        RotationAction(Scene* scene, Entity entity);

        /// Configures the tween. `startRotation` and `endRotation` are quaternion values. `duration` is in
        /// seconds.
        void setAction(Quaternion startRotation, Quaternion endRotation, float duration, bool loop=false);
        /// Turns `startRotation` by `angle` around `axis` over `duration` seconds. The angle can be any
        /// size, so `360` is a full turn and `720` two turns, and the axis is in the frame of
        /// `startRotation`. The angle uses the engine's angle unit (degrees by default). In the editor,
        /// check Spin in the RotationAction component and set its Axis and Angle.
        void setSpinAction(Quaternion startRotation, Vector3 axis, float angle, float duration, bool loop=false);
    };
}

#endif //ROTATIONACTION_H