// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef COLLIDER3D_H
#define COLLIDER3D_H

#include "EntityHandle.h"
#include "math/Vector3.h"

namespace doriax{

    class Object;
    class Body3D;
    class Character3D;

    // what an entity is in the 3D physics world: a Body3D or a Character3D
    /// `Collider3D` is what an entity is in the 3D physics world: a Body3D or a Character3D. It is the
    /// base class of both, and the type of the two sides of the 3D contact events and of
    /// `shouldCollide3D`, so one handler serves bodies and characters: ask the side what it is, then
    /// use its own handle.
    /// https://docs.doriax.org/reference/classes/collider3d/
    class DORIAX_API Collider3D: public EntityHandle{
    public:
        Collider3D(Scene* scene, Entity entity);

        /// Returns the Object that owns the body or the character.
        Object getAttachedObject();

        // an entity with both is its body
        /// Which one the entity is. An entity with both components is a body, so at most one of them is
        /// `true`; both are `false` for an entity with neither.
        bool isBody3D() const;
        /// Which one the entity is. An entity with both components is a body, so at most one of them is
        /// `true`; both are `false` for an entity with neither.
        bool isCharacter3D() const;

        /// The handle of the same entity as a body or as a character. Unlike Object, neither adds a
        /// component, so check isBody3D or isCharacter3D first: the methods of a handle whose component is
        /// missing fail.
        Body3D getBody3D() const;
        /// The handle of the same entity as a body or as a character. Unlike Object, neither adds a
        /// component, so check isBody3D or isCharacter3D first: the methods of a handle whose component is
        /// missing fail.
        Character3D getCharacter3D() const;

        /// Where the body or the character is in the world, as its own `position` reads it. It is read-only
        /// here: move it through getBody3D or getCharacter3D.
        Vector3 getPosition() const;
        /// How fast the body or the character moves, in meters per second, as its own `linearVelocity`
        /// reads it. It is read-only here.
        Vector3 getLinearVelocity() const;
    };
}

#endif //COLLIDER3D_H
