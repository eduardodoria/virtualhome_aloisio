// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef OBB_h
#define OBB_h

#include "Vector3.h"
#include "Matrix4.h"
#include "AABB.h"
#include "Quaternion.h"

namespace doriax {

    class Plane;
    class Sphere;
    class Ray;

    /// An Oriented Bounding Box — a box whose axes can be rotated arbitrarily in world space. OBBs
    /// provide tighter fit than AABBs for non-axis-aligned objects at the cost of more complex
    /// intersection tests.
    /// https://docs.doriax.org/reference/classes/obb/
    class DORIAX_API OBB {
    public:
        enum BoxType {
            BOXTYPE_NULL,
            BOXTYPE_FINITE,
            BOXTYPE_INFINITE
        };

        enum CornerEnum {
            FAR_LEFT_BOTTOM = 0,
            FAR_LEFT_TOP = 1,
            FAR_RIGHT_TOP = 2,
            FAR_RIGHT_BOTTOM = 3,
            NEAR_RIGHT_BOTTOM = 7,
            NEAR_LEFT_BOTTOM = 6,
            NEAR_LEFT_TOP = 5,
            NEAR_RIGHT_TOP = 4
        };

    private:
        Vector3 mCenter;
        Vector3 mHalfExtents;
        Vector3 mAxisX;
        Vector3 mAxisY;
        Vector3 mAxisZ;
        mutable Vector3* mCorners;
        BoxType mBoxType;

    public:
        static const OBB ZERO; // Null OBB

        OBB();
        OBB(BoxType boxType);
        OBB(const OBB& obb);
        OBB(const Vector3& center, const Vector3& halfExtents);
        OBB(const Vector3& center, const Vector3& halfExtents, 
            const Vector3& axisX, const Vector3& axisY, const Vector3& axisZ);
        OBB(const AABB& aabb);
        OBB(const AABB& aabb, const Matrix4& transform);

        ~OBB();

        OBB& operator=(const OBB& rhs);
        bool operator==(const OBB& rhs) const;
        bool operator!=(const OBB& rhs) const;

        /// Returns a human-readable description of the OBB.
        std::string toString() const;

        void setNull();
        bool isNull() const;
        void setInfinite();
        bool isInfinite() const;
        void setFinite();
        bool isFinite() const;

        // Getters and setters
        /// The box centre and the half-extents along each local axis.
        const Vector3& getCenter() const;
        /// The box centre and the half-extents along each local axis.
        void setCenter(const Vector3& center);

        /// The box centre and the half-extents along each local axis.
        const Vector3& getHalfExtents() const;
        /// The box centre and the half-extents along each local axis.
        void setHalfExtents(const Vector3& halfExtents);

        const Vector3& getAxisX() const;
        const Vector3& getAxisY() const;
        const Vector3& getAxisZ() const;
        /// Sets the three orthonormal local axes of the OBB. Can also be specified as a quaternion.
        void setAxes(const Vector3& axisX, const Vector3& axisY, const Vector3& axisZ);
        /// Sets the three orthonormal local axes of the OBB. Can also be specified as a quaternion.
        void setAxes(const Quaternion& orientation);

        // Transforms
        /// The rotation of the box as a quaternion. Lua reads and writes it through the `orientation`
        /// property.
        void setOrientation(const Quaternion& orientation);
        /// The rotation of the box as a quaternion. Lua reads and writes it through the `orientation`
        /// property.
        Quaternion getOrientation() const;

        /// Applies a transformation to the OBB.
        void transform(const Matrix4& matrix);
        /// Applies a transformation to the OBB.
        void transform(const Vector3& translate, const Quaternion& rotate, const Vector3& scale);

        // Conversion
        /// Returns the axis-aligned bounding box that fully encloses this OBB.
        AABB toAABB() const;
        Matrix4 toMatrix() const;

        // Get corners of the OBB
        /// `getCorner()` returns one corner, named by `OBB.CornerEnum` (`FAR_LEFT_BOTTOM`,
        /// `NEAR_RIGHT_TOP`, and so on). `getCorners()` returns all eight, in the order of those enum
        /// values. Lua gets them as a table of copies, so `corners[c + 1]` is `getCorner(c)`.
        Vector3 getCorner(CornerEnum cornerToGet) const;
        /// `getCorner()` returns one corner, named by `OBB.CornerEnum` (`FAR_LEFT_BOTTOM`,
        /// `NEAR_RIGHT_TOP`, and so on). `getCorners()` returns all eight, in the order of those enum
        /// values. Lua gets them as a table of copies, so `corners[c + 1]` is `getCorner(c)`.
        const Vector3* getCorners() const;

        /// Expands the OBB to also contain another OBB or a point.
        void enclose(const OBB& other);
        /// Expands the OBB to also contain another OBB or a point.
        void enclose(const Vector3& point);

        // Testing
        /// Intersection tests using the Separating Axis Theorem (SAT).
        bool intersects(const OBB& other) const;
        /// Intersection tests using the Separating Axis Theorem (SAT).
        bool intersects(const AABB& aabb) const;
        /// Intersection tests using the Separating Axis Theorem (SAT).
        bool intersects(const Sphere& sphere) const;
        /// Intersection tests using the Separating Axis Theorem (SAT).
        bool intersects(const Plane& plane) const;
        /// Intersection tests using the Separating Axis Theorem (SAT).
        bool intersects(const Vector3& point) const;

        /// Returns `true` if this OBB fully contains the given point or box.
        bool contains(const Vector3& point) const;
        /// Returns `true` if this OBB fully contains the given point or box.
        bool contains(const OBB& other) const;

        // Distance calculations
        /// Distance from a point to the nearest surface of this OBB.
        float squaredDistance(const Vector3& point) const;
        /// Distance from a point to the nearest surface of this OBB.
        float distance(const Vector3& point) const;

        // Volume
        /// Returns `8 halfExtents.x halfExtents.y * halfExtents.z`.
        float volume() const;

        // Closest point
        /// Returns the point on or inside the OBB closest to `point`.
        Vector3 closestPoint(const Vector3& point) const;
    };

}

#endif /* OBB_h */