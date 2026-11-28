// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef PARTICLES_H
#define PARTICLES_H

#include "Action.h"
#include "component/ParticlesComponent.h"

namespace doriax{

    /// A GPU-accelerated particle emitter driven by the Action system. `Particles` handles birth,
    /// lifetime, movement, colour, and death for large numbers of small quads (sprites) to create
    /// effects such as fire, smoke, sparks, rain, and explosions.
    /// https://docs.doriax.org/reference/classes/particles/
    class DORIAX_API Particles: public Action{
    public:
        Particles(Scene* scene);
        Particles(Scene* scene, Entity entity);
        virtual ~Particles();

        /// Immediately destroys all live particles and resets the emitter to its initial state.
        void reset();

        void setMaxParticles(unsigned int maxParticles);
        unsigned int getMaxParticles() const;

        /// Number of new particles spawned per second while the emitter is active.
        void setRate(int rate);
        /// Number of new particles spawned per second while the emitter is active.
        int getRate() const;

        /// When `true`, the particle system actively spawns new particles at the configured rate. Set to
        /// `false` to stop new emissions while allowing existing particles to finish their lifetime.
        void setEmitter(bool emitter);
        /// When `true`, the particle system actively spawns new particles at the configured rate. Set to
        /// `false` to stop new emissions while allowing existing particles to finish their lifetime.
        bool isEmitter() const;

        /// When `true`, the particle system restarts automatically after all particles have died. When
        /// `false`, the system stops after the first complete emission cycle.
        void setLoop(bool loop);
        /// When `true`, the particle system restarts automatically after all particles have died. When
        /// `false`, the system stops after the first complete emission cycle.
        bool isLoop() const;

        /// When `true`, particle positions are in local object space — they move with the emitter entity.
        /// When `false` (default), positions are in world space — particles continue along their
        /// trajectories even after the emitter moves.
        void setLocalSpace(bool localSpace);
        /// When `true`, particle positions are in local object space — they move with the emitter entity.
        /// When `false` (default), positions are in world space — particles continue along their
        /// trajectories even after the emitter moves.
        bool isLocalSpace() const;

        /// Caps the number of new particles spawned in a single update tick. Prevents a very long delta
        /// time (e.g. after a frame spike) from spawning hundreds of particles in one frame.
        void setMaxPerUpdate(int maxPerUpdate);
        /// Caps the number of new particles spawned in a single update tick. Prevents a very long delta
        /// time (e.g. after a frame spike) from spawning hundreds of particles in one frame.
        int getMaxPerUpdate() const;

        /// Set how long (in seconds) each particle lives. The two-argument form randomises lifetime between
        /// `minLife` and `maxLife`.
        void setLifeInitializer(float life);
        /// Set how long (in seconds) each particle lives. The two-argument form randomises lifetime between
        /// `minLife` and `maxLife`.
        void setLifeInitializer(float minLife, float maxLife);

        /// Sets the spawn position (or random range) relative to the emitter. For Box shape, `minPosition`
        /// and `maxPosition` define the box corners.
        void setPositionInitializer(Vector3 position);
        /// Sets the spawn position (or random range) relative to the emitter. For Box shape, `minPosition`
        /// and `maxPosition` define the box corners.
        void setPositionInitializer(Vector3 minPosition, Vector3 maxPosition);
        /// The spawn volume for new particles. See ParticleEmitterShape.
        void setPositionInitializerShape(ParticleEmitterShape shape);
        /// The spawn volume for new particles. See ParticleEmitterShape.
        ParticleEmitterShape getPositionInitializerShape() const;
        /// Spawns particles within a sphere of the given radius. `innerRadius` creates a hollow sphere
        /// (donut shape) — particles only spawn in the shell between `innerRadius` and `radius`.
        void setSpherePositionInitializer(float radius);
        /// Spawns particles within a sphere of the given radius. `innerRadius` creates a hollow sphere
        /// (donut shape) — particles only spawn in the shell between `innerRadius` and `radius`.
        void setSpherePositionInitializer(float radius, float innerRadius);
        /// Spawns particles within the upper hemisphere (Y ≥ 0). Useful for upward explosions or fountain
        /// effects.
        void setHemispherePositionInitializer(float radius);
        /// Spawns particles within the upper hemisphere (Y ≥ 0). Useful for upward explosions or fountain
        /// effects.
        void setHemispherePositionInitializer(float radius, float innerRadius);
        /// Spawns particles on a flat circle in the XZ plane. `innerRadius` creates a ring.
        void setCirclePositionInitializer(float radius);
        /// Spawns particles on a flat circle in the XZ plane. `innerRadius` creates a ring.
        void setCirclePositionInitializer(float radius, float innerRadius);
        /// Spawns particles inside a cone. `angle` is the half-angle of the cone (in degrees or radians
        /// depending on `Engine::useDegrees`), and `height` is its vertical extent.
        void setConePositionInitializer(float angle, float height);
        /// Adds a position offset over the particle's normalised lifetime (0 = birth, 1 = death). The
        /// `fromTime` and `toTime` values are in the `[0, 1]` range. An optional EaseType controls
        /// interpolation.
        void setPositionModifier(float fromTime, float toTime, Vector3 fromPosition, Vector3 toPosition);
        /// Adds a position offset over the particle's normalised lifetime (0 = birth, 1 = death). The
        /// `fromTime` and `toTime` values are in the `[0, 1]` range. An optional EaseType controls
        /// interpolation.
        void setPositionModifier(float fromTime, float toTime, Vector3 fromPosition, Vector3 toPosition, EaseType functionType);
        /// Adds a position offset over the particle's normalised lifetime (0 = birth, 1 = death). The
        /// `fromTime` and `toTime` values are in the `[0, 1]` range. An optional EaseType controls
        /// interpolation.
        void setPositionModifier(float fromTime, float toTime, Vector3 fromPosition, Vector3 toPosition, Ease function);

        /// Bursts spawn a fixed number of particles at a specific time (in seconds) during the emitter's
        /// cycle, independent of rate. Useful for explosions.
        void addBurst(float time, int count);
        /// Bursts spawn a fixed number of particles at a specific time (in seconds) during the emitter's
        /// cycle, independent of rate. Useful for explosions.
        void addBurst(float time, int minCount, int maxCount);
        /// Bursts spawn a fixed number of particles at a specific time (in seconds) during the emitter's
        /// cycle, independent of rate. Useful for explosions.
        void setBursts(std::vector<ParticleBurst> bursts);
        /// Bursts spawn a fixed number of particles at a specific time (in seconds) during the emitter's
        /// cycle, independent of rate. Useful for explosions.
        void clearBursts();

        /// Sets the initial velocity (units per second) at birth. The range form picks a random velocity
        /// for each particle between `minVelocity` and `maxVelocity`.
        void setVelocityInitializer(Vector3 velocity);
        /// Sets the initial velocity (units per second) at birth. The range form picks a random velocity
        /// for each particle between `minVelocity` and `maxVelocity`.
        void setVelocityInitializer(Vector3 minVelocity, Vector3 maxVelocity);
        /// Interpolates the particle's velocity offset over its normalised lifetime. Times are in the `[0,
        /// 1]` range.
        void setVelocityModifier(float fromTime, float toTime, Vector3 fromVelocity, Vector3 toVelocity);
        /// Interpolates the particle's velocity offset over its normalised lifetime. Times are in the `[0,
        /// 1]` range.
        void setVelocityModifier(float fromTime, float toTime, Vector3 fromVelocity, Vector3 toVelocity, EaseType functionType);
        /// Interpolates the particle's velocity offset over its normalised lifetime. Times are in the `[0,
        /// 1]` range.
        void setVelocityModifier(float fromTime, float toTime, Vector3 fromVelocity, Vector3 toVelocity, Ease function);

        /// Sets a constant per-particle acceleration (like gravity) applied from birth. Use `Vector3(0,
        /// -9.81f, 0)` to simulate gravity.
        void setAccelerationInitializer(Vector3 acceleration);
        /// Sets a constant per-particle acceleration (like gravity) applied from birth. Use `Vector3(0,
        /// -9.81f, 0)` to simulate gravity.
        void setAccelerationInitializer(Vector3 minAcceleration, Vector3 maxAcceleration);
        /// Animates the per-particle acceleration offset over its normalised lifetime.
        void setAccelerationModifier(float fromTime, float toTime, Vector3 fromAcceleration, Vector3 toAcceleration);
        /// Animates the per-particle acceleration offset over its normalised lifetime.
        void setAccelerationModifier(float fromTime, float toTime, Vector3 fromAcceleration, Vector3 toAcceleration, EaseType functionType);
        /// Animates the per-particle acceleration offset over its normalised lifetime.
        void setAccelerationModifier(float fromTime, float toTime, Vector3 fromAcceleration, Vector3 toAcceleration, Ease function);

        /// Sets the particle's initial linear-space RGB colour. The range form randomises colour per
        /// particle.
        void setColorInitializer(Vector3 color);
        /// Sets the particle's initial linear-space RGB colour. The range form randomises colour per
        /// particle.
        void setColorInitializer(Vector3 minColor, Vector3 maxColor);
        /// Lerps colour over the particle's normalised lifetime. Times are in `[0, 1]`.
        void setColorModifier(float fromTime, float toTime, Vector3 fromColor, Vector3 toColor);
        /// Lerps colour over the particle's normalised lifetime. Times are in `[0, 1]`.
        void setColorModifier(float fromTime, float toTime, Vector3 fromColor, Vector3 toColor, EaseType functionType);
        /// Lerps colour over the particle's normalised lifetime. Times are in `[0, 1]`.
        void setColorModifier(float fromTime, float toTime, Vector3 fromColor, Vector3 toColor, Ease function);

        /// Defines a multi-stop colour gradient applied over the particle's lifetime instead of a simple
        /// two-point modifier. `addColorGradientStop()` adds one stop at `time` (0–1).
        /// `setColorGradientUseSRGB()` enables perceptually-linear interpolation through sRGB colour space.
        void addColorGradientStop(float time, Vector3 color);
        /// Defines a multi-stop colour gradient applied over the particle's lifetime instead of a simple
        /// two-point modifier. `addColorGradientStop()` adds one stop at `time` (0–1).
        /// `setColorGradientUseSRGB()` enables perceptually-linear interpolation through sRGB colour space.
        void setColorGradient(std::vector<ParticleColorGradientStop> stops);
        /// Defines a multi-stop colour gradient applied over the particle's lifetime instead of a simple
        /// two-point modifier. `addColorGradientStop()` adds one stop at `time` (0–1).
        /// `setColorGradientUseSRGB()` enables perceptually-linear interpolation through sRGB colour space.
        void clearColorGradient();
        /// Defines a multi-stop colour gradient applied over the particle's lifetime instead of a simple
        /// two-point modifier. `addColorGradientStop()` adds one stop at `time` (0–1).
        /// `setColorGradientUseSRGB()` enables perceptually-linear interpolation through sRGB colour space.
        void setColorGradientUseSRGB(bool useSRGB);

        /// Sets the initial opacity for each particle. `1.0` = fully opaque, `0.0` = invisible.
        void setAlphaInitializer(float alpha);
        /// Sets the initial opacity for each particle. `1.0` = fully opaque, `0.0` = invisible.
        void setAlphaInitializer(float minAlpha, float maxAlpha);
        /// Animates opacity over the particle's normalised lifetime. For a fade-out effect, use
        /// `fromTime=0, toTime=1, fromAlpha=1, toAlpha=0`.
        void setAlphaModifier(float fromTime, float toTime, float fromAlpha, float toAlpha);
        /// Animates opacity over the particle's normalised lifetime. For a fade-out effect, use
        /// `fromTime=0, toTime=1, fromAlpha=1, toAlpha=0`.
        void setAlphaModifier(float fromTime, float toTime, float fromAlpha, float toAlpha, EaseType functionType);
        /// Animates opacity over the particle's normalised lifetime. For a fade-out effect, use
        /// `fromTime=0, toTime=1, fromAlpha=1, toAlpha=0`.
        void setAlphaModifier(float fromTime, float toTime, float fromAlpha, float toAlpha, Ease function);

        /// Sets the initial uniform size of each particle in world units.
        void setSizeInitializer(float size);
        /// Sets the initial uniform size of each particle in world units.
        void setSizeInitializer(float minSize, float maxSize);
        /// Animates particle size over its normalised lifetime.
        void setSizeModifier(float fromTime, float toTime, float fromSize, float toSize);
        /// Animates particle size over its normalised lifetime.
        void setSizeModifier(float fromTime, float toTime, float fromSize, float toSize, EaseType functionType);
        /// Animates particle size over its normalised lifetime.
        void setSizeModifier(float fromTime, float toTime, float fromSize, float toSize, Ease function);

        void setSpriteIntializer(std::vector<int> frames);
        void setSpriteIntializer(int minFrame, int maxFrame);
        /// Plays `frames` in order between `fromTime` and `toTime` of each particle's life, in seconds,
        /// ending on the last frame. With the default linear easing each frame gets an equal share of that
        /// time.
        void setSpriteModifier(float fromTime, float toTime, std::vector<int> frames);
        /// Plays `frames` in order between `fromTime` and `toTime` of each particle's life, in seconds,
        /// ending on the last frame. With the default linear easing each frame gets an equal share of that
        /// time.
        void setSpriteModifier(float fromTime, float toTime, std::vector<int> frames, EaseType functionType);
        /// Plays `frames` in order between `fromTime` and `toTime` of each particle's life, in seconds,
        /// ending on the last frame. With the default linear easing each frame gets an equal share of that
        /// time.
        void setSpriteModifier(float fromTime, float toTime, std::vector<int> frames, Ease function);

        /// Sets the initial rotation of each particle. The scalar overload takes an angle (degrees or
        /// radians per `Engine::useDegrees`) around the Z axis for 2D-style billboard rotation.
        void setRotationInitializer(Quaternion rotation);
        /// Sets the initial rotation of each particle. The scalar overload takes an angle (degrees or
        /// radians per `Engine::useDegrees`) around the Z axis for 2D-style billboard rotation.
        void setRotationInitializer(float rotation);
        /// Sets the initial rotation of each particle. The scalar overload takes an angle (degrees or
        /// radians per `Engine::useDegrees`) around the Z axis for 2D-style billboard rotation.
        void setRotationInitializer(Quaternion minRotation, Quaternion maxRotation);
        /// Sets the initial rotation of each particle. The scalar overload takes an angle (degrees or
        /// radians per `Engine::useDegrees`) around the Z axis for 2D-style billboard rotation.
        void setRotationInitializer(float minRotation, float maxRotation);
        /// Animates rotation over the particle's normalised lifetime.
        void setRotationModifier(float fromTime, float toTime, float fromRotation, float toRotation);
        /// Animates rotation over the particle's normalised lifetime.
        void setRotationModifier(float fromTime, float toTime, Quaternion fromRotation, Quaternion toRotation);
        /// Animates rotation over the particle's normalised lifetime.
        void setRotationModifier(float fromTime, float toTime, float fromRotation, float toRotation, EaseType functionType);
        /// Animates rotation over the particle's normalised lifetime.
        void setRotationModifier(float fromTime, float toTime, Quaternion fromRotation, Quaternion toRotation, EaseType functionType);
        /// Animates rotation over the particle's normalised lifetime.
        void setRotationModifier(float fromTime, float toTime, float fromRotation, float toRotation, Ease function);
        /// Animates rotation over the particle's normalised lifetime.
        void setRotationModifier(float fromTime, float toTime, Quaternion fromRotation, Quaternion toRotation, Ease function);

        /// Sets the initial scale at birth. Use the `Vector3` overload for non-uniform scale.
        void setScaleInitializer(float scale);
        /// Sets the initial scale at birth. Use the `Vector3` overload for non-uniform scale.
        void setScaleInitializer(Vector3 scale);
        /// Sets the initial scale at birth. Use the `Vector3` overload for non-uniform scale.
        void setScaleInitializer(float minScale, float maxScale);
        /// Sets the initial scale at birth. Use the `Vector3` overload for non-uniform scale.
        void setScaleInitializer(Vector3 minScale, Vector3 maxScale);
        /// Animates the particle's scale over its normalised lifetime. Useful for particles that shrink as
        /// they die.
        void setScaleModifier(float fromTime, float toTime, float fromScale, float toScale);
        /// Animates the particle's scale over its normalised lifetime. Useful for particles that shrink as
        /// they die.
        void setScaleModifier(float fromTime, float toTime, Vector3 fromScale, Vector3 toScale);
        /// Animates the particle's scale over its normalised lifetime. Useful for particles that shrink as
        /// they die.
        void setScaleModifier(float fromTime, float toTime, Vector3 fromScale, Vector3 toScale, EaseType functionType);
        /// Animates the particle's scale over its normalised lifetime. Useful for particles that shrink as
        /// they die.
        void setScaleModifier(float fromTime, float toTime, Vector3 fromScale, Vector3 toScale, Ease function);
    };
}

#endif //PARTICLES_H