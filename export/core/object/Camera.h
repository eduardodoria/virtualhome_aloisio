// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef CAMERA_H
#define CAMERA_H

#include "Object.h"
#include "component/CameraComponent.h"
#include "math/Ray.h"

namespace doriax{

    /// `Camera` defines the viewpoint from which the scene is rendered. It supports both orthographic
    /// (2D) and perspective (3D) projection, a look-at target, manual navigation helpers (walk, slide,
    /// orbit), and render-to-texture via an internal `Framebuffer`.
    /// https://docs.doriax.org/reference/classes/camera/
    class DORIAX_API Camera: public Object{

    private:
        static constexpr float ELEVATION_DOT_LIMIT = 0.9998477f; // sin(89 degrees)

        void applyOrthoDefaults(CameraComponent& cameraComponent);
        void applyPerspectiveDefaults(CameraComponent& cameraComponent);

    public:
        Camera(Scene* scene);
        Camera(Scene* scene, Entity entity);
        virtual ~Camera();

        /// Makes this camera the active camera in its scene. Equivalent to calling `scene.setCamera(this)`.
        void activate();

        /// Configures the camera for orthographic projection with explicit clip planes. All objects within
        /// the box `(left, right, bottom, top, near, far)` are rendered.
        void setOrtho(float left, float right, float bottom, float top, float nearValue, float farValue);
        /// Configures the camera for perspective (3D) projection.
        void setPerspective(float yfov, float aspect, float nearValue, float farValue);

        /// When `true` (default), the projection is automatically recalculated when the canvas size
        /// changes. Disable if you manage the projection matrix manually.
        void setAutoResize(bool autoResize);
        /// When `true` (default), the projection is automatically recalculated when the canvas size
        /// changes. Disable if you manage the projection matrix manually.
        bool isAutoResize() const;

        /// Near and far clip plane distances. Objects closer than `nearClip` or further than `farClip` are
        /// not rendered. Tighten these bounds to maximise depth-buffer precision.
        void setNearClip(float nearValue);
        /// Near and far clip plane distances. Objects closer than `nearClip` or further than `farClip` are
        /// not rendered. Tighten these bounds to maximise depth-buffer precision.
        float getNearClip() const;

        /// Near and far clip plane distances. Objects closer than `nearClip` or further than `farClip` are
        /// not rendered. Tighten these bounds to maximise depth-buffer precision.
        void setFarClip(float farValue);
        /// Near and far clip plane distances. Objects closer than `nearClip` or further than `farClip` are
        /// not rendered. Tighten these bounds to maximise depth-buffer precision.
        float getFarClip() const;

        /// Orthographic frustum extents. Set via setOrtho or individually. In auto-resize mode the engine
        /// keeps these aligned to the canvas.
        void setLeftClip(float left);
        /// Orthographic frustum extents. Set via setOrtho or individually. In auto-resize mode the engine
        /// keeps these aligned to the canvas.
        float getLeftClip() const;

        /// Orthographic frustum extents. Set via setOrtho or individually. In auto-resize mode the engine
        /// keeps these aligned to the canvas.
        void setRightClip(float right);
        /// Orthographic frustum extents. Set via setOrtho or individually. In auto-resize mode the engine
        /// keeps these aligned to the canvas.
        float getRightClip() const;

        /// Orthographic frustum extents. Set via setOrtho or individually. In auto-resize mode the engine
        /// keeps these aligned to the canvas.
        void setBottomClip(float bottom);
        /// Orthographic frustum extents. Set via setOrtho or individually. In auto-resize mode the engine
        /// keeps these aligned to the canvas.
        float getBottomClip() const;

        /// Orthographic frustum extents. Set via setOrtho or individually. In auto-resize mode the engine
        /// keeps these aligned to the canvas.
        void setTopClip(float top);
        /// Orthographic frustum extents. Set via setOrtho or individually. In auto-resize mode the engine
        /// keeps these aligned to the canvas.
        float getTopClip() const;

        /// Width-to-height ratio for perspective projection. In auto-resize mode the engine updates this
        /// automatically.
        void setAspect(float aspect);
        /// Width-to-height ratio for perspective projection. In auto-resize mode the engine updates this
        /// automatically.
        float getAspect() const;

        /// Vertical field-of-view in degrees (when `Engine::useDegrees` is `true`). Affects how wide the
        /// perspective frustum opens.
        void setYFov(float yfov);
        /// Vertical field-of-view in degrees (when `Engine::useDegrees` is `true`). Affects how wide the
        /// perspective frustum opens.
        float getYFov() const;

        /// Switches the projection. A new type starts with its default values for the canvas; use setOrtho
        /// or setPerspective to set your own.
        void setType(CameraType type);
        /// Switches the projection. A new type starts with its default values for the canvas; use setOrtho
        /// or setPerspective to set your own.
        CameraType getType() const;

        // Target mode is ON by default and setTarget() turns it back on. While it is
        // on the view matrix is lookAt(worldPosition, worldTarget, worldUp) and the
        // entity's Transform rotation is ignored, so setRotation() followed by
        // setTarget() leaves the rotation with no effect on the view.
        /// Look-at point in local space. When set, the camera orientation is computed each frame so the
        /// camera always faces this point. Disable with disableTarget.
        void setTarget(Vector3 target);
        /// Look-at point in local space. When set, the camera orientation is computed each frame so the
        /// camera always faces this point. Disable with disableTarget.
        void setTarget(const float x, const float y, const float z);
        /// Look-at point in local space. When set, the camera orientation is computed each frame so the
        /// camera always faces this point. Disable with disableTarget.
        Vector3 getTarget() const;

        // Orient the camera from its Transform rotation instead of a target point:
        // forward becomes rotation * Vector3(0, 0, -1).
        void disableTarget();
        bool isUsingTarget() const;

        /// Local up vector used when computing the view matrix from a target. Defaults to `(0, 1, 0)`.
        void setUp(Vector3 up);
        /// Local up vector used when computing the view matrix from a target. Defaults to `(0, 1, 0)`.
        void setUp(const float x, const float y, const float z);
        /// Local up vector used when computing the view matrix from a target. Defaults to `(0, 1, 0)`.
        Vector3 getUp() const;

        /// Use `getWorldDirection()`, `getWorldUp()`, `getWorldRight()` for world-space equivalents.
        Vector3 getDirection() const;
        /// Use `getWorldDirection()`, `getWorldUp()`, `getWorldRight()` for world-space equivalents.
        Vector3 getRight() const;

        Vector3 getWorldTarget() const;

        Vector3 getWorldDirection() const;
        Vector3 getWorldUp() const;
        Vector3 getWorldRight() const;

        /// Computed matrices ready to pass to shaders or custom render pipelines.
        Matrix4 getViewMatrix() const;
        /// Computed matrices ready to pass to shaders or custom render pipelines.
        Matrix4 getProjectionMatrix() const;
        /// Computed matrices ready to pass to shaders or custom render pipelines.
        Matrix4 getViewProjectionMatrix() const;

        /// Rotates the camera's look direction around the up axis by `angle` degrees (yaw). The camera
        /// position stays fixed.
        void rotateView(float angle);
        /// Orbits the camera's position around the current target by `angle` degrees. Useful for orbit
        /// camera controllers.
        void rotatePosition(float angle);

        /// Tilts the camera's look direction up or down (pitch) by `angle` degrees. Position stays fixed.
        void elevateView(float angle);
        /// Moves the camera position up or down along a sphere centered at target. Useful for orbit
        /// elevation.
        void elevatePosition(float angle);

        /// Moves the camera forward along its look direction by `distance` units.
        void walkForward(float distance);
        /// Moves the camera position along the direction toward target by `distance` units. A positive
        /// value zooms in; negative zooms out.
        void zoom(float distance);

        void slide(float distance);
        void slideForward(float distance);
        void slideUp(float distance);

        /// Configure render-to-texture mode.
        void setRenderToTexture(bool renderToTexture);
        /// When `true`, the camera renders to an internal Framebuffer instead of the main window surface.
        /// Retrieve the framebuffer with `getFramebuffer()` and pass it to a `Mesh::setTexture` call to
        /// create render-to-texture effects.
        bool isRenderToTexture() const;

        /// Configure render-to-texture mode.
        Framebuffer* getFramebuffer();
        /// Configure render-to-texture mode.
        void setFramebufferSize(int width, int height);
        /// Configure render-to-texture mode.
        void setFramebufferFilter(TextureFilter filter);

        /// Enables back-to-front depth sorting for transparent objects from this camera's viewpoint.
        /// Disable for orthographic UI cameras where order is determined by hierarchy. It only applies
        /// while depthTest is on — without a depth buffer the camera already draws in submission order.
        void setTransparentSort(bool transparentSort);
        /// Enables back-to-front depth sorting for transparent objects from this camera's viewpoint.
        /// Disable for orthographic UI cameras where order is determined by hierarchy. It only applies
        /// while depthTest is on — without a depth buffer the camera already draws in submission order.
        bool isTransparentSort() const;

        /// When `false`, the camera ignores the depth buffer entirely — no depth test, no depth write — and
        /// composites every renderable in submission order, like a 2D canvas: what is drawn later appears
        /// on top, regardless of its distance. Distance sorting is skipped as well, so transparentSort has
        /// no effect.
        void setDepthTest(bool depthTest);
        /// When `false`, the camera ignores the depth buffer entirely — no depth test, no depth write — and
        /// composites every renderable in submission order, like a 2D canvas: what is drawn later appears
        /// on top, regardless of its distance. Distance sorting is skipped as well, so transparentSort has
        /// no effect.
        bool isDepthTest() const;

        /// Converts a screen-space position (in canvas pixels) to a world-space Ray for mouse picking.
        Ray screenToRay(float x, float y);

        /// Returns the distance between the camera position and the current target point. Useful for zoom
        /// limits in orbit controllers.
        float getDistanceFromTarget() const;

        // runtime view shader parameters, as Scene::setViewShaderParameter
        void setShaderParameter(const std::string& collection, const std::string& name, const Vector4& value);
        void setShaderParameter(const std::string& collection, const std::string& name, const Vector3& value);
        void setShaderParameter(const std::string& collection, const std::string& name, const Vector2& value);
        void setShaderParameter(const std::string& collection, const std::string& name, float value);
        Vector4 getShaderParameter(const std::string& collection, const std::string& name) const;
        bool clearShaderParameter(const std::string& collection, const std::string& name);

        /// Forces an immediate recalculation of view and projection matrices. Called automatically each
        /// frame; call manually only when you need a fresh matrix outside the normal update cycle.
        void updateCamera();
    };

}

#endif //CAMERA_H
