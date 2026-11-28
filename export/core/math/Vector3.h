// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef vector3_h
#define vector3_h

#include "Export.h"
#include <math.h>
#include <string>

namespace doriax { class Vector3; }
doriax::Vector3 operator * ( float f, const doriax::Vector3& v );


namespace doriax {

    class Vector2;
    class Vector4;

    /// A 3D vector with `float` components `x`, `y`, and `z`. The primary type for 3D positions,
    /// directions, normals, colours (RGB), and velocity in Doriax.
    /// https://docs.doriax.org/reference/classes/vector3/
    class DORIAX_API Vector3
    {
    public:
        float x, y, z;

        static const Vector3 ZERO;
        static const Vector3 UNIT_X;
        static const Vector3 UNIT_Y;
        static const Vector3 UNIT_Z;
        static const Vector3 UNIT_SCALE;

        Vector3();
        Vector3( const float nx, const float ny, const float nz );
        Vector3( const Vector3& v );
        explicit Vector3( const float v[3] );
        explicit Vector3( const int v[3] );
        explicit Vector3( float* const v );
        explicit Vector3( const float scaler );
        explicit Vector3( const Vector2& vec2, const float nz );
        explicit Vector3( const Vector4& vec4 );

        /// Returns a human-readable string like `"Vector3(1.000000, 2.000000, 3.000000)"`.
        std::string toString() const;

        float operator [] ( unsigned i ) const;
        float& operator [] ( unsigned i );
        Vector3& operator = ( const Vector3& v );
        bool operator == ( const Vector3& v ) const;
        bool operator != ( const Vector3& v ) const;

        Vector3 operator + ( const Vector3& v ) const;
        Vector3 operator - ( const Vector3& v ) const;
        Vector3 operator * ( float f ) const;
        Vector3 operator * ( const Vector3& v) const;
        Vector3 operator / ( float f ) const;
        Vector3 operator / ( const Vector3& v ) const;
        Vector3 operator - () const;
        friend Vector3 (::operator *) ( float f, const Vector3& v );

        Vector3& operator += ( const Vector3& v );
        Vector3& operator -= ( const Vector3& v );
        Vector3& operator *= ( float f );
        Vector3& operator /= ( float f );

        bool operator < ( const Vector3& v ) const;
        bool operator > ( const Vector3& v ) const;

        /// Returns `false` if any component is NaN or infinite.
        bool isValid() const;

        /// `length()` returns the Euclidean magnitude `√(x² + y² + z²)`. `squaredLength()` omits the square
        /// root for cheaper magnitude comparisons.
        float length () const;
        /// `length()` returns the Euclidean magnitude `√(x² + y² + z²)`. `squaredLength()` omits the square
        /// root for cheaper magnitude comparisons.
        float squaredLength () const{ return x * x + y * y + z * z; }
        /// Scalar dot product `(x*v.x + y*v.y + z*v.z)`. Returns the cosine of the angle between two unit
        /// vectors.
        float dotProduct(const Vector3& v) const{ return x * v.x + y * v.y + z * v.z; }
        /// Returns the absolute value of the dot product. Useful for axis-aligned overlap tests.
        float absDotProduct(const Vector3& v) const{ return fabsf(x * v.x) + fabsf(y * v.y) + fabsf(z * v.z); }
        /// Distance between this point and `rhs`. Use `squaredDistance()` when only relative comparisons
        /// are needed.
        float distance(const Vector3& rhs) const;
        /// Distance between this point and `rhs`. Use `squaredDistance()` when only relative comparisons
        /// are needed.
        float squaredDistance(const Vector3& rhs) const;

        /// `normalize()` scales the vector in-place to unit length. `normalized()` returns a new unit-
        /// length copy.
        Vector3& normalize();
        /// `normalize()` scales the vector in-place to unit length. `normalized()` returns a new unit-
        /// length copy.
        Vector3 normalized() const;
        /// Normalises in-place and returns the original magnitude in a single operation.
        float normalizeL();

        /// Returns the cross product, a vector perpendicular to both `*this` and `v`. The result follows
        /// the right-hand rule.
        Vector3 crossProduct( const Vector3& v ) const;
        /// Returns the midpoint between this vector and `v`.
        Vector3 midPoint( const Vector3& v ) const;

        // Move toward target by at most maxDistanceDelta, never overshooting it.
        // Frame-rate independent stepping: pass speed * deltaTime as maxDistanceDelta.
        /// Returns a point moved from `this` toward `target` by at most `maxDistanceDelta`. It never
        /// overshoots: once the remaining distance is within `maxDistanceDelta`, `target` is returned
        /// exactly. Pass `speed deltatime` as `maxDistanceDelta` for frame-rate independent movement. This
        /// is the preferred way to move toward a target, since the naïve `direction speed deltatime`
        /// overshoots when the step is larger than the remaining distance (for example on the first, large
        /// deltatime frame). A negative `maxDistanceDelta` moves away from `target`. Equivalent to Unity's
        /// `Vector3.MoveTowards` and Godot's `Vector3.move_toward`.
        Vector3 moveTowards( const Vector3& target, float maxDistanceDelta ) const;

        // Linear interpolation from this vector toward target (t in [0, 1]).
        /// Linear interpolation from `*this` toward `target` by factor `t`. `t = 0` returns `*this`, `t =
        /// 1` returns `target`, and values outside `[0, 1]` extrapolate. Unlike moveTowards, the step is
        /// proportional to the remaining distance, so the motion slows down as it gets close.
        Vector3 lerp( const Vector3& target, float t ) const;

        /// Component-wise minimum (`makeFloor`) or maximum (`makeCeil`), applied in-place. Useful for AABB
        /// calculations.
        void makeFloor( const Vector3& v );
        /// Component-wise minimum (`makeFloor`) or maximum (`makeCeil`), applied in-place. Useful for AABB
        /// calculations.
        void makeCeil( const Vector3& v );

        /// Returns an arbitrary vector perpendicular to this one. Useful when you need a tangent without a
        /// reference direction.
        Vector3 perpendicular() const;

        /// Reflects this vector about `normal` (a unit vector). Equivalent to `v - 2 dot(v, n) n`.
        Vector3 reflect(const Vector3& normal) const;

    };
    
}

#endif
