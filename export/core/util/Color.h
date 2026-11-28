
// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef color_h
#define color_h

#include "Vector3.h"
#include "Vector4.h"

namespace doriax {

    /// A static utility class providing colour space conversion between linear (physically-based) and
    /// sRGB (perceptually uniform, display-encoded) colour spaces.
    /// https://docs.doriax.org/reference/classes/color/
    class DORIAX_API Color {
    private:
        static float GAMMA;
        static float INV_GAMMA;

    public:

        /// Converts a linear colour to sRGB display-encoded space. Use this when you need to display a
        /// physically-accurate linear value to the user as a readable colour (e.g. in a UI colour picker).
        static Vector3 linearTosRGB(const float r, const float g, const float b);
        /// Converts a linear colour to sRGB display-encoded space. Use this when you need to display a
        /// physically-accurate linear value to the user as a readable colour (e.g. in a UI colour picker).
        static Vector3 linearTosRGB(Vector3 color);
        /// Converts a linear colour to sRGB display-encoded space. Use this when you need to display a
        /// physically-accurate linear value to the user as a readable colour (e.g. in a UI colour picker).
        static Vector4 linearTosRGB(const float r, const float g, const float b, const float a);
        /// Converts a linear colour to sRGB display-encoded space. Use this when you need to display a
        /// physically-accurate linear value to the user as a readable colour (e.g. in a UI colour picker).
        static Vector4 linearTosRGB(Vector4 color);

        /// Converts an sRGB colour to linear space. Use this before assigning a colour from a design tool
        /// or a hex code to a Material or light property.
        static Vector3 sRGBToLinear(const float r, const float g, const float b);
        /// Converts an sRGB colour to linear space. Use this before assigning a colour from a design tool
        /// or a hex code to a Material or light property.
        static Vector3 sRGBToLinear(Vector3 srgbIn);
        /// Converts an sRGB colour to linear space. Use this before assigning a colour from a design tool
        /// or a hex code to a Material or light property.
        static Vector4 sRGBToLinear(const float r, const float g, const float b, const float a);
        /// Converts an sRGB colour to linear space. Use this before assigning a colour from a design tool
        /// or a hex code to a Material or light property.
        static Vector4 sRGBToLinear(Vector4 srgbIn);

    };
    
}

#endif //color_h
