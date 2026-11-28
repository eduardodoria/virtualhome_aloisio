// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef engine_h
#define engine_h

#if defined(__EMSCRIPTEN__)
#  if !defined(__EMSCRIPTEN_PTHREADS__)
#    define NO_THREAD_SUPPORT
#  endif
#endif

#ifndef MAX_LIGHTS
#define MAX_LIGHTS 6
#endif

// 2D lights (Light2DComponent). Also the row count of the 1D polar shadow atlas:
// each shadow-casting 2D light renders its occluders into one atlas row.
#ifndef MAX_LIGHTS_2D
#define MAX_LIGHTS_2D 16
#endif

#ifndef SHADOW_CUBE_FACES
#define SHADOW_CUBE_FACES 6
#endif

#ifndef MAX_SHADOWCASCADES
#define MAX_SHADOWCASCADES 4
#endif

// Projective shadow atlas (directional + spot), one 2D depth map per slot. Each slot costs
// 7 fragment uniform vectors, so keep the grid small (GLES 3.0 guarantees only 224).
#ifndef SHADOW_ATLAS_COLS
#define SHADOW_ATLAS_COLS 3
#endif

#ifndef SHADOW_ATLAS_ROWS
#define SHADOW_ATLAS_ROWS 3
#endif

#ifndef MAX_SHADOW_ATLAS_SLOTS
#define MAX_SHADOW_ATLAS_SLOTS (SHADOW_ATLAS_COLS * SHADOW_ATLAS_ROWS)
#endif

// Point shadow atlas (omnidirectional). Each shadow-casting point light consumes
// SHADOW_CUBE_FACES consecutive slots (one per cube face) and is sampled only in the
// fragment shader, so this atlas is bounded by texture size rather than varyings.
#ifndef SHADOW_POINT_ATLAS_COLS
#define SHADOW_POINT_ATLAS_COLS 6
#endif

#ifndef SHADOW_POINT_ATLAS_ROWS
#define SHADOW_POINT_ATLAS_ROWS 4
#endif

#ifndef MAX_POINT_SHADOW_ATLAS_SLOTS
#define MAX_POINT_SHADOW_ATLAS_SLOTS (SHADOW_POINT_ATLAS_COLS * SHADOW_POINT_ATLAS_ROWS)
#endif

#ifndef MAX_POINT_SHADOW_LIGHTS
#define MAX_POINT_SHADOW_LIGHTS (MAX_POINT_SHADOW_ATLAS_SLOTS / SHADOW_CUBE_FACES)
#endif

#ifndef MAX_SUBMESHES
#define MAX_SUBMESHES 4
#endif

// detail levels per submesh, level 0 being the source geometry
#ifndef MAX_MESH_LODS
#define MAX_MESH_LODS 4
#endif

#ifndef MAX_TILEMAP_TILESRECT
#define MAX_TILEMAP_TILESRECT 64
#endif

#ifndef MAX_TILEMAP_TILES
#define MAX_TILEMAP_TILES 512
#endif

#ifndef MAX_SPRITE_FRAMES
#define MAX_SPRITE_FRAMES 32
#endif

// main font of a text plus its fallbacks
#ifndef MAX_TEXT_FONTS
#define MAX_TEXT_FONTS 4
#endif

#ifndef MAX_BONES
#define MAX_BONES 96
#endif

#ifndef MAX_MORPHTARGETS
#define MAX_MORPHTARGETS 8
#endif

#ifndef MAX_EXTERNAL_BUFFERS
#define MAX_EXTERNAL_BUFFERS 20
#endif

#ifndef MAX_BROADPHASELAYER_3D
#define MAX_BROADPHASELAYER_3D 6
#endif

#ifndef MAX_SHAPES_2D
#define MAX_SHAPES_2D 4
#endif

#ifndef MAX_SHAPE_POINTS_2D
#define MAX_SHAPE_POINTS_2D 8
#endif

#ifndef MAX_SHAPES_3D
#define MAX_SHAPES_3D 4
#endif

#ifndef MAX_SHAPE_VERTICES_3D
#define MAX_SHAPE_VERTICES_3D 64
#endif

#ifndef MAX_SHAPE_INDICES_3D
#define MAX_SHAPE_INDICES_3D 192
#endif

#include "Export.h"
#include "System.h"
#include "util/FunctionSubscribe.h"
#include "math/Rect.h"
#include "util/ThreadUtils.h"
#include "texture/Framebuffer.h"
#include <atomic>
#include <mutex>
#include <set>
#include <unordered_map>
#include <unordered_set>

#define DORIAX_INIT \
    void init(); \
    namespace { \
        struct InitRegistrar { \
            InitRegistrar() { \
                doriax::Engine::getOnInit().add("user_init", &init); \
            } \
        }; \
        static InitRegistrar _doriax_init_registrar; \
    }

namespace doriax {

    class DORIAX_API Scene;
    //class Rect;

    enum class Scaling{
        FITWIDTH,
        FITHEIGHT,
        LETTERBOX,
        CROP,
        STRETCH,
        NATIVE
    };

    // texture power of two strategy
    enum class TextureStrategy{
        FIT,
        RESIZE,
        NONE
    };


    enum class Platform{
        MacOS,
        iOS,
        Web,
        Android,
        Linux,
        Windows
    };

    enum class GraphicBackend{
        GLCORE,
        GLES3,
        D3D11,
        METAL,
        WGPU,
        VULKAN
    };

    enum class BodyType{
        STATIC,
        KINEMATIC,
        DYNAMIC
    };

    enum class ResourceLoadState {
        NotStarted,
        Loading,
        Finished,
        Failed
    };

    // UI focus moves from keys and gamepads
    enum class NavigationDirection{
        NONE,
        UP,
        DOWN,
        LEFT,
        RIGHT,
        NEXT,
        PREVIOUS
    };

    /// Control engine properties and define defaults used across the whole project. `Engine` is
    /// entirely static — never instantiated. It manages the scene stack, canvas size and scaling, the
    /// update loop, platform queries, and all frame/input callback events.
    /// https://docs.doriax.org/reference/classes/engine/
    class DORIAX_API Engine {
    public:
        // draw calls, instances and triangles submitted by the last systemDraw
        struct FrameStats{
            uint32_t drawCalls = 0;
            uint32_t instances = 0;
            uint64_t triangles = 0;
        };

    private:
        //-----Doriax config-----
        static std::vector<Scene*> scenes;
        static std::unordered_set<Scene*> oneTimeScenes;

        static Scene* mainScene;
        
        static int canvasWidth;
        static int canvasHeight;
        
        static int preferredCanvasWidth;
        static int preferredCanvasHeight;
        
        static Rect viewRect;

        static Scaling scalingMode;
        static TextureStrategy textureStrategy;
        
        static bool callMouseInTouchEvent;
        static bool callTouchInMouseEvent;
        static bool useDegrees;

        static bool allowEventsOutCanvas;

        static bool ignoreEventsHandledByUI;

        static bool uiEventReceived;

        // a d-pad or stick direction repeats while held
        static NavigationDirection heldNavigation;
        static double navigationRepeatTime;

        // where each gamepad's left stick points, and whether it moves the UI focus
        struct StickNavigation{
            NavigationDirection direction;
            bool captured;
        };
        static std::unordered_map<int, StickNavigation> stickNavigation;

        // the key, or the gamepad button, holding a UI button down
        struct SubmitSource{
            bool held;
            int gamepad; // -1 for the keyboard
            int button;
        };
        static SubmitSource submitSource;

        // keys and d-pad buttons whose press moved the UI focus, by gamepad (-1 for the keyboard)
        static std::set<std::pair<int, int>> navigationSources;

        static uint64_t lastTime;
        static double updateTimeCount;
        static int fixedStepsLeft;
        
        static double deltatime;
        static double maxDeltatime;
        static float framerate;
        static FrameStats frameStats;
        static FrameStats currentFrameStats;
        
        static double updateTime;

        static std::atomic<bool> viewLoaded;
        static std::atomic<bool> paused;
        static std::atomic<bool> asyncLoading;
        static bool frameRunning;

        static CursorType mouseCursorType;
        static MouseMode mouseMode;

        static Semaphore drawSemaphore;

        // drawSemaphore only excludes async threads from systemDraw(). Main-thread code
        // outside systemDraw() (scene activation, view callbacks, input dispatch) never takes
        // it, so it can still touch scenes/oneTimeScenes while a worker thread is inside
        // executeSceneOnce(). This mutex is what actually guards those two containers.
        // Never block on drawSemaphore while holding it.
        static std::mutex sceneListMutex;

        static Framebuffer* framebuffer;
        // stacked scenes draw here so the frame keeps a single swapchain pass
        static Framebuffer compositeFramebuffer;

        static bool transformCoordPos(float& x, float& y);
        static void calculateCanvas();
        static void updateCameraSizes();
        static void includeScene(size_t index, Scene* scene);
        // Copy for iteration outside sceneListMutex: callbacks invoked while iterating are
        // free to add or remove scenes without invalidating the caller's traversal.
        static std::vector<Scene*> getScenesSnapshot();
        static bool ensureCompositeFramebuffer();
        static void beginCompositeFramebuffer();
        static void endCompositeFramebuffer();
        static void runFrame(bool draw);

        static Scene* getNavigationScene();
        static bool navigateUI(NavigationDirection direction);
        static bool holdNavigation(NavigationDirection direction);
        static bool isNavigationHeld(NavigationDirection direction);
        static bool updateStickNavigation(int gamepad);
        static void releaseStick(int gamepad);
        static void repeatNavigation(double dt);
        static bool pressSubmit(int gamepad, int button, bool repeat);
        static bool releaseSubmit(int gamepad, int button, bool click);

    public:
        class AsyncThreadScope {
        public:
            AsyncThreadScope() { Engine::startAsyncThread(); }
            ~AsyncThreadScope() { Engine::endAsyncThread(); }

            AsyncThreadScope(const AsyncThreadScope&) = delete;
            AsyncThreadScope& operator=(const AsyncThreadScope&) = delete;
        };

        //Engine();
        //virtual ~Engine();
        
        //-----Doriax config-----
        /// Sets the main scene. Pass `nullptr` (C++) or `nil` (Lua) to clear the main scene.
        static void setScene(Scene* scene);
        /// Returns the current main scene, or `nullptr`/`nil` if none is set.
        static Scene* getScene();
        /// Renders an additional scene as a layer on top of the main scene. Commonly used for HUDs,
        /// overlays, or pause menus.
        static void addSceneLayer(Scene* scene);
        /// Adds a scene that runs for a single draw, then is automatically removed. Useful for rendering a
        /// scene to a texture on demand, such as a thumbnail or a preview image. Passing `nullptr` has no
        /// effect.
        static void executeSceneOnce(Scene* scene);
        /// Removes a specific scene from the active scene stack. If it was queued with executeSceneOnce,
        /// the pending one-shot execution is cancelled so the scene can be destroyed safely after this
        /// method returns.
        static void removeScene(Scene* scene);
        /// Removes all layered scenes. When `removeOneTimeScenes` is `true`, one-time scenes added via
        /// executeSceneOnce are also removed.
        static void removeAllSceneLayers(bool removeOneTimeScenes);
        /// Removes all scenes, including the main scene and all layers.
        static void removeAllScenes();

        /// Returns `true` if the given scene is currently in the active scene stack.
        static bool isSceneRunning(Scene* scene);
        /// Returns `true` while any scene queued with executeSceneOnce is still waiting to be drawn. Useful
        /// when the draw loop only runs on demand: a renderer that skips idle frames must keep drawing
        /// while this is `true`, or the queued scenes never render.
        static bool hasScenesToExecuteOnce();
        /// Returns the scene set with setScene.
        static Scene* getMainScene();
        /// Returns the top-most scene in the stack (the most recently added layer, or the main scene if no
        /// layers exist).
        static Scene* getLastScene();

        /// Pauses delivery of gameplay events (onUpdate, onFixedUpdate, input callbacks) without stopping
        /// the render loop. The editor uses this when the project is not in play mode.
        static void pauseGameEvents(bool pause);
        
        /// Logical canvas dimensions after scaling is applied. These may differ from preferredCanvasWidth
        /// when a non-NATIVE scaling mode is active.
        static int getCanvasWidth();
        /// Logical canvas dimensions after scaling is applied. These may differ from preferredCanvasWidth
        /// when a non-NATIVE scaling mode is active.
        static int getCanvasHeight();
        /// Sets the preferred logical canvas dimensions. The actual canvasWidth/canvasHeight reported at
        /// runtime may differ depending on the active scalingMode. It applies immediately, also while a
        /// scene runs: UI and auto-resized cameras follow the new size.
        static void setCanvasSize(int canvasWidth, int canvasHeight);
        
        /// The dimensions originally passed to setCanvasSize, unaffected by scaling.
        static int getPreferredCanvasWidth();
        /// The dimensions originally passed to setCanvasSize, unaffected by scaling.
        static int getPreferredCanvasHeight();
        
        /// Returns the viewport rectangle calculated from canvas size, window size, and scaling mode.
        static Rect getViewRect();
        
        /// Controls how the logical canvas is mapped to the physical window. See Scaling for each mode.
        /// Like setCanvasSize, a change applies immediately to the running scenes.
        static void setScalingMode(Scaling scalingMode);
        /// Controls how the logical canvas is mapped to the physical window. See Scaling for each mode.
        /// Like setCanvasSize, a change applies immediately to the running scenes.
        static Scaling getScalingMode();

        /// Controls automatic resizing of non-power-of-two textures on hardware that requires it. It
        /// applies to textures loaded after it is set.
        static void setTextureStrategy(TextureStrategy textureStrategy);
        /// Controls automatic resizing of non-power-of-two textures on hardware that requires it. It
        /// applies to textures loaded after it is set.
        static TextureStrategy getTextureStrategy();
        
        /// When `true`, receiving a touch event also fires the equivalent mouse event. Useful for cross-
        /// platform testing.
        static void setCallMouseInTouchEvent(bool callMouseInTouchEvent);
        /// When `true`, receiving a touch event also fires the equivalent mouse event. Useful for cross-
        /// platform testing.
        static bool isCallMouseInTouchEvent();

        /// When `true`, receiving a mouse event also fires the equivalent touch event.
        static void setCallTouchInMouseEvent(bool callTouchInMouseEvent);
        /// When `true`, receiving a mouse event also fires the equivalent touch event.
        static bool isCallTouchInMouseEvent();
        
        /// When `true` (default), angle parameters in the API expect degrees. Set to `false` to use radians
        /// throughout.
        static void setUseDegrees(bool useDegrees);
        /// When `true` (default), angle parameters in the API expect degrees. Set to `false` to use radians
        /// throughout.
        static bool isUseDegrees();

        /// When `true`, mouse move and scroll events are delivered even when the cursor is outside the
        /// canvas bounds.
        static void setAllowEventsOutCanvas(bool allowEventsOutCanvas);
        /// When `true`, mouse move and scroll events are delivered even when the cursor is outside the
        /// canvas bounds.
        static bool isAllowEventsOutCanvas();

        /// When `true`, gameplay input callbacks are skipped for events already consumed by a UI widget.
        /// That covers pointer and touch events, and the keys, gamepad buttons, and left stick that move
        /// and press the focused button.
        static void setIgnoreEventsHandledByUI(bool ignoreEventsHandledByUI);
        /// When `true`, gameplay input callbacks are skipped for events already consumed by a UI widget.
        /// That covers pointer and touch events, and the keys, gamepad buttons, and left stick that move
        /// and press the focused button.
        static bool isIgnoreEventsHandledByUI();

        /// Returns `true` inside an input callback when a UI widget consumed that event. With
        /// ignoreEventsHandledByUI turned off, gameplay code can use it to skip UI clicks and menu keys.
        static bool isUIEventReceived();
        static bool isTypingInUI(Scene* except = nullptr);
        
        /// Same as updateTime but accepts the interval in milliseconds.
        static void setUpdateTimeMS(unsigned int updateTimeMS);
        /// Fixed-update interval in seconds. Used by `onFixedUpdate` and the physics simulation step. Also
        /// accepted in milliseconds via setUpdateTimeMS.
        static void setUpdateTime(float updateTime);
        /// Fixed-update interval in seconds. Used by `onFixedUpdate` and the physics simulation step. Also
        /// accepted in milliseconds via setUpdateTimeMS.
        static float getUpdateTime();

        // Interpolation alpha in [0,1) representing how far between the previous and the next
        // fixed-update step the current rendered frame is. Useful for visual interpolation of
        // physics-driven entities to remove temporal aliasing.
        /// Value in `0, 1)` representing how far the current rendered frame is between the previous and
        /// next fixed-update steps. Physics bodies are already drawn with it (see [PhysicsSystem
        /// interpolation); use it to interpolate anything else you move from `onFixedUpdate`.
        static double getInterpolationAlpha();

        // Fixed steps still to run in this frame, the current one included (1 outside the fixed phase).
        static int getFixedStepsLeft();

        /// Changes the OS mouse cursor shape. See CursorType.
        static void setMouseCursor(CursorType type);
        /// Changes the OS mouse cursor shape. See CursorType.
        static CursorType getMouseCursor();

        /// Sets how the mouse cursor behaves — a single state that covers both its visibility and whether
        /// it is free, locked, or confined. See MouseMode for every value.
        static void setMouseMode(MouseMode mode);
        /// Sets how the mouse cursor behaves — a single state that covers both its visibility and whether
        /// it is free, locked, or confined. See MouseMode for every value.
        static MouseMode getMouseMode();
        /// Sets the mouse position in logical canvas coordinates and updates `Input.getMousePosition()`.
        static void setMousePosition(float x, float y);
        
        /// Returns the Platform the engine is currently running on.
        static Platform getPlatform();
        /// Returns the active GraphicBackend.
        static GraphicBackend getGraphicBackend();
        /// Returns `true` when any OpenGL backend (GLCORE, GLES3) is active.
        static bool isOpenGL();
        /// Current frames-per-second estimate. Computed from the raw (unclamped) frame time, so it stays
        /// accurate even on stalled frames where deltatime is clamped.
        static float getFramerate();
        /// Time elapsed in seconds since the last draw frame. Multiply movement speeds by `deltatime`
        /// inside `onUpdate` to make motion frame-rate independent.
        static float getDeltatime();

        static void beginFrameStats();
        static void addDrawStats(uint32_t instances, uint64_t triangles);
        static const FrameStats& getFrameStats();

        // Upper bound (in seconds) for the value returned by getDeltatime() and used by the update loop. Default 0.25.
        static float getMaxDeltatime();
        static void setMaxDeltatime(float seconds);

        // Monotonic wall-clock time in seconds, independent of scene pause / update loop.
        /// Monotonic wall-clock time in seconds, independent of scene pausing and update loop throttling.
        static double getSystemTime();

        /// Enable background resource loading. When active, GPU resource creation must be committed on the
        /// main thread via commitThreadQueue.
        static void setAsyncLoading(bool enable);
        /// Enable background resource loading. When active, GPU resource creation must be committed on the
        /// main thread via commitThreadQueue.
        static bool isAsyncLoading();

        /// Used to safely create GPU resources from background threads:
        static void startAsyncThread();
        /// Used to safely create GPU resources from background threads:
        static void commitThreadQueue();
        /// Used to safely create GPU resources from background threads:
        static void endAsyncThread();
        /// Used to safely create GPU resources from background threads:
        static bool isAsyncThread();
        /// Returns `true` after the graphics surface is ready (after onViewLoaded fires).
        static bool isViewLoaded();
        // inside systemDraw(): scenes are updating, a stack must not be torn down
        static bool isFrameRunning();

        /// Sets the maximum number of worker threads used for background asset loading.
        static void setMaxResourceLoadingThreads(size_t maxThreads);
        /// Returns the number of resources still waiting to be loaded on background threads.
        static size_t getQueuedResourceCount();

        /// Off-screen render target for the full frame output. When set, the engine renders to this
        /// framebuffer instead of the window surface.
        static void setFramebuffer(Framebuffer* framebuffer);
        /// Off-screen render target for the full frame output. When set, the engine renders to this
        /// framebuffer instead of the window surface.
        static Framebuffer* getFramebuffer();
        /// Fully clears the texture, texture-data, model, shader, sound, and font caches. This also
        /// destroys pooled GPU textures and shaders, including entries that are still referenced elsewhere.
        /// Use it for engine or graphics-view teardown, not routine level unloading.
        static void clearPools();
        // Drops pool entries no longer referenced (e.g. after scenes are destroyed on project switch)
        /// Removes cache entries that are no longer referenced outside their pool while keeping resources
        /// that active scenes or engine objects still own. Pending sound and decoded texture-data work is
        /// allowed to finish before those caches are swept. Shader missing/failed state and custom-shader
        /// registrations are also reset.
        static void clearUnusedPools();

        /// Removes all registered callbacks from all engine events. When `includeLifecycle` is `false`,
        /// lifecycle events such as `onViewLoaded` are preserved.
        static void clearAllSubscriptions(bool includeLifecycle);
        // Callbacks scripts left on a scene's components and physics events. Needed before the
        // code behind them goes away, like the editor unloading the project library
        /// Removes the callbacks registered on a scene's components — Button `onPress`, UI pointer and
        /// focus events, panel, scrollbar, text edit, sound, and action events. clearAllSubscriptions
        /// covers the engine's own events; this one covers the per-component events.
        static void clearComponentSubscriptions(Scene* scene);
        static void removeSubscriptionsByTag(const std::string& substring);

        //-----Doriax API functions-----
        static void systemInit(int argc, char* argv[], System* system);
        static void systemViewLoaded();
        static void systemViewChanged();
        static void systemDraw();
        // systemDraw() without drawing, for a view that can't be seen
        static void systemUpdate();
        static void systemViewDestroyed();
        static void systemShutdown();

        static void systemPause();
        static void systemResume();

        static void systemTouchStart(int pointer, float x, float y);
        static void systemTouchEnd(int pointer, float x, float y);
        static void systemTouchMove(int pointer, float x, float y);
        static void systemTouchCancel();
        // One interrupted finger. Not a release: no pointer-up and no click.
        static void systemTouchCancel(int pointer);

        static void systemMouseDown(int button, float x, float y, int mods);
        static void systemMouseUp(int button, float x, float y, int mods);
        static void systemMouseMove(float x, float y, int mods);
        static void systemMouseScroll(float xoffset, float yoffset, int mods);
        static void systemMouseEnter();
        static void systemMouseLeave();

        static void systemKeyDown(int key, bool repeat, int mods);
        static void systemKeyUp(int key, bool repeat, int mods);

        static void systemCharInput(wchar_t codepoint);

        static void systemGamepadConnect(int gamepad, const std::string& name);
        static void systemGamepadDisconnect(int gamepad);
        static void systemGamepadButtonDown(int gamepad, int button);
        static void systemGamepadButtonUp(int gamepad, int button);
        static void systemGamepadAxisMove(int gamepad, int axis, float value);

        //-----Doriax user events-----
        // Safe accessor for the Init event
        static FunctionSubscribe<void()>& getOnInit();

        // Existing events (keep these as they are safe for runtime usage)
        static FunctionSubscribe<void()> onViewLoaded;
        static FunctionSubscribe<void()> onViewChanged;
        static FunctionSubscribe<void()> onViewDestroyed;
        static FunctionSubscribe<void()> onDraw;
        static FunctionSubscribe<void()> onUpdate;
        static FunctionSubscribe<void()> onFixedUpdate;
        static FunctionSubscribe<void()> onPostUpdate;
        static FunctionSubscribe<void()> onPause;
        static FunctionSubscribe<void()> onResume;
        static FunctionSubscribe<void()> onShutdown;
        // The stack loaded by SceneManager is ready, before its loading scene closes.
        static FunctionSubscribe<void()> onSceneLoaded;
        static FunctionSubscribe<void(int,float,float)> onTouchStart;
        static FunctionSubscribe<void(int,float,float)> onTouchEnd;
        static FunctionSubscribe<void(int,float,float)> onTouchMove;
        // One finger was interrupted. Not a pointer-up, so it does not click.
        static FunctionSubscribe<void(int,float,float)> onTouchCancel;
        static FunctionSubscribe<void(int,float,float,int)> onMouseDown;
        static FunctionSubscribe<void(int,float,float,int)> onMouseUp;
        static FunctionSubscribe<void(float,float,int)> onMouseScroll;
        static FunctionSubscribe<void(float,float,int)> onMouseMove;
        static FunctionSubscribe<void()> onMouseEnter;
        static FunctionSubscribe<void()> onMouseLeave;
        static FunctionSubscribe<void(int,bool,int)> onKeyDown;
        static FunctionSubscribe<void(int,bool,int)> onKeyUp;
        static FunctionSubscribe<void(wchar_t)> onCharInput;
        static FunctionSubscribe<void(int)> onGamepadConnect;
        static FunctionSubscribe<void(int)> onGamepadDisconnect;
        static FunctionSubscribe<void(int,int)> onGamepadButtonDown;
        static FunctionSubscribe<void(int,int)> onGamepadButtonUp;
        static FunctionSubscribe<void(int,int,float)> onGamepadAxisMove;

    };
    
}

#endif /* engine_h */
