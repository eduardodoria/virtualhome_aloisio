// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef quaternion_h
#define quaternion_h

#include "Vector3.h"
#include "Matrix4.h"

namespace doriax { class Quaternion; }
doriax::Quaternion operator * (float fScalar, const doriax::Quaternion& rkQ);

namespace doriax {

    enum class RotationOrder{
        XYZ,
        XZY,
        YXZ,
        YZX,
        ZXY,
        ZYX
    };

    /// Represents a rotation in 3D space using the quaternion formalism. Quaternions avoid gimbal lock,
    /// support smooth slerp interpolation, and are more numerically stable than Euler-angle
    /// representations for concatenated rotations.
    /// https://docs.doriax.org/reference/classes/quaternion/
    class DORIAX_API Quaternion {
    public:

        float w, x, y, z;

        static const Quaternion IDENTITY;

        Quaternion();
        Quaternion (const Quaternion& rhs);
        Quaternion( const float fW, const float fX, const float fY, const float fZ );
        explicit Quaternion( float* const r );
        Quaternion(const float xAngle, const float yAngle, const float zAngle);
        Quaternion(const float xAngle, const float yAngle, const float zAngle, const RotationOrder& order);
        Quaternion(const Vector3* akAxis);
        Quaternion(const Vector3& xaxis, const Vector3& yaxis, const Vector3& zaxis);
        Quaternion(const float angle, const Vector3& rkAxis);
        Quaternion(const Matrix3& kRot);
        Quaternion(const Matrix4& kRot);

        /// Returns a string like `"Quaternion(1.000000, 0.000000, 0.000000, 0.000000)"`.
        std::string toString() const;

        float operator [] ( const size_t i ) const;
        float& operator [] ( const size_t i );
        float* ptr();
        const float* ptr() const;

        Quaternion& operator = ( const Quaternion& rhs );
        bool operator == ( const Quaternion& rhs ) const;
        bool operator != ( const Quaternion& rhs ) const;
        bool equals(const Quaternion& rhs) const;

        Quaternion operator + ( const Quaternion& rhs ) const;
        Quaternion operator - ( const Quaternion& rhs ) const;
        Quaternion operator * ( float fScalar ) const;

        friend Quaternion (::operator *) (float fScalar, const Quaternion& rkQ);

        Quaternion operator * ( const Quaternion& rhs) const;
        Vector3 operator * (const Vector3& v) const;
        const Quaternion& operator + () const;
        Quaternion operator - () const;

        void swap(Quaternion& other);

        void fromEulerAngles(const float xAngle, const float yAngle, const float zAngle, const RotationOrder& order);
        /// Builds the quaternion from an orthonormal basis of three axes.
        void fromAxes (const Vector3* akAxis);
        /// Builds the quaternion from an orthonormal basis of three axes.
        void fromAxes (const Vector3& xaxis, const Vector3& yaxis, const Vector3& zaxis);
        Quaternion& fromRotationMatrix (const Matrix3& kRot);
        Quaternion& fromRotationMatrix (const Matrix4& kRot);
        /// Converts this quaternion to a `Matrix4` rotation matrix.
        Matrix4 getRotationMatrix() const;
        /// Constructs a 2D-style rotation around the Z axis. Convenience for 2D scenes.
        void fromAngle (const float angle);
        /// Constructs the quaternion from an angle-axis representation. Useful for arbitrary-axis
        /// rotations.
        void fromAngleAxis (const float angle, const Vector3& rkAxis);

        Vector3 getEulerAngles(const RotationOrder& order) const;
        /// Returns the local X, Y, or Z axis expressed in world space — equivalent to rotating the
        /// corresponding unit vector by this quaternion.
        Vector3 xAxis(void) const;
        /// Returns the local X, Y, or Z axis expressed in world space — equivalent to rotating the
        /// corresponding unit vector by this quaternion.
        Vector3 yAxis(void) const;
        /// Returns the local X, Y, or Z axis expressed in world space — equivalent to rotating the
        /// corresponding unit vector by this quaternion.
        Vector3 zAxis(void) const;

        /// Returns the dot product between two quaternions. Values near `1` indicate similar orientations;
        /// near `-1` indicate opposite orientations.
        float dot (const Quaternion& rkQ) const;
        /// Returns the squared length of the quaternion. A normalised quaternion has `norm()` = `1`.
        float norm () const;
        /// `inverse()` returns the inverse (safe for any non-zero quaternion). `unitInverse()` is faster
        /// but only correct for unit quaternions.
        Quaternion inverse () const;
        /// `inverse()` returns the inverse (safe for any non-zero quaternion). `unitInverse()` is faster
        /// but only correct for unit quaternions.
        Quaternion unitInverse () const;
        Quaternion exp () const;
        Quaternion log () const;

        /// Spherical linear interpolation. `t=0` returns `q1`, `t=1` returns `q2`. When `shortestPath` is
        /// `true`, the interpolation always takes the shorter arc.
        static Quaternion slerp(float t, const Quaternion& q1, const Quaternion& q2);
        /// Spherical linear interpolation. `t=0` returns `q1`, `t=1` returns `q2`. When `shortestPath` is
        /// `true`, the interpolation always takes the shorter arc.
        static Quaternion slerp(float t,const  Quaternion& q1, const Quaternion& q2, bool shortestPath);
        static Quaternion slerpExtraSpins (float fT, const Quaternion& rkP, const Quaternion& rkQ, int iExtraSpins);
        /// Normalised linear interpolation. Cheaper than `slerp()` but not constant-speed; suitable for
        /// small angular differences or when speed uniformity is not critical.
        static Quaternion nlerp(float fT, const Quaternion& rkP, const Quaternion& rkQ);
        /// Normalised linear interpolation. Cheaper than `slerp()` but not constant-speed; suitable for
        /// small angular differences or when speed uniformity is not critical.
        static Quaternion nlerp(float fT, const Quaternion& rkP, const Quaternion& rkQ, bool shortestPath);
        /// Spherical cubic (SQUAD) interpolation between two quaternions `rkP` and `rkQ` with inner control
        /// points `rkA` and `rkB`. Used for smooth keyframe animation.
        static Quaternion squad (float fT, const Quaternion& rkP, const Quaternion& rkA, const Quaternion& rkB, const Quaternion& rkQ);
        // +Z faces forward (cameras look down -Z)
        /// Returns a rotation whose local +Z axis faces `forward`, keeping local +Y close to `up`
        /// (`Vector3::UNIT_Y` by default). A zero `forward` returns `IDENTITY`. Cameras look down -Z, so
        /// for a camera call disableTarget and pass `position - target`.
        static Quaternion lookRotation(const Vector3& forward);
        /// Returns a rotation whose local +Z axis faces `forward`, keeping local +Y close to `up`
        /// (`Vector3::UNIT_Y` by default). A zero `forward` returns `IDENTITY`. Cameras look down -Z, so
        /// for a camera call disableTarget and pass `position - target`.
        static Quaternion lookRotation(const Vector3& forward, const Vector3& up);

        /// `normalize()` scales the quaternion in-place to unit length. `normalized()` returns a new unit-
        /// length copy.
        Quaternion& normalize(void);
        /// `normalize()` scales the quaternion in-place to unit length. `normalized()` returns a new unit-
        /// length copy.
        Quaternion normalized() const;
        /// Normalises in-place and returns the original norm.
        float normalizeL(void);
        /// Extracts the roll (Z), pitch (X), or yaw (Y) angle component.
        float getRoll() const;
        /// Extracts the roll (Z), pitch (X), or yaw (Y) angle component.
        float getPitch() const;
        /// Extracts the roll (Z), pitch (X), or yaw (Y) angle component.
        float getYaw() const;

    };
    
}

#endif /* quaternion_h */
