// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef Plane_h
#define Plane_h

#include "Vector3.h"
#include "AABB.h"

namespace doriax{

    class OBB;
    
    /// An infinite plane in 3D space represented in the form `n·x + d = 0`, where `n` is the unit
    /// normal vector and `d` is the signed distance from the origin.
    /// https://docs.doriax.org/reference/classes/plane/
    class DORIAX_API Plane{

    public:

        enum Side
        {
            NO_SIDE,
            POSITIVE_SIDE,
            NEGATIVE_SIDE,
            BOTH_SIDE
        };

        Vector3 normal;
        float d;

        Plane ();
        Plane (const Plane& rhs);
        Plane (const Vector3& rkNormal, float fConstant);
        Plane (float a, float b, float c, float d);
        Plane (const Vector3& rkNormal, const Vector3& rkPoint);
        Plane (const Vector3& rkPoint0, const Vector3& rkPoint1, const Vector3& rkPoint2);

        Plane operator - () const;
        bool operator==(const Plane& rhs) const;
        bool operator!=(const Plane& rhs) const;

        /// Determines which side of the plane a point or volume is on. Useful for frustum culling and
        /// portal rendering.
        Side getSide (const Vector3& rkPoint) const;
        /// Determines which side of the plane a point or volume is on. Useful for frustum culling and
        /// portal rendering.
        Side getSide (const Vector3& centre, const Vector3& halfSize) const;
        /// Determines which side of the plane a point or volume is on. Useful for frustum culling and
        /// portal rendering.
        Side getSide (const AABB& rkBox) const;
        /// Determines which side of the plane a point or volume is on. Useful for frustum culling and
        /// portal rendering.
        Side getSide (const OBB& obb) const;

        /// Returns the signed distance from `rkPoint` to the plane. Positive values are on the `normal`
        /// side.
        float getDistance (const Vector3& rkPoint) const{ return normal.dotProduct(rkPoint) + d; }

        /// Recomputes the plane from three non-collinear points or from a normal and a point.
        void redefine(const Vector3& rkPoint0, const Vector3& rkPoint1, const Vector3& rkPoint2);
        /// Recomputes the plane from three non-collinear points or from a normal and a point.
        void redefine(const Vector3& rkNormal, const Vector3& rkPoint);

        /// Projects `v` onto the plane, returning the component of `v` tangent to the plane.
        Vector3 projectVector(const Vector3& v) const;

        /// Normalises the plane equation so that `normal` has unit length.
        Plane& normalize(void);
        /// Normalises the plane equation so that `normal` has unit length.
        Plane normalized() const;
    
    };
    
}


#endif /* Plane_h */
