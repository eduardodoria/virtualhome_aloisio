// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef AABB_h
#define AABB_h

#include "Vector3.h"
#include "Matrix4.h"
#include "Sphere.h"

namespace doriax{

    class Plane;
    class OBB;
    
    /// An Axis-Aligned Bounding Box defined by a minimum and maximum Vector3 corner. All edges are
    /// parallel to the world axes, making AABB overlap tests extremely fast. AABBs are used throughout
    /// Doriax for mesh bounds queries, frustum culling, and physics broad-phase.
    /// https://docs.doriax.org/reference/classes/aabb/
    class DORIAX_API AABB{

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

        Vector3 mMinimum;
        Vector3 mMaximum;
        BoxType mBoxType;
        mutable Vector3* mCorners;

    public:

        static const AABB ZERO; // not null, but all zeros

        AABB();
        AABB(BoxType e);
        AABB(const AABB & rkBox);
        AABB(const Vector3& min, const Vector3& max);
        AABB(float mx, float my, float mz, float Mx, float My, float Mz);

        ~AABB();

        AABB& operator= (const AABB& rhs);
        bool operator== (const AABB& rhs) const;
        bool operator!= (const AABB& rhs) const;

        /// Converts this AABB to an OBB with axis-aligned orientation.
        OBB getOBB() const;

        /// The two corner points of the box in world space.
        const Vector3& getMinimum() const;
        /// The two corner points of the box in world space.
        Vector3& getMinimum();

        /// The two corner points of the box in world space.
        const Vector3& getMaximum() const;
        /// The two corner points of the box in world space.
        Vector3& getMaximum();

        /// The two corner points of the box in world space.
        void setMinimum( const Vector3& vec );
        /// The two corner points of the box in world space.
        void setMinimum( float x, float y, float z );
        void setMinimumX(float x);
        void setMinimumY(float y);
        void setMinimumZ(float z);

        /// The two corner points of the box in world space.
        void setMaximum( const Vector3& vec );
        /// The two corner points of the box in world space.
        void setMaximum( float x, float y, float z );
        void setMaximumX( float x );
        void setMaximumY( float y );
        void setMaximumZ( float z );

        /// Sets both minimum and maximum in one call.
        void setExtents( const Vector3& min, const Vector3& max );

        /// Sets both minimum and maximum in one call.
        void setExtents(float mx, float my, float mz, float Mx, float My, float Mz );

        /// `getCorner()` returns one corner, named by `AABB.CornerEnum` (`FAR_LEFT_BOTTOM`,
        /// `NEAR_RIGHT_TOP`, and so on). `getCorners()` returns all eight, in the order of those enum
        /// values. Lua gets them as a table of copies, so `corners[c + 1]` is `getCorner(c)`. Only a finite
        /// box has corners: in C++ `getCorners()` asserts on a null or infinite box, and Lua gets an empty
        /// table.
        Vector3 getCorner(CornerEnum cornerToGet) const;
        /// `getCorner()` returns one corner, named by `AABB.CornerEnum` (`FAR_LEFT_BOTTOM`,
        /// `NEAR_RIGHT_TOP`, and so on). `getCorners()` returns all eight, in the order of those enum
        /// values. Lua gets them as a table of copies, so `corners[c + 1]` is `getCorner(c)`. Only a finite
        /// box has corners: in C++ `getCorners()` asserts on a null or infinite box, and Lua gets an empty
        /// table.
        const Vector3* getCorners(void) const;

        /// Expands this AABB to also contain `rhs` or the given `point`.
        AABB& merge( const AABB& rhs );
        /// Expands this AABB to also contain `rhs` or the given `point`.
        AABB& merge( const Vector3& point );

        /// Transforms the AABB by `matrix`. Note: an AABB after transformation is re-fitted, which may be
        /// larger than the OBB would be.
        AABB& transform( const Matrix4& matrix );

        void setNull();
        bool isNull(void) const;
        void setInfinite();
        bool isInfinite(void) const;
        void setFinite();
        bool isFinite(void) const;

        /// Overlap tests against other volumes or a point.
        bool intersects(const AABB& b2) const;
        /// Overlap tests against other volumes or a point.
        bool intersects(const OBB& obb) const;
        /// Overlap tests against other volumes or a point.
        bool intersects(const Plane& p) const;
        /// Overlap tests against other volumes or a point.
        bool intersects(const Sphere& sp) const;
        /// Overlap tests against other volumes or a point.
        bool intersects(const Vector3& v) const;

        /// Returns the AABB formed by the overlap of this box and `b2`. Returns a null AABB if there is no
        /// overlap.
        AABB intersection(const AABB& b2) const;

        /// Returns the volume `(max.x-min.x) (max.y-min.y) (max.z-min.z)`.
        float volume(void) const;

        /// Scales the AABB from its centre by the given factor.
        void scale(const Vector3& s);

        /// `getCenter()` returns the midpoint. `getSize()` returns `max - min`. `getHalfSize()` returns
        /// half the size — convenient for physics and intersection tests.
        Vector3 getCenter(void) const;
        /// `getCenter()` returns the midpoint. `getSize()` returns `max - min`. `getHalfSize()` returns
        /// half the size — convenient for physics and intersection tests.
        Vector3 getSize(void) const;
        /// `getCenter()` returns the midpoint. `getSize()` returns `max - min`. `getHalfSize()` returns
        /// half the size — convenient for physics and intersection tests.
        Vector3 getHalfSize(void) const;

        /// Returns `true` if this AABB fully contains the given point or box.
        bool contains(const Vector3& v) const;
        /// Returns `true` if this AABB fully contains the given point or box.
        bool contains(const AABB& other) const;

        /// Distance from a point to the nearest surface of this box. Returns `0` if the point is inside.
        float squaredDistance(const Vector3& v) const;
        /// Distance from a point to the nearest surface of this box. Returns `0` if the point is inside.
        float distance (const Vector3& v) const;
        
    };
    
}

#endif /* AABB_h */
