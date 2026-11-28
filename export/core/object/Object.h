// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef OBJECT_H
#define OBJECT_H

#include "EntityHandle.h"
#ifdef DORIAX_PHYSICS_2D
#include "Body2D.h"
#endif
#ifdef DORIAX_PHYSICS_3D
#include "Body3D.h"
#include "Character3D.h"
#endif
#include "math/Ray.h"

namespace doriax{

    /// `Object` is the base class for all scene objects. It wraps an ECS entity and exposes the
    /// transform (position, rotation, scale), parent–child hierarchy, visibility, billboard
    /// orientation, and shortcuts to the physics body attachments.
    /// https://docs.doriax.org/reference/classes/object/
    class DORIAX_API Object: public EntityHandle{
    public:
        Object(Scene* scene);
        Object(Scene* scene, Entity entity);
        virtual ~Object();

        /// Attaches `child` to this object's transform hierarchy. The child's `position`, `rotation`, and
        /// `scale` become relative to this object.
        void addChild(Object* child);
        /// Attaches `child` to this object's transform hierarchy. The child's `position`, `rotation`, and
        /// `scale` become relative to this object.
        void addChild(Entity child);

        /// Detaches `child` from this hierarchy. The child's world transform is preserved by converting it
        /// back to world-space values.
        void removeChild(Object* child);
        /// Detaches `child` from this hierarchy. The child's world transform is preserved by converting it
        /// back to world-space values.
        void removeChild(Entity child);

        /// Detaches this object from its parent and re-parents it to the scene root. The world transform is
        /// preserved.
        void removeParent();

        /// Control the draw/update order of this object among its siblings.
        void moveToTop();
        /// Control the draw/update order of this object among its siblings.
        void moveUp();
        /// Control the draw/update order of this object among its siblings.
        void moveDown();
        /// Control the draw/update order of this object among its siblings.
        void moveToBottom();

        /// Sets local position. See position property.
        void setPosition(Vector3 position);
        /// Sets local position. See position property.
        void setPosition(const float x, const float y, const float z);
        /// Sets local position. See position property.
        void setPosition(const float x, const float y);
        /// Local position relative to the parent object (or world origin if no parent). Changing position
        /// does not automatically update children — that is handled by the scene's transform system each
        /// frame.
        Vector3 getPosition() const;
        /// Returns the position of this object in world space, taking the full parent chain into account.
        Vector3 getWorldPosition() const;

        /// Sets local rotation. See rotation property.
        void setRotation(Quaternion rotation);
        /// Sets local rotation. See rotation property.
        void setRotation(const float xAngle, const float yAngle, const float zAngle);
        /// Local rotation relative to the parent. The Euler overload uses the same default as
        /// `Quaternion(x, y, z)` — ZYX order (see Quaternion).
        Quaternion getRotation() const;
        /// Returns the combined world-space rotation after applying all parent rotations.
        Quaternion getWorldRotation() const;

        /// Sets local scale. The single-float overload applies uniform scale on all axes.
        void setScale(const float factor);
        /// Sets local scale. The single-float overload applies uniform scale on all axes.
        void setScale(Vector3 scale);
        /// Local scale relative to the parent.
        Vector3 getScale() const;
        /// Returns the effective world-space scale, multiplied through the parent chain.
        Vector3 getWorldScale() const;

        /// Shows or hides this object. Descendants are hidden with it but keep their own `visible` flag.
        void setVisible(bool visible);
        /// Hides or shows the object. Its children are hidden with it but keep their own flag, so showing
        /// the object again shows only the children that are visible themselves. `setVisibleOnly` is gone
        /// for the same reason: `setVisible` no longer touches the children's flags, so call it instead.
        bool isVisible() const;
        // as of the last render update
        /// `true` when the object and all of its ancestors are visible. The render system refreshes it on
        /// each update, so right after a `setVisible` call it still holds the previous value.
        bool isVisibleInHierarchy() const;

        /// Enables billboard mode. The three-argument overload allows setting `fake` and `cylindrical`
        /// flags in a single call. See billboard, fakeBillboard, and cylindricalBillboard.
        void setBillboard(bool billboard, bool fake, bool cylindrical);

        /// Enables billboard mode. The three-argument overload allows setting `fake` and `cylindrical`
        /// flags in a single call. See billboard, fakeBillboard, and cylindricalBillboard.
        void setBillboard(bool billboard);
        /// When `true`, the object's orientation is overridden each frame so it always faces the active
        /// camera. Position and scale are unaffected.
        bool isBillboard() const;

        /// An additional rotation applied on top of the billboard face-camera rotation. Use to offset or
        /// spin billboard sprites.
        void setBillboardRotation(Quaternion rotation);
        /// An additional rotation applied on top of the billboard face-camera rotation. Use to offset or
        /// spin billboard sprites.
        void setBillboardRotation(const float xAngle, const float yAngle, const float zAngle);
        /// An additional rotation applied on top of the billboard face-camera rotation. Use to offset or
        /// spin billboard sprites.
        Quaternion getBillboardRotation() const;

        /// Fake billboard rotates the object to face the camera while keeping the local `position` offset
        /// in world space. Unlike a true billboard, the object moves as its parent moves but stays facing
        /// the camera.
        void setFakeBillboard(bool fakeBillboard);
        /// Fake billboard rotates the object to face the camera while keeping the local `position` offset
        /// in world space. Unlike a true billboard, the object moves as its parent moves but stays facing
        /// the camera.
        bool isFakeBillboard() const;

        /// Constrains billboard rotation to the Y axis only (vertical axis). The object faces the camera
        /// horizontally but does not tilt up or down.
        void setCylindricalBillboard(bool cylindricalBillboard);
        /// Constrains billboard rotation to the Y axis only (vertical axis). The object faces the camera
        /// horizontally but does not tilt up or down.
        bool isCylindricalBillboard() const;

        /// Provides direct access to the local-space transform matrix. Setting this overrides
        /// position/rotation/scale decomposed values. Useful for loading pre-computed transforms from GLTF
        /// animations or procedural geometry.
        void setLocalMatrix(Matrix4 localMatrix);
        /// Provides direct access to the local-space transform matrix. Setting this overrides
        /// position/rotation/scale decomposed values. Useful for loading pre-computed transforms from GLTF
        /// animations or procedural geometry.
        Matrix4 getLocalMatrix() const;

        /// Read-only world-space transform matrix, computed from the full parent chain. Updated by the
        /// transform system every frame.
        Matrix4 getModelMatrix() const;
        /// Inverse transpose of the model matrix. Used in shaders to correctly transform surface normals
        /// when non-uniform scale is applied.
        Matrix4 getNormalMatrix() const;

        /// Forces an immediate recalculation of the world transform. The engine handles this automatically
        /// each frame; call only when you need an up-to-date transform outside the normal update order.
        /// Writing a transform from `onFixedUpdate` is one such case: the physics step reads the world
        /// transform, which is otherwise only refreshed once per frame.
        void updateTransform();

#ifdef DORIAX_PHYSICS_2D
        /// Returns the Body2D physics handle for this object. Creates the body component if it does not
        /// already exist.
        Body2D getBody2D();
        /// Destroys the 2D physics body attached to this object.
        void removeBody2D();
#endif
#ifdef DORIAX_PHYSICS_3D
        /// Returns the Body3D physics handle for this object. Creates the body component if it does not
        /// already exist.
        Body3D getBody3D();
        /// Destroys the 3D physics body attached to this object.
        void removeBody3D();
        /// Returns the Character3D handle for this object. Creates the character component if it does not
        /// already exist.
        Character3D getCharacter3D();
        /// Destroys the 3D character attached to this object.
        void removeCharacter3D();
#endif

        /// Constructs a Ray originating from this object's world position in the given world-space
        /// direction. Useful for raycasting from an object's location.
        Ray getRay(Vector3 direction);
    };

}

#endif //OBJECT_H
