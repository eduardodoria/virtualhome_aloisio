// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef ACTION_H
#define ACTION_H

#include "object/EntityHandle.h"
#include "object/Object.h"

namespace doriax{
    /// Base class for all time-driven actions in Doriax. Actions are managed by ActionSystem, which
    /// advances them each frame. You typically do not instantiate `Action` directly; instead you use
    /// concrete subclasses:
    /// https://docs.doriax.org/reference/classes/action/
    class DORIAX_API Action: public EntityHandle{
    public:
        Action(Scene* scene);
        Action(Scene* scene, Entity entity);
        virtual ~Action();

        /// Control playback:
        void start();
        /// Control playback:
        void pause();
        /// Control playback:
        void stop();
        /// Plays the action again from the beginning: a running or paused action is stopped and started
        /// again in the same update (its `onStop` and `onStart` events both fire), and a stopped one just
        /// starts.
        void restart();

        /// When `true`, the action takes ownership of its target entity — the target is automatically
        /// destroyed when the action is destroyed. Useful for fire-and-forget effects where both the action
        /// and the visual entity should be cleaned up together.
        void setOwnedTarget(bool ownedTarget);
        /// When `true`, the action takes ownership of its target entity — the target is automatically
        /// destroyed when the action is destroyed. Useful for fire-and-forget effects where both the action
        /// and the visual entity should be cleaned up together.
        bool getOwnedTarget() const;

        /// Assigns the Object or entity that this action modifies. Most actions require a target to be set
        /// before `start()` is called.
        void setTarget(Object* target);
        /// Assigns the Object or entity that this action modifies. Most actions require a target to be set
        /// before `start()` is called.
        void setTarget(Entity target);
        Entity getTarget() const;

        /// Playback speed multiplier. `1.0` is normal speed, `2.0` plays twice as fast, `0.5` in slow
        /// motion. Negative values play the action in reverse (where supported by the subclass).
        void setSpeed(float speed);
        /// Playback speed multiplier. `1.0` is normal speed, `2.0` plays twice as fast, `0.5` in slow
        /// motion. Negative values play the action in reverse (where supported by the subclass).
        float getSpeed() const;

        /// Blend weight (`0.0`–`1.0`) for this action's contribution when several actions drive the same
        /// target. When multiple skeletal clips animate the same bone, `ActionSystem` combines their
        /// sampled poses as a weight-normalized average rather than letting the last one win, which is what
        /// makes crossfades smooth.
        void setWeight(float weight);
        /// Blend weight (`0.0`–`1.0`) for this action's contribution when several actions drive the same
        /// target. When multiple skeletal clips animate the same bone, `ActionSystem` combines their
        /// sampled poses as a weight-normalized average rather than letting the last one win, which is what
        /// makes crossfades smooth.
        float getWeight() const;

        /// Where the action starts, in seconds: `startOffset` starts it that far in, and `randomStart` at a
        /// random time of its duration instead, so copies of the same animation do not move in sync. Both
        /// apply when the action starts from stopped, not when it resumes from a pause, also for an action
        /// that an Animation plays. The editor preview always starts at the beginning.
        void setStartOffset(float startOffset);
        /// Where the action starts, in seconds: `startOffset` starts it that far in, and `randomStart` at a
        /// random time of its duration instead, so copies of the same animation do not move in sync. Both
        /// apply when the action starts from stopped, not when it resumes from a pause, also for an action
        /// that an Animation plays. The editor preview always starts at the beginning.
        float getStartOffset() const;

        /// Where the action starts, in seconds: `startOffset` starts it that far in, and `randomStart` at a
        /// random time of its duration instead, so copies of the same animation do not move in sync. Both
        /// apply when the action starts from stopped, not when it resumes from a pause, also for an action
        /// that an Animation plays. The editor preview always starts at the beginning.
        void setRandomStart(bool randomStart);
        /// Where the action starts, in seconds: `startOffset` starts it that far in, and `randomStart` at a
        /// random time of its duration instead, so copies of the same animation do not move in sync. Both
        /// apply when the action starts from stopped, not when it resumes from a pause, also for an action
        /// that an Animation plays. The editor preview always starts at the beginning.
        bool isRandomStart() const;

        /// Query the current playback state. An action is running if it has been started and has not yet
        /// completed, been paused, or been stopped.
        bool isRunning() const;
        /// Query the current playback state. An action is running if it has been started and has not yet
        /// completed, been paused, or been stopped.
        bool isStopped() const;
        /// Query the current playback state. An action is running if it has been started and has not yet
        /// completed, been paused, or been stopped.
        bool isPaused() const;

        /// Returns the action's internal time counter in seconds, from `0` at the start to the action's
        /// total duration at completion.
        float getTimeCount() const;
    };
}

#endif //ACTION_H