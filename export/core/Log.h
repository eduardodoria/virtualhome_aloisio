// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef log_h
#define log_h

#include "Export.h"

namespace doriax {

    /// `Log` provides static methods for writing messages to the platform console or log sink. Output
    /// goes to the editor's Output panel during play mode, and to `stdout`/`logcat`/Xcode console on
    /// each platform. All methods accept `printf`-style format strings.
    /// https://docs.doriax.org/reference/classes/log/
    class DORIAX_API Log {
    public:
        /// Writes a plain message to the log with no severity prefix. Use for general informational output
        /// and debugging.
        static void print(const char* text, ...);

        /// Logs a `VERBOSE`-level message. Typically compiled out in release; use for high-frequency trace
        /// output such as per-frame diagnostics.
        static void verbose(const char* text, ...);
        /// Logs a `DEBUG`-level message. Use for state dumps, object creation, and lifecycle tracking
        /// during active development.
        static void debug(const char* text, ...);
        /// Logs a `WARN`-level message. Use for recoverable issues: missing optional resources, fallback
        /// paths taken, or unexpected but non-fatal conditions.
        static void warn(const char* text, ...);
        /// Logs an `ERROR`-level message. Use for critical failures that prevent correct execution.
        static void error(const char* text, ...);
    };

}

#endif
