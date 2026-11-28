
#ifndef Rect_h
#define Rect_h

// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#include "Vector2.h"
#include "Vector4.h"
#include <string>

namespace doriax {

    /// An axis-aligned rectangle defined by an origin `(x, y)` and size `(width, height)`. Used
    /// throughout the engine for screen regions, texture atlas frames, viewport definitions, and UI
    /// layouts.
    /// https://docs.doriax.org/reference/classes/rect/
    class DORIAX_API Rect{
    private:
        
        float x, y, width, height;
        
    public:
        
        Rect();
        Rect(float x, float y, float width, float height);
        Rect(const Rect& t);
        Rect(const Vector4& v);

        /// Returns a human-readable string like `"Rect(10.000000, 20.000000, 100.000000, 50.000000)"`.
        std::string toString() const;
        
        float operator [] ( const size_t i ) const;
        float& operator [] ( const size_t i );
        Rect& operator = (const Rect& t);
        Rect& operator = (const Vector4& v);
        bool operator == (const Rect& t);
        bool operator != (const Rect& t);
        
        /// The four components of the rectangle.
        float getX() const;
        /// The four components of the rectangle.
        void setX(float x);
        /// The four components of the rectangle.
        float getY() const;
        /// The four components of the rectangle.
        void setY(float y);
        /// The four components of the rectangle.
        float getWidth() const;
        /// The four components of the rectangle.
        void setWidth(float width);
        /// The four components of the rectangle.
        float getHeight() const;
        /// The four components of the rectangle.
        void setHeight(float height);

        /// Returns the rect as a `Vector4(x, y, width, height)`.
        Vector4 getVector();
        
        float* ptr();
        
        /// Sets all four components at once.
        void setRect(float x, float y, float width, float height);
        /// Sets all four components at once.
        void setRect(Rect rect);

        /// Scales and positions this rect to fit inside `rect` while preserving the aspect ratio. Modifies
        /// in-place and returns `*this`.
        Rect& fitOnRect(Rect rect);

        /// Returns `true` if `point` lies inside this rectangle (inclusive).
        bool contains(Vector2 point);

        /// Returns `true` if all components are in the `[0, 1]` range, as expected for normalised UV or NDC
        /// coordinates.
        bool isNormalized() const;
        /// Returns `true` if all four components are zero.
        bool isZero() const;
    };
        
}

#endif /* Rect_h */
