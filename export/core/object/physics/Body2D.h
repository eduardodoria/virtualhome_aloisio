// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef BODY2D_H
#define BODY2D_H

#ifndef DORIAX_PHYSICS_2D
#error "Body2D needs 2D Physics, enabled in Project Settings > Build"
#endif

#include "EntityHandle.h"
#include "math/Vector2.h"
#include "component/Body2DComponent.h"


namespace doriax{

    class Contact2D;
    class Object;

    /// `Body2D` is the 2D rigid-body handle built on top of the Box2D v3 physics library. Obtain one by
    /// calling `object.getBody2D()`. After creating shapes and setting properties, call `load()` to
    /// register the body with the physics world. The body position is synchronized with the parent
    /// Object transform automatically each physics step.
    /// https://docs.doriax.org/reference/classes/body2d/
    class DORIAX_API Body2D: public EntityHandle{
    protected:
        void checkBody(const Body2DComponent& body) const;
        bool refuseBodyChange() const;
        bool deferShapeChange(Body2DComponent& body) const;

    public:
        Body2D(Scene* scene, Entity entity);
        virtual ~Body2D();

        Body2D(const Body2D& rhs);
        Body2D& operator=(const Body2D& rhs);

        b2BodyId getBox2DBody() const;
        b2ShapeId getBox2DShape(size_t index) const;
        b2ChainId getBox2DChain(size_t index) const;

        /// Returns the Object whose entity owns this body.
        Object getAttachedObject();

        /// Returns the pixels-to-meters conversion scale used by Box2D. The physics simulation uses SI
        /// units (meters/kg/seconds); divide pixel distances by this value before passing them to physics
        /// methods, or use the engine's automatic scaling.
        float getPointsToMeterScale() const;

        /// Registers all shapes with the Box2D world and activates the body. Must be called after creating
        /// shapes. Call again to rebuild the body after runtime shape changes.
        void load();

        /// Creates a rectangular polygon shape with corner at the entity's local origin. Returns the shape
        /// index (0-based).
        int createBoxShape(float width, float height);
        /// Creates a rectangular polygon centered at `(width/2, height/2)` relative to the entity origin.
        /// The second overload allows an explicit center offset and pre-rotation.
        int createCenteredBoxShape(float width, float height);
        /// Creates a rectangular polygon centered at `(width/2, height/2)` relative to the entity origin.
        /// The second overload allows an explicit center offset and pre-rotation.
        int createCenteredBoxShape(float width, float height, Vector2 center, float angle);
        /// Creates a rounded rectangle (box with chamfered corners). `radius` specifies the corner rounding
        /// amount.
        int createRoundedBoxShape(float width, float height, float radius);
        /// Creates a convex hull from the given vertices. Box2D requires the shape to be convex; provide
        /// vertices in counter-clockwise order.
        int createPolygonShape(std::vector<Vector2> vertices);
        /// Creates a circle shape at `center` (in local space) with the given `radius`.
        int createCircleShape(Vector2 center, float radius);
        /// Creates a capsule defined by two center points and a radius. Good for characters and rounded
        /// projectiles.
        int createCapsuleShape(Vector2 center1, Vector2 center2, float radius);
        /// Creates a line segment between `point1` and `point2`. It collides on both sides and has no mass.
        /// For outlines made of many edges, use a chain instead.
        int createSegmentShape(Vector2 point1, Vector2 point2);
        // one-sided: counter-clockwise collides outside, clockwise inside
        /// Creates a chain of connected edge segments. When `loop` is `true`, the last point connects back
        /// to the first forming a closed boundary.
        int createChainShape(std::vector<Vector2> vertices, bool loop);
        // boxes over the entity's tiles; set needUpdateShapes after changing tiles
        /// Creates a polygon shape built from the tiles of the Tilemap on the same entity. Tiles that touch
        /// are merged, first into rows and then into blocks of rows with the same width, and each block
        /// becomes one box. Tiles whose rect has `collision` set to `false` are left out.
        int createTilemapShape();

        /// Removes all shapes from the body. Call load again after adding new shapes.
        void removeAllShapes();

        /// Returns currently active contact manifolds for the entire body or for a specific shape. Useful
        /// for manual overlap queries without subscribing to per-frame events. `getShapeContacts` doesn't
        /// work on chain shapes; use `getBodyContacts` for those.
        std::vector<Contact2D> getBodyContacts();
        /// Returns currently active contact manifolds for the entire body or for a specific shape. Useful
        /// for manual overlap queries without subscribing to per-frame events. `getShapeContacts` doesn't
        /// work on chain shapes; use `getBodyContacts` for those.
        std::vector<Contact2D> getShapeContacts(size_t index);

        size_t getNumShapes() const;
        Shape2DType getShapeType(size_t index) const;

        /// Per-shape material properties:
        void setShapeDensity(float density);
        /// Per-shape material properties:
        void setShapeFriction(float friction);
        /// Per-shape material properties:
        void setShapeRestitution(float restitution);
        /// Both have the same two overloads as friction, and are fields of each shape in the editor
        /// (Rolling Resistance, Tangent Speed). A chain takes them on every edge.
        void setShapeRollingResistance(float rollingResistance);
        /// Both have the same two overloads as friction, and are fields of each shape in the editor
        /// (Rolling Resistance, Tangent Speed). A chain takes them on every edge.
        void setShapeTangentSpeed(float tangentSpeed);

        /// Per-shape material properties:
        void setShapeDensity(size_t index, float density);
        /// Per-shape material properties:
        void setShapeFriction(size_t index, float friction);
        /// Per-shape material properties:
        void setShapeRestitution(size_t index, float restitution);
        /// Both have the same two overloads as friction, and are fields of each shape in the editor
        /// (Rolling Resistance, Tangent Speed). A chain takes them on every edge.
        void setShapeRollingResistance(size_t index, float rollingResistance);
        /// Both have the same two overloads as friction, and are fields of each shape in the editor
        /// (Rolling Resistance, Tangent Speed). A chain takes them on every edge.
        void setShapeTangentSpeed(size_t index, float tangentSpeed);

        // no live toggle in Box2D, shapes are rebuilt on the next step
        /// Turns a shape into a sensor: an overlap-only shape that never pushes anything and is reported
        /// through `beginSensorContact2D` / `endSensorContact2D` instead of the contact events. Pickups,
        /// triggers and hurt zones are the typical use. A sensor always has its sensor events enabled, so
        /// the callbacks arrive without further setup; two sensors never report each other. The flag is
        /// also a checkbox on the shape in the editor (Sensor) and the `shapeSensor` property in Lua. Box2D
        /// has no live toggle for it, so changing it rebuilds the body's shapes on the next physics step.
        void setShapeSensor(bool sensor);
        /// Turns a shape into a sensor: an overlap-only shape that never pushes anything and is reported
        /// through `beginSensorContact2D` / `endSensorContact2D` instead of the contact events. Pickups,
        /// triggers and hurt zones are the typical use. A sensor always has its sensor events enabled, so
        /// the callbacks arrive without further setup; two sensors never report each other. The flag is
        /// also a checkbox on the shape in the editor (Sensor) and the `shapeSensor` property in Lua. Box2D
        /// has no live toggle for it, so changing it rebuilds the body's shapes on the next physics step.
        void setShapeSensor(size_t index, bool sensor);

        bool isShapeSensor() const;
        bool isShapeSensor(size_t index) const;

        /// Enable specific collision event callbacks for a shape. See PhysicsSystem events and Events
        /// manual.
        void setShapeEnableHitEvents(bool hitEvents);
        /// Enable specific collision event callbacks for a shape. See PhysicsSystem events and Events
        /// manual.
        void setShapeContactEvents(bool contactEvents);
        /// Enable specific collision event callbacks for a shape. See PhysicsSystem events and Events
        /// manual.
        void setShapePreSolveEvents(bool preSolveEvent);
        /// Enable specific collision event callbacks for a shape. See PhysicsSystem events and Events
        /// manual.
        void setShapeSensorEvents(bool sensorEvents);

        /// Enable specific collision event callbacks for a shape. See PhysicsSystem events and Events
        /// manual.
        void setShapeEnableHitEvents(size_t index, bool hitEvents);
        /// Enable specific collision event callbacks for a shape. See PhysicsSystem events and Events
        /// manual.
        void setShapeContactEvents(size_t index, bool contactEvents);
        /// Enable specific collision event callbacks for a shape. See PhysicsSystem events and Events
        /// manual.
        void setShapePreSolveEvents(size_t index, bool preSolveEvent);
        /// Enable specific collision event callbacks for a shape. See PhysicsSystem events and Events
        /// manual.
        void setShapeSensorEvents(size_t index, bool sensorEvents);

        float getShapeDensity() const;
        float getShapeFriction() const;
        float getShapeRestitution() const;
        float getShapeRollingResistance() const;
        float getShapeTangentSpeed() const;

        float getShapeDensity(size_t index) const;
        float getShapeFriction(size_t index) const;
        float getShapeRestitution(size_t index) const;
        float getShapeRollingResistance(size_t index) const;
        float getShapeTangentSpeed(size_t index) const;

        bool isShapeEnableHitEvents() const;
        bool isShapeContactEvents() const;
        bool isShapePreSolveEvents() const;
        bool isShapeSensorEvents() const;

        bool isShapeEnableHitEvents(size_t index) const;
        bool isShapeContactEvents(size_t index) const;
        bool isShapePreSolveEvents(size_t index) const;
        bool isShapeSensorEvents(size_t index) const;

        // Body pose in world space. The transform only reaches the body between fixed
        // steps, so place a body from onFixedUpdate with these instead of Object.
        /// The body's own pose in world space, read from and written straight to the simulation, and the
        /// only way to place a body from `onFixedUpdate`. Setting either also updates the entity Object
        /// transform so rendering follows and the next step does not undo the move. Both wake the body.
        /// Box2D owns only X and Y, so the Transform's Z is left untouched.
        void setPosition(Vector2 position);
        /// The body's own pose in world space, read from and written straight to the simulation, and the
        /// only way to place a body from `onFixedUpdate`. Setting either also updates the entity Object
        /// transform so rendering follows and the next step does not undo the move. Both wake the body.
        /// Box2D owns only X and Y, so the Transform's Z is left untouched.
        void setAngle(float angle);
        /// Current velocity of the center of mass in points per second — the same units as positions, so
        /// `setLinearVelocity(Vector2(300, 0))` crosses 300 points in one second. Forces and impulses are
        /// not converted: they stay in Box2D units (Newtons on the meter-scaled body).
        void setLinearVelocity(Vector2 linearVelocity);
        /// Current angular velocity in radians per second (regardless of `Engine::useDegrees`).
        void setAngularVelocity(float angularVelocity);
        /// Drag coefficients that slow down translation and rotation over time. Values in `[0, ∞)`. Zero
        /// means no damping.
        void setLinearDamping(float linearDamping);
        /// Drag coefficients that slow down translation and rotation over time. Values in `[0, ∞)`. Zero
        /// means no damping.
        void setAngularDamping(float angularDamping);
        void setEnableSleep(bool enableSleep);
        void setAwake(bool awake);
        /// When `true`, the body cannot rotate. Useful for top-down characters that should always stay
        /// upright. It is the rotation lock of setMotionLocks.
        void setFixedRotation(bool fixedRotation);
        /// Stops the body moving along world X, along world Y, or rotating. A locked axis ignores gravity,
        /// forces and contacts; the others move as usual. A character that only falls, or a piston that
        /// only slides sideways, is one lock away. The rotation lock is fixedRotation. The locks live on
        /// the loaded body, so set them after load.
        void setMotionLocks(bool linearX, bool linearY, bool angularZ);
        /// Enables continuous collision detection (CCD) for fast-moving objects that might tunnel through
        /// thin geometry in a single time step.
        void setBullet(bool bullet);
        /// Sets the body simulation mode. See BodyType. Must be set before calling load or changed at
        /// runtime by re-loading the body.
        void setType(BodyType type);
        void setEnabled(bool enabled);
        /// Multiplier applied to global gravity for this body. `0` means the body is unaffected by gravity;
        /// negative values invert gravity.
        void setGravityScale(float gravityScale);

        /// The body's own pose in world space, read from and written straight to the simulation, and the
        /// only way to place a body from `onFixedUpdate`. Setting either also updates the entity Object
        /// transform so rendering follows and the next step does not undo the move. Both wake the body.
        /// Box2D owns only X and Y, so the Transform's Z is left untouched.
        Vector2 getPosition() const;
        /// The body's own pose in world space, read from and written straight to the simulation, and the
        /// only way to place a body from `onFixedUpdate`. Setting either also updates the entity Object
        /// transform so rendering follows and the next step does not undo the move. Both wake the body.
        /// Box2D owns only X and Y, so the Transform's Z is left untouched.
        float getAngle() const;
        /// Current velocity of the center of mass in points per second — the same units as positions, so
        /// `setLinearVelocity(Vector2(300, 0))` crosses 300 points in one second. Forces and impulses are
        /// not converted: they stay in Box2D units (Newtons on the meter-scaled body).
        Vector2 getLinearVelocity() const;
        /// Current angular velocity in radians per second (regardless of `Engine::useDegrees`).
        float getAngularVelocity() const;
        /// Drag coefficients that slow down translation and rotation over time. Values in `[0, ∞)`. Zero
        /// means no damping.
        float getLinearDamping() const;
        /// Drag coefficients that slow down translation and rotation over time. Values in `[0, ∞)`. Zero
        /// means no damping.
        float getAngularDamping() const;
        bool isEnableSleep() const;
        bool isAwake() const;
        /// When `true`, the body cannot rotate. Useful for top-down characters that should always stay
        /// upright. It is the rotation lock of setMotionLocks.
        bool isFixedRotation() const;
        bool isLinearXLocked() const;
        bool isLinearYLocked() const;
        /// Enables continuous collision detection (CCD) for fast-moving objects that might tunnel through
        /// thin geometry in a single time step.
        bool isBullet() const;
        /// Sets the body simulation mode. See BodyType. Must be set before calling load or changed at
        /// runtime by re-loading the body.
        BodyType getType() const;
        bool isEnabled() const;
        /// Multiplier applied to global gravity for this body. `0` means the body is unaffected by gravity;
        /// negative values invert gravity.
        float getGravityScale() const;

        /// Configures collision filtering using bitmasks. A body collides with another only if `(a.category
        /// & b.mask) != 0` and `(b.category & a.mask) != 0`.
        void setBitsFilter(uint16_t categoryBits, uint16_t maskBits);
        /// Configures collision filtering using bitmasks. A body collides with another only if `(a.category
        /// & b.mask) != 0` and `(b.category & a.mask) != 0`.
        void setBitsFilter(size_t shapeIndex, uint16_t categoryBits, uint16_t maskBits);

        void setCategoryBitsFilter(uint16_t categoryBits);
        void setMaskBitsFilter(uint16_t maskBits);
        void setGroupIndexFilter(int16_t groupIndex);

        void setCategoryBitsFilter(size_t shapeIndex, uint16_t categoryBits);
        void setMaskBitsFilter(size_t shapeIndex, uint16_t maskBits);
        void setGroupIndexFilter(size_t shapeIndex, int16_t groupIndex);

        uint16_t getCategoryBitsFilter() const;
        uint16_t getMaskBitsFilter() const;
        int16_t getGroupIndexFilter() const;

        uint16_t getCategoryBitsFilter(size_t shapeIndex) const;
        uint16_t getMaskBitsFilter(size_t shapeIndex) const;
        int16_t getGroupIndexFilter(size_t shapeIndex) const;

        float getMass() const;
        float getRotationalInertia() const;

        /// Recomputes mass and inertia from the attached shapes' density values. Call after changing
        /// `setShapeDensity` at runtime.
        void applyMassFromShapes();

        // Cleared by each fixed step: apply from onFixedUpdate, unscaled by dt.
        // Center force needs applyForceToCenter (Body3D is the reverse).
        /// Applies a force (in Newtons) at a given world-space `point`. Pass `wake = true` to activate a
        /// sleeping body.
        void applyForce(const Vector2& force, const Vector2& point, bool wake);
        /// Applies a force at the body's center of mass; produces linear acceleration but no torque.
        void applyForceToCenter(const Vector2& force, bool wake);
        /// Applies a rotational force. Positive values spin counter-clockwise.
        void applyTorque(float torque, bool wake);
        /// Instantaneous velocity changes (Δv = impulse / mass). Prefer impulses over forces for one-shot
        /// events like jumps.
        void applyLinearImpulse(const Vector2& impulse, const Vector2& point, bool wake);
        /// Instantaneous velocity changes (Δv = impulse / mass). Prefer impulses over forces for one-shot
        /// events like jumps.
        void applyLinearImpulseToCenter(const Vector2& impulse, bool wake);
        /// Instantaneous angular velocity change.
        void applyAngularImpulse(float impulse, bool wake);
    };
}

#endif //BODY2D_H