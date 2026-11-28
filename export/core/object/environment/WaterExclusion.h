// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef WATER_EXCLUSION_H
#define WATER_EXCLUSION_H

#include "object/Object.h"
#include "component/WaterExclusionComponent.h"

namespace doriax{

    /// A volume that keeps Water out, like the inside of a boat. Inside it the water surface is not
    /// drawn, a camera sees no underwater fade, and dynamic bodies get no buoyancy, so cargo rests on
    /// the floor of a boat instead of floating on the sea outside. Constructing a `WaterExclusion`
    /// attaches a `WaterExclusionComponent` to the entity, and the volume moves, rotates, and scales
    /// with it.
    /// https://docs.doriax.org/reference/classes/waterexclusion/
    class DORIAX_API WaterExclusion: public Object{

    public:
        WaterExclusion(Scene* scene);
        WaterExclusion(Scene* scene, Entity entity);
        virtual ~WaterExclusion();

        // a hull is the convex hull of the entity's meshes
        /// A hull is convex, so a boat with a dip in its outline, like a catamaran, takes one volume per
        /// hull, each on its own mesh. Building a hull needs 3D physics, which projects have unless they
        /// turn `DORIAX_PHYSICS_3D` off (see Build Options).
        void setShape(WaterExclusionShape shape);
        /// A hull is convex, so a boat with a dip in its outline, like a catamaran, takes one volume per
        /// hull, each on its own mesh. Building a hull needs 3D physics, which projects have unless they
        /// turn `DORIAX_PHYSICS_3D` off (see Build Options).
        WaterExclusionShape getShape() const;

        /// The box or sphere in the entity's local space: `size` is its width, height, and depth, centred
        /// on `center`. A hull ignores them.
        void setCenter(Vector3 center);
        /// The box or sphere in the entity's local space: `size` is its width, height, and depth, centred
        /// on `center`. A hull ignores them.
        void setCenter(const float x, const float y, const float z);
        /// The box or sphere in the entity's local space: `size` is its width, height, and depth, centred
        /// on `center`. A hull ignores them.
        Vector3 getCenter() const;

        /// The box or sphere in the entity's local space: `size` is its width, height, and depth, centred
        /// on `center`. A hull ignores them.
        void setSize(Vector3 size);
        /// The box or sphere in the entity's local space: `size` is its width, height, and depth, centred
        /// on `center`. A hull ignores them.
        void setSize(const float x, const float y, const float z);
        /// The box or sphere in the entity's local space: `size` is its width, height, and depth, centred
        /// on `center`. A hull ignores them.
        Vector3 getSize() const;

        // left on the water while moving, 0 = none
        /// What the volume leaves on a Water while it moves across its surface, from `0` (nothing, the
        /// default) to `2`. The wake follows the motion of the entity, whatever moves it — physics, a
        /// script or an animation — so a boat only needs these set:
        void setWakeFoam(float wakeFoam);
        /// What the volume leaves on a Water while it moves across its surface, from `0` (nothing, the
        /// default) to `2`. The wake follows the motion of the entity, whatever moves it — physics, a
        /// script or an animation — so a boat only needs these set:
        float getWakeFoam() const;

        /// What the volume leaves on a Water while it moves across its surface, from `0` (nothing, the
        /// default) to `2`. The wake follows the motion of the entity, whatever moves it — physics, a
        /// script or an animation — so a boat only needs these set:
        void setWakeWaves(float wakeWaves);
        /// What the volume leaves on a Water while it moves across its surface, from `0` (nothing, the
        /// default) to `2`. The wake follows the motion of the entity, whatever moves it — physics, a
        /// script or an animation — so a boat only needs these set:
        float getWakeWaves() const;

        // whether the world point is inside the volume
        /// Whether the world point is inside the volume, tested as buoyancy tests it. Gameplay that should
        /// agree with the water, like the air of a diver, can use it:
        bool contains(Vector3 point) const;
    };
}

#endif //WATER_EXCLUSION_H
