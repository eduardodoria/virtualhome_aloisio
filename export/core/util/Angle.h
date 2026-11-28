// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef angle_h
#define angle_h

#include "Export.h"

namespace doriax {

    /// A static utility class providing angle conversion functions between degrees, radians, and
    /// Doriax's default unit, which is controlled by `Engine::useDegrees`.
    /// https://docs.doriax.org/reference/classes/angle/
    class DORIAX_API Angle {
    public:
        /// Convert a value in radians or degrees to the engine's current default angle unit. If
        /// `Engine::useDegrees` is `true`, `radToDefault()` converts radians → degrees and `degToDefault()`
        /// is a no-op.
        static float radToDefault(float radians);
        /// Convert a value in radians or degrees to the engine's current default angle unit. If
        /// `Engine::useDegrees` is `true`, `radToDefault()` converts radians → degrees and `degToDefault()`
        /// is a no-op.
        static float degToDefault(float degrees);
        /// Convert from the engine's default unit to radians or degrees.
        static float defaultToRad(float angle);
        /// Convert from the engine's default unit to radians or degrees.
        static float defaultToDeg(float angle);
        /// Direct conversion between radians and degrees, independent of the engine's `useDegrees` setting.
        static float radToDeg(float radians);
        /// Direct conversion between radians and degrees, independent of the engine's `useDegrees` setting.
        static float degToRad(float degrees);
    };
    
}

#endif
