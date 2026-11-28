// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef MIRROR_H
#define MIRROR_H

#include "Shape.h"

namespace doriax{

    // Flat mesh that reflects the scene, see MirrorComponent. createWall matches
    // the default normal, so a mirror needs no rotation.
    /// A flat mesh that reflects the scene — a true planar reflection, used for mirrors, still water,
    /// and polished floors. Constructing a `Mirror` attaches a `MirrorComponent` to the entity; the
    /// engine creates and drives the reflection camera internally, so no camera or texture wiring is
    /// required.
    /// https://docs.doriax.org/reference/classes/mirror/
    class DORIAX_API Mirror: public Shape{
    public:
        Mirror(Scene* scene);
        Mirror(Scene* scene, Entity entity);
        virtual ~Mirror();

        /// The reflecting surface direction in the mesh's local space. It is transformed by the entity's
        /// world rotation to build the mirror plane, so rotating the entity orients the reflection
        /// automatically.
        void setNormal(Vector3 normal);
        /// The reflecting surface direction in the mesh's local space. It is transformed by the entity's
        /// world rotation to build the mirror plane, so rotating the entity orients the reflection
        /// automatically.
        void setNormal(const float x, const float y, const float z);
        /// The reflecting surface direction in the mesh's local space. It is transformed by the entity's
        /// world rotation to build the mirror plane, so rotating the entity orients the reflection
        /// automatically.
        Vector3 getNormal() const;
    };

}

#endif //MIRROR_H
