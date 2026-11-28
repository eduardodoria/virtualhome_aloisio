// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef BODY3D_H
#define BODY3D_H

#ifndef DORIAX_PHYSICS_3D
#error "Body3D needs 3D Physics, enabled in Project Settings > Build"
#endif

#include "Collider3D.h"
#include "math/Vector2.h"
#include "component/Body3DComponent.h"

#include "Jolt/Jolt.h"
#include "Jolt/Physics/Body/Body.h"
#include "Jolt/Physics/Body/BodyInterface.h"

namespace doriax{

    struct DORIAX_API SubmergedVolume3D{
        float totalVolume = 0.0f;
        float submergedVolume = 0.0f;
        float fraction = 0.0f;
        Vector3 centerOfBuoyancy = Vector3::ZERO; // world space
    };

    /// `Body3D` is the 3D rigid-body handle built on top of the Jolt Physics library. Obtain one by
    /// calling `object.getBody3D()`. Create one or more shapes, set the body type and material
    /// properties, then call `load()` to register with the physics world. The body transform is
    /// synchronized with the parent Object each physics step.
    /// https://docs.doriax.org/reference/classes/body3d/
    class DORIAX_API Body3D: public Collider3D{
    protected:
        void checkBody(const Body3DComponent& body) const;

        void applyAllowedDOFs(JPH::EAllowedDOFs allowedDOFs);

        const JPH::BodyLockInterface& getBodyLockInterface() const;
        JPH::BodyInterface& getBodyInterface() const;

    public:
        Body3D(Scene* scene, Entity entity);
        virtual ~Body3D();

        Body3D(const Body3D& rhs);
        Body3D& operator=(const Body3D& rhs);

        const JPH::Body& getJoltBody() const;
        JPH::Body& getJoltBodyWrite() const;
        JPH::Body* getJoltBodyNoLock() const;

        /// Registers the body and all its shapes with the Jolt physics world. Must be called after defining
        /// shapes. Re-call if shapes change at runtime.
        void load();

        /// Creates a solid box collider. Returns the shape index. The offset overload positions the shape
        /// relative to the entity origin.
        int createBoxShape(float width, float height, float depth);
        /// Creates a solid box collider. Returns the shape index. The offset overload positions the shape
        /// relative to the entity origin.
        int createBoxShape(Vector3 position, Quaternion rotation, float width, float height, float depth);
        /// Creates a sphere collider. Spheres are the cheapest shape to simulate.
        int createSphereShape(float radius);
        /// Creates a sphere collider. Spheres are the cheapest shape to simulate.
        int createSphereShape(Vector3 position, Quaternion rotation, float radius);
        /// Creates a vertical capsule (hemisphere-capped cylinder). Standard character controller shape.
        int createCapsuleShape(float halfHeight, float radius);
        /// Creates a vertical capsule (hemisphere-capped cylinder). Standard character controller shape.
        int createCapsuleShape(Vector3 position, Quaternion rotation, float halfHeight, float radius);
        /// Capsule with different radii at each end. Useful for cones, bullets, and stylised characters.
        int createTaperedCapsuleShape(float halfHeight, float topRadius, float bottomRadius);
        /// Capsule with different radii at each end. Useful for cones, bullets, and stylised characters.
        int createTaperedCapsuleShape(Vector3 position, Quaternion rotation, float halfHeight, float topRadius, float bottomRadius);
        /// Upright cylinder collider. Less stable than capsules on uneven ground; prefer capsules for
        /// characters.
        int createCylinderShape(float halfHeight, float radius);
        /// Upright cylinder collider. Less stable than capsules on uneven ground; prefer capsules for
        /// characters.
        int createCylinderShape(Vector3 position, Quaternion rotation, float halfHeight, float radius);
        /// Creates a convex hull from the mesh vertices (no-argument form) or from explicit vertices. Must
        /// be convex; Jolt computes the hull automatically.
        int createConvexHullShape();
        /// Creates a convex hull from the mesh vertices (no-argument form) or from explicit vertices. Must
        /// be convex; Jolt computes the hull automatically.
        int createConvexHullShape(std::vector<Vector3> vertices);
        /// Creates a convex hull from the mesh vertices (no-argument form) or from explicit vertices. Must
        /// be convex; Jolt computes the hull automatically.
        int createConvexHullShape(Vector3 position, Quaternion rotation, std::vector<Vector3> vertices);
        /// Creates a static triangle-mesh collider. Mesh shapes can only be STATIC. Use convex hull for
        /// dynamic objects. For a large mesh, setShapeBuildQuality trades query speed for a faster build.
        int createMeshShape();
        /// Creates a static triangle-mesh collider. Mesh shapes can only be STATIC. Use convex hull for
        /// dynamic objects. For a large mesh, setShapeBuildQuality trades query speed for a faster build.
        int createMeshShape(std::vector<Vector3> vertices, std::vector<uint16_t> indices);
        /// Creates a static triangle-mesh collider. Mesh shapes can only be STATIC. Use convex hull for
        /// dynamic objects. For a large mesh, setShapeBuildQuality trades query speed for a faster build.
        int createMeshShape(Vector3 position, Quaternion rotation, std::vector<Vector3> vertices, std::vector<uint16_t> indices);
        /// Creates a height-field collider sized to the terrain mesh in the entity. Used with the Terrain
        /// class. `samplesSize` controls the resolution grid. setShapeBitsPerSample sets how precisely each
        /// height is stored.
        int createHeightFieldShape();
        /// Creates a height-field collider sized to the terrain mesh in the entity. Used with the Terrain
        /// class. `samplesSize` controls the resolution grid. setShapeBitsPerSample sets how precisely each
        /// height is stored.
        int createHeightFieldShape(unsigned int samplesSize);
        //TODO:
        // MutableCompoundShape

        size_t getNumShapes() const;
        Shape3DType getShapeType(size_t index) const;

        /// Sets the density (kg/m³) used to compute mass. Call after adding shapes and before load, or call
        /// load again after runtime changes.
        void setShapeDensity(float density);
        /// Sets the density (kg/m³) used to compute mass. Call after adding shapes and before load, or call
        /// load again after runtime changes.
        void setShapeDensity(size_t index, float density);
        float getShapeDensity() const;
        float getShapeDensity(size_t index) const;

        /// How many bits a height-field shape stores for each height, from `1` to `16` (default `8`). The
        /// heights are kept in blocks of samples, and the bits divide each block's own height range, so 8
        /// bits already give small steps on gentle ground. More bits make collision follow steep terrain
        /// closer and take more memory. The shape is rebuilt on the next update. In the editor it is Bits
        /// Per Sample on a heightfield shape.
        void setShapeBitsPerSample(size_t index, unsigned int bitsPerSample);
        unsigned int getShapeBitsPerSample(size_t index) const;
        /// How a mesh shape builds its collision tree: see Shape3DBuildQuality. The default favors runtime
        /// performance, which suits level geometry built once. `FAVOR_BUILD_SPEED` makes a large mesh load
        /// sooner, for example on the web, at a cost on every collision and ray cast against it. The shape
        /// is rebuilt on the next update. In the editor it is Build Quality on a mesh shape.
        void setShapeBuildQuality(size_t index, Shape3DBuildQuality buildQuality);
        Shape3DBuildQuality getShapeBuildQuality(size_t index) const;

        /// Simulation mode. See BodyType. Can be changed at runtime to switch between, e.g., KINEMATIC and
        /// DYNAMIC.
        void setType(BodyType type);
        /// Simulation mode. See BodyType. Can be changed at runtime to switch between, e.g., KINEMATIC and
        /// DYNAMIC.
        BodyType getType() const;

        /// Collision detection mode. See Body3DMotionQuality.
        void setMotionQuality(Body3DMotionQuality motionQuality);
        /// Collision detection mode. See Body3DMotionQuality.
        Body3DMotionQuality getMotionQuality() const;

        bool canBeKinematicOrDynamic() const;

        void activate();
        void deactivate();

        /// When `true`, the body acts as a trigger volume: overlapping bodies generate contact events but
        /// no physical impulse is applied.
        bool isSensor() const;
        /// When `true`, the body acts as a trigger volume: overlapping bodies generate contact events but
        /// no physical impulse is applied.
        void setIsSensor(bool sensor);

        /// When `true`, this kinematic body generates collision reports against static and other kinematic
        /// bodies (normally skipped for performance).
        bool isCollideKinematicVsNonDynamic() const;
        /// When `true`, this kinematic body generates collision reports against static and other kinematic
        /// bodies (normally skipped for performance).
        void setCollideKinematicVsNonDynamic(bool collideKinematicVsNonDynamic);

        /// Constrain which degrees of freedom the body can move in.
        void setAllowedDOFsAll();
        /// Constrain which degrees of freedom the body can move in.
        void setAllowedDOFs2DPlane();
        /// Constrain which degrees of freedom the body can move in.
        void setAllowedDOFs(bool translationX, bool translationY, bool translationZ, bool rotationX, bool rotationY, bool rotationZ);

        /// The body's mass in kilograms. The setter scales the inertia by the same factor, so a body made
        /// heavier also gets harder to spin. Set it after calling load; see setMass. The getter returns the
        /// mass the body has now, including a change from `setMass` or setOverrideMassAndInertia; for a
        /// static body it returns the mass its shapes would give.
        float getMass() const;
        // Live body only, lost on reload; persist mass via Shape3D::density.
        /// `setMass` changes only the live body: a body reload computes the mass from the shapes again. To
        /// keep a mass, set it through the shape density or the solid-box override.
        void setMass(float mass);

        /// `setMass` changes only the live body: a body reload computes the mass from the shapes again. To
        /// keep a mass, set it through the shape density or the solid-box override.
        void setOverrideMassAndInertia(Vector3 solidBoxSize, float solidBoxDensity);

        /// Scales the global gravity for this body. `0` = gravity-free, `2` = double gravity.
        float getGravityFactor() const;
        /// Scales the global gravity for this body. `0` = gravity-free, `2` = double gravity.
        void setGravityFactor(float gravityFactor);

        // applied each fixed step while the body is in a Water
        /// How the body floats in a Water. `buoyancy` compares the water's density to the body's: `1` is
        /// neutral, more floats and less sinks. `0` (the default) ignores the water. `waterDrag` is how
        /// much the water slows the body down, and `waterAngularDrag` how much it slows its rotation.
        float getBuoyancy() const;
        /// How the body floats in a Water. `buoyancy` compares the water's density to the body's: `1` is
        /// neutral, more floats and less sinks. `0` (the default) ignores the water. `waterDrag` is how
        /// much the water slows the body down, and `waterAngularDrag` how much it slows its rotation.
        void setBuoyancy(float buoyancy);

        float getWaterDrag() const;
        void setWaterDrag(float waterDrag);

        float getWaterAngularDrag() const;
        void setWaterAngularDrag(float waterAngularDrag);

        void setBitsFilter(uint16_t category, uint16_t mask);

        /// Collision layer filtering bitmasks. A collision occurs only when `(a.category & b.mask) != 0`.
        uint16_t getCategoryBitsFilter() const;
        /// Collision layer filtering bitmasks. A collision occurs only when `(a.category & b.mask) != 0`.
        void setCategoryBitsFilter(uint16_t category);

        /// Collision layer filtering bitmasks. A collision occurs only when `(a.category & b.mask) != 0`.
        uint16_t getMaskBitsFilter() const;
        /// Collision layer filtering bitmasks. A collision occurs only when `(a.category & b.mask) != 0`.
        void setMaskBitsFilter(uint16_t mask);

        /// Group index for disabling self-collision within a group (e.g. ragdoll bones).
        uint32_t getCollisionGroupID() const;
        /// Group index for disabling self-collision within a group (e.g. ragdoll bones).
        void setCollisionGroupID(uint32_t group);

        bool isAllowSleeping() const;
        void setAllowSleeping(bool allowSleeping);

        /// Surface material properties shared across all shapes on this body. Friction `[0, ∞)` controls
        /// sliding resistance; restitution `[0, 1]` controls bounciness.
        float getFriction() const;
        /// Surface material properties shared across all shapes on this body. Friction `[0, ∞)` controls
        /// sliding resistance; restitution `[0, 1]` controls bounciness.
        void setFriction(float friction);

        /// Surface material properties shared across all shapes on this body. Friction `[0, ∞)` controls
        /// sliding resistance; restitution `[0, 1]` controls bounciness.
        float getRestitution() const;
        /// Surface material properties shared across all shapes on this body. Friction `[0, ∞)` controls
        /// sliding resistance; restitution `[0, 1]` controls bounciness.
        void setRestitution(float restitution);

        // Body pose in world space. The transform only reaches the body between fixed
        // steps, so place a body from onFixedUpdate with these instead of Object.
        /// The body's own pose in world space, read from and written straight to the simulation, and the
        /// only way to place a body from `onFixedUpdate`. Setting either also updates the entity Object
        /// transform so rendering follows and the next step does not undo the move. Both wake the body.
        Vector3 getPosition() const;
        /// The body's own pose in world space, read from and written straight to the simulation, and the
        /// only way to place a body from `onFixedUpdate`. Setting either also updates the entity Object
        /// transform so rendering follows and the next step does not undo the move. Both wake the body.
        void setPosition(Vector3 position);

        /// The body's own pose in world space, read from and written straight to the simulation, and the
        /// only way to place a body from `onFixedUpdate`. Setting either also updates the entity Object
        /// transform so rendering follows and the next step does not undo the move. Both wake the body.
        Quaternion getRotation() const;
        /// The body's own pose in world space, read from and written straight to the simulation, and the
        /// only way to place a body from `onFixedUpdate`. Setting either also updates the entity Object
        /// transform so rendering follows and the next step does not undo the move. Both wake the body.
        void setRotation(Quaternion rotation);

        /// Current velocity vectors. Linear velocity is in world units/second; angular velocity is in
        /// radians/second around each world axis.
        Vector3 getLinearVelocity() const;
        /// Current velocity vectors. Linear velocity is in world units/second; angular velocity is in
        /// radians/second around each world axis.
        void setLinearVelocity(Vector3 linearVelocity);
        /// Velocity setters that clamp the new value to the body's configured speed limits (set in Jolt
        /// body settings). Safer for kinematic controllers.
        void setLinearVelocityClamped(Vector3 linearVelocity);

        /// Current velocity vectors. Linear velocity is in world units/second; angular velocity is in
        /// radians/second around each world axis.
        Vector3 getAngularVelocity() const;
        /// Current velocity vectors. Linear velocity is in world units/second; angular velocity is in
        /// radians/second around each world axis.
        void setAngularVelocity(Vector3 angularVelocity);
        /// Velocity setters that clamp the new value to the body's configured speed limits (set in Jolt
        /// body settings). Safer for kinematic controllers.
        void setAngularVelocityClamped(Vector3 angularVelocity);

        // center of mass
        Vector3 getPointVelocityCOM(Vector3 pointRelativeToCOM) const;
        /// Returns the velocity of a world-space point on the body, including the contribution of angular
        /// velocity. Use for precise impact and dragging calculations.
        Vector3 getPointVelocity(Vector3 point) const;

        Vector3 getAccumulatedForce() const;
        Vector3 getAccumulatedTorque() const;
        Matrix4 getInverseInertia() const;

        // Cleared by each fixed step: apply from onFixedUpdate, unscaled by dt.
        // Single-vector overload is the center force (no applyForceToCenter).
        /// Applies a force in Newtons each simulation step. The single-argument overload applies force at
        /// the center of mass (no torque). The two-argument overload applies force at a world-space point,
        /// potentially generating torque.
        void applyForce(const Vector3& force);
        /// Applies a force in Newtons each simulation step. The single-argument overload applies force at
        /// the center of mass (no torque). The two-argument overload applies force at a world-space point,
        /// potentially generating torque.
        void applyForce(const Vector3& force, const Vector3& point);
        /// Applies a torque (Nm) to rotate the body. The vector direction defines the rotation axis (right-
        /// hand rule).
        void applyTorque(const Vector3& torque);
        /// Instantaneous velocity change. Prefer impulses over forces for one-shot events (jumps,
        /// explosions, hits).
        void applyImpulse(const Vector3& impulse);
        /// Instantaneous velocity change. Prefer impulses over forces for one-shot events (jumps,
        /// explosions, hits).
        void applyImpulse(const Vector3& impulse, const Vector3& point);
        /// Instantaneous angular velocity change. Useful for spinning objects on impact.
        void applyAngularImpulse(const Vector3& angularImpulse);
        /// Simulates buoyancy for a body partially submerged in a fluid. Returns `true` if the body
        /// intersects the water plane. Only a dynamic body is pushed, and a sleeping one wakes up. Call
        /// once per physics step with the water plane data. A body in a Water gets this every fixed step
        /// from its buoyancy settings, so call it yourself only for fluids that are not a Water component.
        bool applyBuoyancyImpulse(const Vector3& surfacePosition, const Vector3& surfaceNormal, const float buoyancy, const float linearDrag, const float angularDrag, const Vector3& fluidVelocity, const Vector3& gravity, const float deltaTime);
        // surfaceNormal points up, out of the fluid
        /// How much of the body lies below a fluid surface, given as a plane through `surfacePosition`
        /// whose `surfaceNormal` points up, out of the fluid. Returns a SubmergedVolume3D with the volumes,
        /// the submerged `fraction` and the centre of buoyancy. It only reads the body, so it applies no
        /// force: use it for gameplay, such as a splash when `fraction` first rises above `0`, or a sinking
        /// state once it nears `1`. It works for any body type, but not for a body with a mesh or height-
        /// field shape, which has no volume: that call logs an error and returns zeros.
        SubmergedVolume3D getSubmergedVolume(const Vector3& surfacePosition, const Vector3& surfaceNormal) const;

        /// Returns the world-space position of the center of mass, which may differ from the entity origin
        /// if shapes are offset.
        Vector3 getCenterOfMassPosition();
    };
}

#endif //BODY3D_H