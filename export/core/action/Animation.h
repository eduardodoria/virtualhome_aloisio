// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef ANIMATION_H
#define ANIMATION_H

#include "Action.h"

namespace doriax{
    /// A timeline-based animation composed of `ActionFrame` entries. Each frame schedules an Action to
    /// run against a target entity at a specific time offset, for a specific duration. Frames can
    /// overlap to create parallel tweens, producing complex multi-property animations.
    /// https://docs.doriax.org/reference/classes/animation/
    class DORIAX_API Animation: public Action{

    public:
        Animation(Scene* scene);
        Animation(Scene* scene, Entity entity);
        virtual ~Animation();

        Animation(const Animation& rhs);
        Animation& operator=(const Animation& rhs);

        /// When `true`, the animation restarts from the beginning after playing to completion.
        bool isLoop() const;
        /// When `true`, the animation restarts from the beginning after playing to completion.
        void setLoop(bool loop);

        // Crossfade helpers. fadeIn starts a stopped animation at weight 0 or
        // reverses a running fade from its current weight, then ramps it to 1.
        // fadeOut ramps a running animation to 0 and stops it. A duration <= 0
        // is instant.
        /// Crossfade primitives that ramp the clip's blendWeight over `duration` seconds.
        void fadeIn(float duration);
        /// Crossfade primitives that ramp the clip's blendWeight over `duration` seconds.
        void fadeOut(float duration);

        using Action::start; // keep base start() visible alongside the fade overload
        void start(float fadeInDuration);

        /// The clip's current blend weight (`0.0`–`1.0`). When several clips animate the same skeleton,
        /// each bone's final pose is the weight-normalized average of the running clips, so weights let you
        /// layer or crossfade animations smoothly.
        float getBlendWeight() const;
        /// The clip's current blend weight (`0.0`–`1.0`). When several clips animate the same skeleton,
        /// each bone's final pose is the weight-normalized average of the running clips, so weights let you
        /// layer or crossfade animations smoothly.
        void setBlendWeight(float weight);

        /// The crossfade duration (in seconds) used by Model::playAnimation() when it is called without an
        /// explicit fade time. Authored per-clip and saved with the scene — set it in the Properties window
        /// (AnimationComponent → Fade time) or in code. Defaults to `0.15`.
        float getDefaultFadeTime() const;
        /// The crossfade duration (in seconds) used by Model::playAnimation() when it is called without an
        /// explicit fade time. Authored per-clip and saved with the scene — set it in the Properties window
        /// (AnimationComponent → Fade time) or in code. Defaults to `0.15`.
        void setDefaultFadeTime(float time);

        /// When `true`, all child Action entities referenced by the animation's frames are destroyed when
        /// the animation is destroyed. Useful for animations built entirely in code.
        bool isOwnedActions() const;
        /// When `true`, all child Action entities referenced by the animation's frames are destroyed when
        /// the animation is destroyed. Useful for animations built entirely in code.
        void setOwnedActions(bool ownedActions);

        const float &getDuration() const;
        void setDuration(const float &duration);

        /// Several overloads are available:
        void addActionFrame(float startTime, float duration, Entity action, Entity target);
        /// Several overloads are available:
        void addActionFrame(float startTime, Entity timedaction, Entity target);
        /// Several overloads are available:
        void addActionFrame(float startTime, float duration, Entity action);
        /// Several overloads are available:
        void addActionFrame(float startTime, Entity timedaction);

        /// Returns the number of frames currently in the timeline.
        size_t getActionFrameSize() const;
        /// Returns a reference to the ActionFrame at the given zero-based index.
        ActionFrame& getActionFrame(unsigned int index);
        /// Modify the start time or duration of an existing frame by index. Setting `duration` to `0` (or
        /// lower) switches the frame to auto: it follows the action's own duration.
        void setActionFrameStartTime(unsigned int index, float startTime);
        /// Modify the start time or duration of an existing frame by index. Setting `duration` to `0` (or
        /// lower) switches the frame to auto: it follows the action's own duration.
        void setActionFrameDuration(unsigned int index, float duration);
        /// Replace the action entity for a given frame.
        void setActionFrameEntity(unsigned int index, Entity action);

        /// Removes all frames from the timeline. This method is not exposed to Lua.
        void clearActionFrames();
    };
}

#endif //ANIMATION_H
