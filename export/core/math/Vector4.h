// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef vector4_h
#define vector4_h

#include "Export.h"
#include <algorithm>
#include <string>
#include <assert.h>
#include <math.h>

namespace doriax { class Vector4; }
doriax::Vector4 operator * ( const float fScalar, const doriax::Vector4& rkVector );
doriax::Vector4 operator / ( const float fScalar, const doriax::Vector4& rkVector );
doriax::Vector4 operator + (const doriax::Vector4& lhs, const float rhs);
doriax::Vector4 operator + (const float lhs, const doriax::Vector4& rhs);
doriax::Vector4 operator - (const doriax::Vector4& lhs, float rhs);
doriax::Vector4 operator - (const float lhs, const doriax::Vector4& rhs);


namespace doriax {

    class Vector2;
    class Vector3;

    /// A 4D vector with `float` components `x`, `y`, `z`, and `w`. Used for RGBA colours, homogeneous
    /// coordinates, and quaternion-adjacent math inside the engine.
    /// https://docs.doriax.org/reference/classes/vector4/
    class DORIAX_API Vector4
    {
    public:
        float x, y, z, w;
        
        static const Vector4 ZERO;
        static const Vector4 UNIT_X;
        static const Vector4 UNIT_Y;
        static const Vector4 UNIT_Z;
        static const Vector4 UNIT_W;
        static const Vector4 UNIT_SCALE;

        Vector4();
        Vector4( const float fX, const float fY, const float fZ, const float fW );
        Vector4( const Vector4& rhs );
        explicit Vector4( const float afCoordinate[4] );
        explicit Vector4( const int afCoordinate[4] );
        explicit Vector4( float* const r );
        explicit Vector4( const float scaler );
        explicit Vector4( const Vector2& rhs, const float fZ, const float fW );
        explicit Vector4( const Vector3& rhs, const float fW );

        /// Returns a human-readable string like `"Vector4(1.0, 0.0, 0.0, 1.0)"`.
        std::string toString() const;

        float operator [] ( const size_t i ) const;
        float& operator [] ( const size_t i );
        Vector4& operator = ( const Vector4& rkVector );
        Vector4& operator = ( const float fScalar);
        bool operator == ( const Vector4& rkVector ) const;
        bool operator != ( const Vector4& rkVector ) const;
        Vector4& operator = (const Vector3& rhs);

        // arithmetic operations
        Vector4 operator + ( const Vector4& rkVector ) const;
        Vector4 operator - ( const Vector4& rkVector ) const;
        Vector4 operator * ( const float fScalar ) const;
        Vector4 operator * ( const Vector4& rhs) const;
        Vector4 operator / ( const float fScalar ) const;
        Vector4 operator / ( const Vector4& rhs) const;
        const Vector4& operator + () const;
        Vector4 operator - () const;

        friend Vector4 (::operator *) ( const float fScalar, const Vector4& rkVector );
        friend Vector4 (::operator /) ( const float fScalar, const Vector4& rkVector );
        friend Vector4 (::operator +) (const Vector4& lhs, const float rhs);
        friend Vector4 (::operator +) (const float lhs, const Vector4& rhs);
        friend Vector4 (::operator -) (const Vector4& lhs, float rhs);
        friend Vector4 (::operator -) (const float lhs, const Vector4& rhs);

        Vector4& operator += ( const Vector4& rkVector );
        Vector4& operator -= ( const Vector4& rkVector );
        Vector4& operator *= ( const float fScalar );
        Vector4& operator += ( const float fScalar );
        Vector4& operator -= ( const float fScalar );
        Vector4& operator *= ( const Vector4& rkVector );
        Vector4& operator /= ( const float fScalar );
        Vector4& operator /= ( const Vector4& rkVector );

        bool operator < ( const Vector4& v ) const;
        bool operator > ( const Vector4& v ) const;

        /// Returns `false` if any component is NaN or infinite.
        bool isValid() const;

        void swap(Vector4& other);

        /// Divides `x`, `y`, and `z` by `w` in place, the perspective divide that turns homogeneous clip-
        /// space coordinates into NDC. `w` keeps its value.
        void divideByW();

        /// Returns the 4D dot product `(x*vec.x + y*vec.y + z*vec.z + w*vec.w)`.
        float dotProduct(const Vector4& vec) const;

        /// Returns `*this` moved toward `target` by at most `maxDistanceDelta`, never past it. See Vector3
        /// moveTowards. On a colour it gives a fade at a steady rate:
        Vector4 moveTowards(const Vector4& target, float maxDistanceDelta) const;
        /// Linear interpolation from `*this` toward `target` by factor `t`. `t = 0` returns `*this`, `t =
        /// 1` returns `target`, and values outside `[0, 1]` extrapolate. Blends two colours, for example
        /// `red:lerp(blue, 0.5)`.
        Vector4 lerp(const Vector4& target, float t) const;

        /// Returns `true` if any component is NaN.
        bool isNaN() const;

    };
    
}


#endif
