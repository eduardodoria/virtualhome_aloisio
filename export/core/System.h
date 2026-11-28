// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef SYSTEM_H
#define SYSTEM_H

#define D_LOG_VERBOSE 1
#define D_LOG_DEBUG 2
#define D_LOG_WARN 3
#define D_LOG_ERROR 4

#include "Export.h"
#include <stdio.h>
#include <string>
#include <vector>
#include "io/Data.h"
#include "sokol_gfx.h"

namespace doriax {
    class Engine;

    class AdMobBackend;
    class InAppPurchaseBackend;
    class WebPortalBackend;

    enum class CursorType{
        ARROW, // default
        IBEAM,
        CROSSHAIR,
        POINTING_HAND,
        RESIZE_EW,
        RESIZE_NS,
        RESIZE_NWSE,
        RESIZE_NESW,
        RESIZE_ALL,
        NOT_ALLOWED
    };

    // How the mouse cursor behaves. A single authoritative state replaces the old
    // independent "show cursor" and "mouse locked" flags: visibility and motion
    // confinement are two axes of one mode, so only the valid combinations exist.
    enum class MouseMode{
        NORMAL,   // visible, moves freely (default)
        HIDDEN,   // hidden, moves freely (absolute position still reported)
        CAPTURED, // hidden and locked to the window; relative motion only (mouse-look)
        CONFINED  // visible, but cannot leave the window bounds
    };

    /// `System` is a virtual platform-abstraction layer. It provides screen dimensions, file-system
    /// paths, virtual keyboard control, fullscreen management, and persistent key-value storage. You
    /// access it via `System::instance()` in C++ or the global `System` table in Lua.
    /// https://docs.doriax.org/reference/classes/system/
    class DORIAX_API System {
    private:

        friend class Engine;

        static System* systemInstance;

        // Only Engine is allowed to inject an external System implementation.
        static void setSystemInstance(System* system);

    protected:

        System() {}

    public:
        std::vector<std::string> args;

        static System& instance();

        virtual ~System() {}

        // *******
        // Used for user and Lua
        // *******
        /// Physical screen (window) dimensions in pixels. These may differ from Engine::canvasWidth /
        /// canvasHeight when a scaling mode other than `NATIVE` is active.
        virtual int getScreenWidth() = 0;
        virtual int getScreenHeight() = 0;

        /// Returns the MSAA sample count configured for the current graphics backend (e.g. 1, 2, or 4).
        /// Useful when creating render targets that must match the main framebuffer.
        virtual int getSampleCount();

        // Touch is the main input, as on phones and tablets; a laptop with a touch
        // screen and a mouse is not a touch device
        /// Returns `true` when touch is the main input, as on phones and tablets. Android and iOS always
        /// report it. On the web the browser decides from its primary pointer, so a phone reports `true`
        /// and a laptop with a touch screen and a mouse reports `false`. Desktop platforms report `false`,
        /// and the editor reports `true` while touch simulation is on.
        virtual bool isTouchDevice();

        /// Displays the platform's on-screen keyboard with `text` as the initial input buffer. Has no
        /// effect on desktop platforms. On iOS/Android, raises the software keyboard and fires
        /// `Engine::onCharInput` for each key typed.
        virtual void showVirtualKeyboard(std::wstring text = L"");
        /// Dismisses the on-screen keyboard.
        virtual void hideVirtualKeyboard();

        /// Query and control fullscreen mode. On desktop platforms, `requestFullscreen()` typically toggles
        /// borderless fullscreen; on web, it requests the Fullscreen API. Has no effect on mobile (always
        /// fullscreen).
        virtual bool isFullscreen();
        /// Query and control fullscreen mode. On desktop platforms, `requestFullscreen()` typically toggles
        /// borderless fullscreen; on web, it requests the Fullscreen API. Has no effect on mobile (always
        /// fullscreen).
        virtual void requestFullscreen();
        virtual void exitFullscreen();

        // Desktop window control. Maximize/resize/resizable are no-ops where
        // the platform offers no such control (mobile, web, sokol app backend);
        // setWindowTitle also applies on web (tab title) and sokol.
        // quit() closes the app, except on iOS where it is a no-op.
        virtual bool isWindowMaximized();
        virtual void maximizeWindow();
        virtual void restoreWindow();
        virtual void setWindowSize(int width, int height);
        virtual bool isWindowResizable();
        virtual void setWindowResizable(bool resizable);
        virtual void setWindowTitle(const std::string& title);
        /// Closes the application. The shutdown happens after the current frame ends, so it is safe to call
        /// from a button callback or any other script code, and `Engine::onShutdown` still runs before the
        /// app goes away.
        virtual void quit();

        /// Returns the platform path directory separator: `'/'` on Unix/macOS/iOS/Android/Web, `'\\'` on
        /// Windows.
        virtual char getDirSeparator();
        
        /// Returns the root path for read-only assets bundled with the project: the project's assets
        /// directory in the editor, and the `assets` folder beside the executable in an exported build.
        /// Prepend this to asset file names when opening files directly from C++. In Lua and the high-level
        /// C++ loaders (`setTexture`, etc.), paths are automatically resolved relative to the asset root.
        virtual std::string getAssetPath();
        /// Returns a writable per-user data directory (Documents on iOS, internal storage on Android,
        /// `%AppData%` on Windows, `~/.local/share` on Linux). Use for save files and configuration.
        virtual std::string getUserDataPath();
        /// Returns the base path prepended when Lua `require()` looks for script modules and when a
        /// `ScriptComponent` entry is loaded: the project's Lua directory in the editor, and the `lua`
        /// folder beside the executable in an exported build.
        virtual std::string getLuaPath();
        /// Returns the directory holding compiled `.sdat` shader binaries, and the root for `shader://`
        /// paths: the project's `shaders` folder in the editor, and `assets/shaders` beside the executable
        /// in an exported build. The folder name is fixed, not configurable.
        virtual std::string getShaderPath();
        // Where the editor keeps the models it imports; empty when each sits next to its source
        /// Returns the directory holding the glTF conversions of FBX models: the project's
        /// `.doriax/imported` folder in the editor. It is empty in an exported build, where each conversion
        /// sits beside its FBX's path as `<name>.fbx.glb`. See 3D Graphics — FBX models.
        virtual std::string getImportPath();

        // *******
        // Used only for engine
        // *******
        virtual sg_environment getSokolEnvironment();
        virtual sg_swapchain getSokolSwapchain();

        virtual void setMouseCursor(CursorType type);
        virtual void setMouseMode(MouseMode mode);
        virtual void setMousePosition(float x, float y);

        virtual FILE* platformFopen(const char* fname, const char* mode);
        virtual bool syncFileSystem();

        virtual void platformLog(const int type, const char *fmt, va_list args);

        virtual bool getBoolForKey(const char *key, bool defaultValue);
        virtual int getIntegerForKey(const char *key, int defaultValue);
        virtual long getLongForKey(const char *key, long defaultValue);
        virtual float getFloatForKey(const char *key, float defaultValue);
        virtual double getDoubleForKey(const char *key, double defaultValue);
        virtual Data getDataForKey(const char *key, const Data& defaultValue);
        virtual std::string getStringForKey(const char *key, const std::string& defaultValue);

        virtual void setBoolForKey(const char *key, bool value);
        virtual void setIntegerForKey(const char *key, int value);
        virtual void setLongForKey(const char *key, long value);
        virtual void setFloatForKey(const char *key, float value);
        virtual void setDoubleForKey(const char *key, double value);
        virtual void setDataForKey(const char *key, Data& value);
        virtual void setStringForKey(const char* key, const std::string& value);

        virtual void removeKey(const char *key);

        // Services in core/service, null where the platform or the build has none
        virtual AdMobBackend* getAdMobBackend();
        virtual InAppPurchaseBackend* getInAppPurchaseBackend();
        virtual WebPortalBackend* getWebPortalBackend();
    };

}


#endif //SYSTEM_H
