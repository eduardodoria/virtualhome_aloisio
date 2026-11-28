// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef CHARACTER3D_H
#define CHARACTER3D_H

#ifndef DORIAX_PHYSICS_3D
#error "Character3D needs 3D Physics, enabled in Project Settings > Build"
#endif

#include "Collider3D.h"
#include "component/Character3DComponent.h"

namespace doriax{

    /// `Character3D` moves a 3D character over the physics world: it walks along the ground, climbs
    /// steps, walks up ramps that are not too steep, slides down the ones that are, keeps to the ground
    /// going down, rides moving platforms, pushes dynamic bodies and falls with gravity. It is built on
    /// Jolt Physics' CharacterVirtual, so it is not a rigid body: it never tips over, never bounces and
    /// never slides on its own when it stands still.
    /// https://docs.doriax.org/reference/classes/character3d/
    class DORIAX_API Character3D: public Collider3D{
    protected:
        void checkCharacter(const Character3DComponent& character) const;

    public:
        Character3D(Scene* scene, Entity entity);
        virtual ~Character3D();

        Character3D(const Character3D& rhs);
        Character3D& operator=(const Character3D& rhs);

        JPH::CharacterVirtual* getJoltCharacter() const;

        /// Rebuilds the character from its Character3DComponent. Call it after changing a component value
        /// that only applies when the character is built: `height`, `radius`, `padding` or `innerBody`. The
        /// physics system builds the character on its own when the scene loads, and the methods that read
        /// the character build it when a script's `init` runs first. Setting position or calling setShape
        /// before then only sets where and how it will be built. A character that cannot be built, such as
        /// one scaled to zero, is tried again when its scale changes.
        void load();

        // along the ground, kept until changed
        /// The velocity the character walks with, in world units per second. Only its horizontal part is
        /// used, so a direction from the camera can be passed as it is. It is kept until changed: set it
        /// every frame from input, and set it to zero to stop. Below 1 cm/s the character counts as
        /// standing still, so input eased toward zero does not leave it creeping down a slope it can walk.
        Vector3 getMoveVelocity() const;
        /// The velocity the character walks with, in world units per second. Only its horizontal part is
        /// used, so a direction from the camera can be passed as it is. It is kept until changed: set it
        /// every frame from input, and set it to zero to stop. Below 1 cm/s the character counts as
        /// standing still, so input eased toward zero does not leave it creeping down a slope it can walk.
        void setMoveVelocity(Vector3 moveVelocity);

        // leaves the ground with this up speed at the next step
        /// At the next fixed step the character leaves with this upward speed, added to the velocity of the
        /// ground it stands on. It does not check the ground itself: call it when isOnGround is true, or
        /// count jumps for a double jump. A ceiling stops the rise at once.
        void jump(float speed);

        /// The velocity the last step moved the character with, gravity, jumps and the ground's velocity
        /// included. Walls and the ground stop the character without changing it: walking, it reads a small
        /// downward speed, and against a wall the full walking speed. Standing still on ground that does
        /// not move, it reads zero. Use the ground state to tell standing from falling.
        Vector3 getLinearVelocity() const;
        /// The velocity the last step moved the character with, gravity, jumps and the ground's velocity
        /// included. Walls and the ground stop the character without changing it: walking, it reads a small
        /// downward speed, and against a wall the full walking speed. Standing still on ground that does
        /// not move, it reads zero. Use the ground state to tell standing from falling.
        void setLinearVelocity(Vector3 linearVelocity);

        // feet in world space
        /// The feet of the character, in world space. Setting it teleports the character and the entity's
        /// transform at once and finds its contacts again, so `isOnGround` is right before the next step.
        /// Called from a physics callback, such as a sensor's `onContactAdded3D`, the teleport waits for
        /// the next step.
        Vector3 getPosition() const;
        /// The feet of the character, in world space. Setting it teleports the character and the entity's
        /// transform at once and finds its contacts again, so `isOnGround` is right before the next step.
        /// Called from a physics callback, such as a sensor's `onContactAdded3D`, the teleport waits for
        /// the next step.
        void setPosition(Vector3 position);

        Character3DGroundState getGroundState() const;
        bool isOnGround() const;
        // on the ground or on a slope too steep to walk
        bool isSupported() const;
        Vector3 getGroundPosition() const;
        Vector3 getGroundNormal() const;
        Vector3 getGroundVelocity() const;
        Entity getGroundEntity() const;
        bool isSlopeTooSteep(Vector3 normal) const;

        // false when it does not fit, like under a low ceiling
        /// Changes the capsule while the character keeps playing, for example to crouch. It returns `false`
        /// and keeps the old capsule when the new one would not fit where the character stands, so a
        /// crouching character cannot stand up under a low ceiling. Like the component values, the sizes
        /// are scaled by the entity's scale. It cannot be called from a physics callback. On a character
        /// that is not built yet, it sets the size it will be built with and returns `true`.
        bool setShape(float height, float radius);
        float getHeight() const;
        float getRadius() const;

        /// The steepest ground, in degrees, that the character walks on. Steeper ground reports
        /// `ON_STEEP_GROUND`: the character slides down it and walking into it does not climb it.
        float getMaxSlopeAngle() const;
        /// The steepest ground, in degrees, that the character walks on. Steeper ground reports
        /// `ON_STEEP_GROUND`: the character slides down it and walking into it does not climb it.
        void setMaxSlopeAngle(float maxSlopeAngle);

        // from the bottom of the lower sphere, lower drops it off edges sooner, never under maxSlopeAngle
        /// How far up the rounded bottom of the capsule, in degrees from its lowest point, a contact still
        /// holds the character up. It places what Jolt Physics calls the supporting volume: above it, what
        /// the capsule touches can block the character but never carries it. The default `90` reaches the
        /// middle of the lower sphere.
        float getSupportAngle() const;
        /// How far up the rounded bottom of the capsule, in degrees from its lowest point, a contact still
        /// holds the character up. It places what Jolt Physics calls the supporting volume: above it, what
        /// the capsule touches can block the character but never carries it. The default `90` reaches the
        /// middle of the lower sphere.
        void setSupportAngle(float supportAngle);

        /// `stepUp` is the highest step, in world units, that the character climbs while walking. The
        /// rounded bottom of the capsule rides over a low edge by itself, up to about `radius * (1 -
        /// cos(maxSlopeAngle))` (0.09 m for the default capsule), and that height adds to `stepUp` on a
        /// sharp edge. `0` leaves only what the rounded bottom climbs.
        float getStepUp() const;
        /// `stepUp` is the highest step, in world units, that the character climbs while walking. The
        /// rounded bottom of the capsule rides over a low edge by itself, up to about `radius * (1 -
        /// cos(maxSlopeAngle))` (0.09 m for the default capsule), and that height adds to `stepUp` on a
        /// sharp edge. `0` leaves only what the rounded bottom climbs.
        void setStepUp(float stepUp);

        /// `stepUp` is the highest step, in world units, that the character climbs while walking. The
        /// rounded bottom of the capsule rides over a low edge by itself, up to about `radius * (1 -
        /// cos(maxSlopeAngle))` (0.09 m for the default capsule), and that height adds to `stepUp` on a
        /// sharp edge. `0` leaves only what the rounded bottom climbs.
        float getStepDown() const;
        /// `stepUp` is the highest step, in world units, that the character climbs while walking. The
        /// rounded bottom of the capsule rides over a low edge by itself, up to about `radius * (1 -
        /// cos(maxSlopeAngle))` (0.09 m for the default capsule), and that height adds to `stepUp` on a
        /// sharp edge. `0` leaves only what the rounded bottom climbs.
        void setStepDown(float stepDown);

        /// `mass` (kg) is the weight the character puts on dynamic bodies it stands on. `maxStrength` (N)
        /// is the force it pushes dynamic bodies with when it walks into them: a body heavier than that
        /// force can move against its friction stays where it is.
        float getMass() const;
        /// `mass` (kg) is the weight the character puts on dynamic bodies it stands on. `maxStrength` (N)
        /// is the force it pushes dynamic bodies with when it walks into them: a body heavier than that
        /// force can move against its friction stays where it is.
        void setMass(float mass);

        /// `mass` (kg) is the weight the character puts on dynamic bodies it stands on. `maxStrength` (N)
        /// is the force it pushes dynamic bodies with when it walks into them: a body heavier than that
        /// force can move against its friction stays where it is.
        float getMaxStrength() const;
        /// `mass` (kg) is the weight the character puts on dynamic bodies it stands on. `maxStrength` (N)
        /// is the force it pushes dynamic bodies with when it walks into them: a body heavier than that
        /// force can move against its friction stays where it is.
        void setMaxStrength(float maxStrength);

        /// Scales the scene's 3D gravity for this character. `0` makes it fly where moveVelocity and
        /// linearVelocity take it.
        float getGravityFactor() const;
        /// Scales the scene's 3D gravity for this character. `0` makes it fly where moveVelocity and
        /// linearVelocity take it.
        void setGravityFactor(float gravityFactor);

        // 1 steers in the air as on the ground, 0 keeps the momentum
        /// How much the character steers in the air, from `0` to `1`. `1` moves it in the air as on the
        /// ground. `0` keeps the horizontal velocity it had when it left the ground, so a jump follows its
        /// arc whatever the input. Values in between steer from that velocity towards moveVelocity at every
        /// fixed step.
        float getAirControl() const;
        /// How much the character steers in the air, from `0` to `1`. `1` moves it in the air as on the
        /// ground. `0` keeps the horizontal velocity it had when it left the ground, so a jump follows its
        /// arc whatever the input. Values in between steer from that velocity towards moveVelocity at every
        /// fixed step.
        void setAirControl(float airControl);

        // a kinematic character only follows its Transform
        /// A kinematic character is not simulated: no gravity, no `moveVelocity`, no jump. It stays where
        /// its Transform is and follows it when a script or an animation moves the entity, and its inner
        /// body still blocks other bodies. On a multiplayer client the engine sets it for the characters
        /// that follow the server.
        bool isKinematic() const;
        /// A kinematic character is not simulated: no gravity, no `moveVelocity`, no jump. It stays where
        /// its Transform is and follows it when a script or an animation moves the entity, and its inner
        /// body still blocks other bodies. On a multiplayer client the engine sets it for the characters
        /// that follow the server.
        void setKinematic(bool kinematic);
    };
}

#endif //CHARACTER3D_H
