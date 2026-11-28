// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef vector2_h
#define vector2_h

#include "Export.h"
#include <algorithm>
#include <assert.h>
#include <math.h>
#include <string>

namespace doriax { class Vector2; }
doriax::Vector2 operator * ( const float fScalar, const doriax::Vector2& rkVector );
doriax::Vector2 operator / ( const float fScalar, const doriax::Vector2& rkVector );
doriax::Vector2 operator + (const doriax::Vector2& lhs, const float rhs);
doriax::Vector2 operator + (const float lhs, const doriax::Vector2& rhs);
doriax::Vector2 operator - (const doriax::Vector2& lhs, const float rhs);
doriax::Vector2 operator - (const float lhs, const doriax::Vector2& rhs);

namespace doriax {

    class Vector3;
    class Vector4;

    /// A 2D vector with `float` components `x` and `y`. Used extensively for 2D positions, sizes, UV
    /// coordinates, and directions throughout the engine.
    /// https://docs.doriax.org/reference/classes/vector2/
    class DORIAX_API Vector2
    {
    public:
        float x, y;

        static const Vector2 ZERO;
        static const Vector2 UNIT_X;
        static const Vector2 UNIT_Y;
        static const Vector2 NEGATIVE_UNIT_X;
        static const Vector2 NEGATIVE_UNIT_Y;
        static const Vector2 UNIT_SCALE;

        Vector2();
        Vector2( const float fX, const float fY );
        Vector2( const Vector2& v );
        explicit Vector2( const float scaler );
        explicit Vector2( const float afCoordinate[2] );
        explicit Vector2( const int afCoordinate[2] );
        explicit Vector2( float* const r );
        explicit Vector2( const Vector3& vec3 );
        explicit Vector2( const Vector4& vec4 );

        /// Returns a human-readable string representation like `"Vector2(1.000000, 2.000000)"`.
        std::string toString() const;

        float operator [] ( const size_t i ) const;
        float& operator [] ( const size_t i );
        Vector2& operator = ( const Vector2& rkVector );
        Vector2& operator = ( const float fScalar);
        bool operator == ( const Vector2& rkVector ) const;
        bool operator != ( const Vector2& rkVector ) const;

        Vector2 operator + ( const Vector2& rkVector ) const;
        Vector2 operator - ( const Vector2& rkVector ) const;
        Vector2 operator * ( const float fScalar ) const;
        Vector2 operator * ( const Vector2& rhs) const;
        Vector2 operator / ( const float fScalar ) const;
        Vector2 operator / ( const Vector2& rhs) const;
        const Vector2& operator + () const;
        Vector2 operator - () const;

        friend Vector2 (::operator *) ( const float fScalar, const Vector2& rkVector );
        friend Vector2 (::operator /) ( const float fScalar, const Vector2& rkVector );
        friend Vector2 (::operator +) (const Vector2& lhs, const float rhs);
        friend Vector2 (::operator +) (const float lhs, const Vector2& rhs);
        friend Vector2 (::operator -) (const Vector2& lhs, const float rhs);
        friend Vector2 (::operator -) (const float lhs, const Vector2& rhs);

        Vector2& operator += ( const Vector2& rkVector );
        Vector2& operator += ( const float fScaler );
        Vector2& operator -= ( const Vector2& rkVector );
        Vector2& operator -= ( const float fScaler );
        Vector2& operator *= ( const float fScalar );
        Vector2& operator *= ( const Vector2& rkVector );
        Vector2& operator /= ( const float fScalar );
        Vector2& operator /= ( const Vector2& rkVector );

        bool operator < ( const Vector2& rhs ) const;
        bool operator > ( const Vector2& rhs ) const;

        /// Returns `false` if any component is NaN or infinite.
        bool isValid() const;

        void swap(Vector2& other);
        /// `length()` returns the Euclidean magnitude `√(x² + y²)`. `squaredLength()` skips the square root
        /// for cheaper comparisons.
        float length () const;
        /// `length()` returns the Euclidean magnitude `√(x² + y²)`. `squaredLength()` skips the square root
        /// for cheaper comparisons.
        float squaredLength () const;
        /// Distance between this vector and `rhs`. `squaredDistance()` is cheaper and useful when you only
        /// need to compare distances.
        float distance(const Vector2& rhs) const;
        /// Distance between this vector and `rhs`. `squaredDistance()` is cheaper and useful when you only
        /// need to compare distances.
        float squaredDistance(const Vector2& rhs) const;
        /// Returns the dot product (`x*vec.x + y*vec.y`). Useful for projections and angle calculations.
        float dotProduct(const Vector2& vec) const;

        /// `normalize()` scales the vector in-place to unit length and returns a reference to `*this`.
        /// `normalized()` returns a new normalised copy without modifying the original.
        Vector2& normalize();
        /// `normalize()` scales the vector in-place to unit length and returns a reference to `*this`.
        /// `normalized()` returns a new normalised copy without modifying the original.
        Vector2 normalized() const;
        /// Normalises in-place and returns the original length. Combines normalisation with a length query
        /// in a single pass.
        float normalizeL();

        /// Returns the midpoint between this vector and `vec`.
        Vector2 midPoint( const Vector2& vec ) const;

        /// Returns `*this` moved toward `target` by at most `maxDistanceDelta`, never past it. See Vector3
        /// moveTowards. On a velocity it gives a steady acceleration toward a wanted speed:
        Vector2 moveTowards( const Vector2& target, float maxDistanceDelta ) const;
        /// Linear interpolation from `*this` toward `target` by factor `t`. `t = 0` returns `*this`, `t =
        /// 1` returns `target`, and values outside `[0, 1]` extrapolate. See Vector3 lerp for following a
        /// target at any frame rate.
        Vector2 lerp( const Vector2& target, float t ) const;

        /// Component-wise minimum (`makeFloor`) or maximum (`makeCeil`) with `cmp`, applied in-place.
        void makeFloor( const Vector2& cmp );
        /// Component-wise minimum (`makeFloor`) or maximum (`makeCeil`) with `cmp`, applied in-place.
        void makeCeil( const Vector2& cmp );

        /// Returns a vector perpendicular to this one (rotated 90° counter-clockwise).
        Vector2 perpendicular(void) const;
        /// Returns the 2D cross product (scalar), which equals the signed area of the parallelogram formed
        /// by the two vectors. Positive means `rkVector` is to the left of this vector.
        float crossProduct( const Vector2& rkVector ) const;

        Vector2 normalizedCopy(void) const;

        /// Reflects this vector about `normal`. `normal` should be a unit vector.
        Vector2 reflect(const Vector2& normal) const;

    };

}

#endif
