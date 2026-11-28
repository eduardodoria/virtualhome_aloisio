// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef JOINT2D_H
#define JOINT2D_H

#include "EntityHandle.h"

namespace doriax{

    /// https://docs.doriax.org/reference/classes/joint2d/
    class DORIAX_API Joint2D: public EntityHandle{
    public:
        Joint2D(Scene* scene);
        Joint2D(Scene* scene, Entity entity);
        virtual ~Joint2D();

        Joint2D(const Joint2D& rhs);
        Joint2D& operator=(const Joint2D& rhs);

        b2JointId getBox2DJoint() const;

        /// Keeps two bodies at the distance their anchors have when the joint is created. The first form
        /// anchors at each body's position, the second takes anchors in world space. With `rope` set to
        /// `true` the joint acts like a rope: the bodies can move closer, but never farther apart than that
        /// distance. This is the Rope option of a Distance joint in the editor.
        void setDistanceJoint(Entity bodyA, Entity bodyB);
        /// Keeps two bodies at the distance their anchors have when the joint is created. The first form
        /// anchors at each body's position, the second takes anchors in world space. With `rope` set to
        /// `true` the joint acts like a rope: the bodies can move closer, but never farther apart than that
        /// distance. This is the Rope option of a Distance joint in the editor.
        void setDistanceJoint(Entity bodyA, Entity bodyB, Vector2 worldAnchorOnBodyA, Vector2 worldAnchorOnBodyB, bool rope);
        void setRevoluteJoint(Entity bodyA, Entity bodyB, Vector2 worldAnchor);
        void setPrismaticJoint(Entity bodyA, Entity bodyB, Vector2 worldAnchor, Vector2 worldAxis);
        //void setPulleyJoint(Entity bodyA, Entity bodyB, Vector2 groundAnchorA, Vector2 groundAnchorB, Vector2 worldAnchorOnBodyA, Vector2 worldAnchorOnBodyB, Vector2 worldAxis, float ratio);
        //void setGearJoint(Entity bodyA, Entity bodyB, Entity revoluteJoint, Entity prismaticJoint, float ratio);
        /// Grabs the dynamic `bodyA` at `target`, in world space, and holds that point there with a soft
        /// spring, so the body hangs from it and swings to rest. The target stays fixed in the world:
        /// `bodyB` must be another body but takes no force and doesn't carry the target, and `bodyA` still
        /// collides with it. Removing or disabling `bodyB` releases `bodyA`, and the joint comes back when
        /// `bodyB` does.
        void setMouseJoint(Entity bodyA, Entity bodyB, Vector2 target);
        void setWheelJoint(Entity bodyA, Entity bodyB, Vector2 worldAnchor, Vector2 worldAxis);
        void setWeldJoint(Entity bodyA, Entity bodyB, Vector2 worldAnchor);
        //void setFrictionJoint(Entity bodyA, Entity bodyB, Vector2 worldAnchor);
        void setMotorJoint(Entity bodyA, Entity bodyB);

        Joint2DType getType();
    };
}

#endif //BODY2D_H