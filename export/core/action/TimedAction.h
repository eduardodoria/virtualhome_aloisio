// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef TIMEDACTION_H
#define TIMEDACTION_H

#include "Action.h"
#include "Ease.h"

namespace doriax{
    /// Base class for all fixed-duration tweens. `TimedAction` drives a single value from `0.0` to
    /// `1.0` over a specified number of seconds, optionally with an easing curve. Concrete subclasses
    /// (AlphaAction, ColorAction, PositionAction, RotationAction, ScaleAction) apply that interpolated
    /// value to a specific property of the target object.
    /// https://docs.doriax.org/reference/classes/timedaction/
    class DORIAX_API TimedAction: public Action{

    protected:
        void setAction(float duration, bool loop);

    public:
        TimedAction(Scene* scene);
        TimedAction(Scene* scene, Entity entity);

        /// Apply an easing curve to the tween. See EaseType for available values.
        void setFunctionType(EaseType functionType);

        /// `getValue()` returns the current eased output value in `[0, 1]`. `getTime()` returns the current
        /// elapsed time in seconds.
        float getValue() const;
        /// `getValue()` returns the current eased output value in `[0, 1]`. `getTime()` returns the current
        /// elapsed time in seconds.
        float getTime() const;

        /// Length of the tween in seconds.
        void setDuration(float duration);
        /// Length of the tween in seconds.
        float getDuration() const;

        /// When `true`, the tween restarts from the beginning after completing.
        void setLoop(bool loop);
        /// When `true`, the tween restarts from the beginning after completing.
        bool isLoop() const;

        /// When `true`, the tween plays to the end and then back to the start, so one pass takes twice the
        /// duration. With loop it goes back and forth for good, which makes a floating bob a single
        /// `PositionAction`. The easing applies both ways.
        void setPingPong(bool pingPong);
        /// When `true`, the tween plays to the end and then back to the start, so one pass takes twice the
        /// duration. With loop it goes back and forth for good, which makes a floating bob a single
        /// `PositionAction`. The easing applies both ways.
        bool isPingPong() const;
    };
}

#endif //TIMEDACTION_H