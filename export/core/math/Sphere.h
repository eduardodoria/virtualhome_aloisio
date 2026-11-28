// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef sphere_h
#define sphere_h

#include <cmath>
#include "Vector3.h"

namespace doriax{

    class Plane;
    class AABB;
    class OBB;

    /// A bounding sphere defined by a `center` point and a `radius`. Used for fast intersection tests
    /// and as a coarse culling primitive.
    /// https://docs.doriax.org/reference/classes/sphere/
    class DORIAX_API Sphere {
    public:
        Vector3 center;
        float radius;

        Sphere();
        Sphere(Vector3 c, float r);
        Sphere(const Sphere& s);

        Sphere& operator = (const Sphere& s);
        bool operator == (const Sphere& s);
        bool operator != (const Sphere& s);

        /// Returns a human-readable string like `"Sphere(center=(0,0,0), radius=1)"`.
        std::string toString() const;

        /// Returns `true` if `point` is inside (or on) the sphere.
        bool contains(const Vector3& point) const;

        /// Overlap test against another sphere, AABB, OBB, plane, or a point.
        bool intersects(const Sphere& other) const;
        /// Overlap test against another sphere, AABB, OBB, plane, or a point.
        bool intersects(const AABB& aabb) const;
        /// Overlap test against another sphere, AABB, OBB, plane, or a point.
        bool intersects(const OBB& obb) const;
        /// Overlap test against another sphere, AABB, OBB, plane, or a point.
        bool intersects(const Plane& plane) const;
        /// Overlap test against another sphere, AABB, OBB, plane, or a point.
        bool intersects(const Vector3& v) const;

        /// Expands this sphere to also enclose `other`.
        void merge(const Sphere& other);

        float surfaceArea() const;
        float volume() const;
    };

}

#endif