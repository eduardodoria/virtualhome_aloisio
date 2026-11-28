// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef SCENE_H
#define SCENE_H

#include "Entity.h"
#include "SubSystem.h"
#include "EntityRegistry.h"
#include "Export.h"
#include "SceneSettings.h"
#include "render/Render.h"
#include "math/Vector2.h"
#include "shader/ShaderParameters.h"
#include <string>
#include <unordered_map>
#include <vector>


namespace doriax{

    class Camera;

    // LightState, ShadowQuality and ToneMapping live in SceneSettings.h (they are scene-setting types).

    enum class UIEventState {
        NOT_SET,
        ENABLED,
        DISABLED
    };

    /// A `Scene` is the root container for all objects, systems, and resources in a project. It manages
    /// the active camera, background color, global illumination, shadow settings, mesh detail levels,
    /// the optional depth prepass, and the update/draw lifecycle. You typically create one or more
    /// scenes at startup and set the active one with `Engine::setScene`.
    /// https://docs.doriax.org/reference/classes/scene/
    class DORIAX_API Scene : public EntityRegistry {
    private:

        Entity camera;
        Entity defaultCamera;
        Entity viewCamera;

        // All persistent scene configuration lives here (defaults from SceneSettings). The
        // public getters/setters below delegate to it, keeping the side effects (shader
        // reloads) and color-space conversions that can't live in a plain-data struct.
        // Gravity's live value stays in PhysicsSystem; settings.gravity* is only the default.
        SceneSettings settings;

        // runtime shader parameters, never saved
        ShaderUniformValues runtimeShaderParameters;
        std::unordered_map<Entity, ShaderUniformValues> viewShaderParameters;
        ShaderUniformValues mainViewShaderParameters;
        WindParameterProvider windProvider;
        // saved and runtime scene values merged
        ShaderParameterTable shaderParameterTable;
        bool needUpdateShaderParameterTable;

        UIEventState uiEventState;

        std::vector<std::pair<std::string, std::shared_ptr<SubSystem>>> systems;

        void init();
        Entity createDefaultCamera();

    protected:

        void onComponentAdded(Entity entity, ComponentId componentId) override {
            for (auto const& pair : systems) {
                pair.second->onComponentAdded(entity, componentId);
            }
        }

        void onComponentRemoved(Entity entity, ComponentId componentId) override {
            for (auto const& pair : systems) {
                pair.second->onComponentRemoved(entity, componentId);
            }
        }

        void onEntityDestroyed(Entity entity, Signature signature) override {
            if (entity == viewCamera) {
                viewCamera = NULL_ENTITY;
            }
            viewShaderParameters.erase(entity);
            for (auto const& pair : systems) {
                for (ComponentId componentId = 0; componentId < signature.size(); ++componentId) {
                    if (signature.test(componentId)) {
                        pair.second->onComponentRemoved(entity, componentId);
                    }
                }
            }
        }

    public:

        Scene();
        Scene(EntityPool defaultPool);
        virtual ~Scene();

        /// Initializes the scene subsystems. Called automatically by the engine when the scene is added via
        /// `Engine::setScene` or `Engine::addSceneLayer`. Only call manually when managing scenes outside
        /// the engine lifecycle.
        void load();
        // world transforms and bounds a script reads in init(), before the first update;
        // the generated stack start calls it for its new scenes, editor Play starts from updated ones
        void prepareScripts();
        /// Tears down all subsystems and destroys every entity in the scene. Called automatically by the
        /// engine when the scene is removed from the stack.
        void destroy();
        /// Triggers a render pass for this scene. Normally called by the engine each frame; use only for
        /// custom render pipelines.
        void draw();
        /// Runs one variable-step update for all subscribed systems. `dt` is the frame delta in seconds.
        /// Normally called by the engine.
        void update(double dt);
        /// Runs one fixed-step update for physics and other time-sensitive systems. `dt` equals
        /// Engine::updateTime. Normally called by the engine.
        void fixedUpdate(double dt);

        /// Removes all event subscriptions whose tag string contains `substring`. Used to clean up
        /// callbacks belonging to a destroyed script or component.
        void removeSubscriptionsByTag(const std::string& substring);

        /// Recalculates the active camera's projection to match the current canvas size. Called
        /// automatically when the canvas changes; call manually after resizing the viewport from script.
        void updateCameraSize();

        /// Sets the active camera for this scene. Only one camera can be active at a time. Pass the
        /// `Camera` object or its underlying `Entity` handle.
        void setCamera(Camera* camera);
        /// Sets the active camera for this scene. Only one camera can be active at a time. Pass the
        /// `Camera` object or its underlying `Entity` handle.
        void setCamera(Entity camera);
        /// Returns the entity handle of the currently active camera.
        Entity getCamera() const;

        // draws from this camera while getCamera() keeps the game one
        /// Draws the scene from `camera` instead of the active camera, while getCamera keeps returning the
        /// active one, so scripts, audio, and UI events are unaffected. Effects tied to the main camera
        /// (shadows, GTAO, SSR, post-processing, terrain and mesh detail) follow the view camera. Pass
        /// `NULL_ENTITY` to draw from the active camera again. The editor uses it for its detached camera.
        void setViewCamera(Entity camera);
        /// Returns the camera the scene is drawn from: the view camera when one is set, otherwise the
        /// active camera.
        Entity getRenderCamera() const;

        /// Sets the clear color used before rendering the scene each frame.
        void setBackgroundColor(Vector4 color);
        /// Sets the clear color used before rendering the scene each frame.
        void setBackgroundColor(float red, float green, float blue);
        /// Sets the clear color used before rendering the scene each frame.
        void setBackgroundColor(float red, float green, float blue, float alpha);
        /// Background clear color for the scene, in RGBA [0, 1] range. Convenience overloads accept `(r, g,
        /// b)` or `(r, g, b, a)` floats directly.
        Vector4 getBackgroundColor() const;

        /// Filter quality of 3D shadow map edges (PCF kernel size, applied instantly with no shader
        /// rebuild):
        void setShadowQuality(ShadowQuality quality);
        /// Filter quality of 3D shadow map edges (PCF kernel size, applied instantly with no shader
        /// rebuild):
        ShadowQuality getShadowQuality() const;

        /// Scene-wide mesh detail levels. `meshLodEnabled` (default `false`) turns them on: each mesh gets
        /// simplified index ranges and draws one once its geometric error projects below `meshLodThreshold`
        /// screen pixels (default `1`). While it is off no levels are built, and turning it off frees their
        /// GPU buffers. The threshold is clamped to `≥ 0`. Changing either takes effect immediately; a mesh
        /// can opt out with lodEnabled.
        void setMeshLodEnabled(bool enabled);
        /// Scene-wide mesh detail levels. `meshLodEnabled` (default `false`) turns them on: each mesh gets
        /// simplified index ranges and draws one once its geometric error projects below `meshLodThreshold`
        /// screen pixels (default `1`). While it is off no levels are built, and turning it off frees their
        /// GPU buffers. The threshold is clamped to `≥ 0`. Changing either takes effect immediately; a mesh
        /// can opt out with lodEnabled.
        bool isMeshLodEnabled() const;

        /// Scene-wide mesh detail levels. `meshLodEnabled` (default `false`) turns them on: each mesh gets
        /// simplified index ranges and draws one once its geometric error projects below `meshLodThreshold`
        /// screen pixels (default `1`). While it is off no levels are built, and turning it off frees their
        /// GPU buffers. The threshold is clamped to `≥ 0`. Changing either takes effect immediately; a mesh
        /// can opt out with lodEnabled.
        void setMeshLodThreshold(float pixels);
        /// Scene-wide mesh detail levels. `meshLodEnabled` (default `false`) turns them on: each mesh gets
        /// simplified index ranges and draws one once its geometric error projects below `meshLodThreshold`
        /// screen pixels (default `1`). While it is off no levels are built, and turning it off frees their
        /// GPU buffers. The threshold is clamped to `≥ 0`. Changing either takes effect immediately; a mesh
        /// can opt out with lodEnabled.
        float getMeshLodThreshold() const;

        /// Writes a depth-only pass for the main camera before the opaque colour draws, so overlapping
        /// pixels fail the depth test instead of running the lit shader. Off by default. Toggling it
        /// reloads meshes (the prepass pipelines are built with each mesh).
        void setDepthPrepassEnabled(bool enabled);
        /// Writes a depth-only pass for the main camera before the opaque colour draws, so overlapping
        /// pixels fail the depth test instead of running the lit shader. Off by default. Toggling it
        /// reloads meshes (the prepass pipelines are built with each mesh).
        bool isDepthPrepassEnabled() const;

        /// Enables ambient occlusion, computed in screen space as ground truth ambient occlusion (GTAO). It
        /// darkens the ambient/indirect lighting (IBL or global illumination) in creases and contact areas;
        /// it does not affect direct light. Toggling it recompiles lit mesh shaders. Applies to the main
        /// camera.
        void setGTAOEnabled(bool gtaoEnabled);
        /// Enables ambient occlusion, computed in screen space as ground truth ambient occlusion (GTAO). It
        /// darkens the ambient/indirect lighting (IBL or global illumination) in creases and contact areas;
        /// it does not affect direct light. Toggling it recompiles lit mesh shaders. Applies to the main
        /// camera.
        bool isGTAOEnabled() const;

        /// How far occluders count, in world units; they fade out over the last 30% of it. Larger values
        /// gather occlusion from farther surfaces (broader, softer AO); smaller values keep it to tight
        /// contact creases. Close to the camera its reach on screen stops at a quarter of the image height.
        /// Default `0.5`.
        void setGTAORadius(float radius);
        /// How far occluders count, in world units; they fade out over the last 30% of it. Larger values
        /// gather occlusion from farther surfaces (broader, softer AO); smaller values keep it to tight
        /// contact creases. Close to the camera its reach on screen stops at a quarter of the image height.
        /// Default `0.5`.
        float getGTAORadius() const;

        /// Strength of the effect, applied as an exponent on the visibility; higher values darken occluded
        /// areas more, and around `2` comes closer to ray-traced AO. Default `1.0`.
        void setGTAOIntensity(float intensity);
        /// Strength of the effect, applied as an exponent on the visibility; higher values darken occluded
        /// areas more, and around `2` comes closer to ray-traced AO. Default `1.0`.
        float getGTAOIntensity() const;

        /// How soon occluders far in front of a surface stop counting. The depth buffer has no thickness,
        /// so a chair leg in front of the floor looks like a wall to GTAO and leaves a dark halo behind it;
        /// higher values treat such occluders as thin. `0` treats every occluder as solid, which suits
        /// dense grass and foliage; around `1` suits furniture and railings. Default `1.0`.
        void setGTAOThinOccluders(float thinOccluders);
        /// How soon occluders far in front of a surface stop counting. The depth buffer has no thickness,
        /// so a chair leg in front of the floor looks like a wall to GTAO and leaves a dark halo behind it;
        /// higher values treat such occluders as thin. `0` treats every occluder as solid, which suits
        /// dense grass and foliage; around `1` suits furniture and railings. Default `1.0`.
        float getGTAOThinOccluders() const;

        /// Computes and blurs the occlusion at half the width and height, for about a quarter of the cost,
        /// and lit meshes upsample it. The depth pre-pass stays at full size. AO comes out a little softer.
        /// Default `false`.
        void setGTAOHalfResolution(bool halfResolution);
        /// Computes and blurs the occlusion at half the width and height, for about a quarter of the cost,
        /// and lit meshes upsample it. The depth pre-pass stays at full size. AO comes out a little softer.
        /// Default `false`.
        bool isGTAOHalfResolution() const;

        /// Debug aid: when enabled, lit meshes output the raw screen-space AO buffer as grayscale instead
        /// of their shaded color, so you can inspect and tune the occlusion directly. Not serialized.
        void setGTAODebug(bool debug);
        /// Debug aid: when enabled, lit meshes output the raw screen-space AO buffer as grayscale instead
        /// of their shaded color, so you can inspect and tune the occlusion directly. Not serialized.
        bool isGTAODebug() const;

        // the SSAO names of the GTAO settings, removed in a later version
        [[deprecated("use setGTAOEnabled")]] void setSSAOEnabled(bool enabled){ setGTAOEnabled(enabled); }
        [[deprecated("use isGTAOEnabled")]] bool isSSAOEnabled() const{ return isGTAOEnabled(); }
        [[deprecated("use setGTAORadius")]] void setSSAORadius(float radius){ setGTAORadius(radius); }
        [[deprecated("use getGTAORadius")]] float getSSAORadius() const{ return getGTAORadius(); }
        [[deprecated("use setGTAOIntensity")]] void setSSAOIntensity(float intensity){ setGTAOIntensity(intensity); }
        [[deprecated("use getGTAOIntensity")]] float getSSAOIntensity() const{ return getGTAOIntensity(); }
        [[deprecated("use setGTAOHalfResolution")]] void setSSAOHalfResolution(bool halfResolution){ setGTAOHalfResolution(halfResolution); }
        [[deprecated("use isGTAOHalfResolution")]] bool isSSAOHalfResolution() const{ return isGTAOHalfResolution(); }
        [[deprecated("use setGTAODebug")]] void setSSAODebug(bool debug){ setGTAODebug(debug); }
        [[deprecated("use isGTAODebug")]] bool isSSAODebug() const{ return isGTAODebug(); }
        [[deprecated("GTAO has no bias")]] void setSSAOBias(float){}
        [[deprecated("GTAO has no bias")]] float getSSAOBias() const{ return 0.0f; }

        // runtime values of "#pragma scene Collection.name" parameters, over the saved defaults
        void setShaderParameter(const std::string& collection, const std::string& name, const Vector4& value);
        void setShaderParameter(const std::string& collection, const std::string& name, const Vector3& value);
        void setShaderParameter(const std::string& collection, const std::string& name, const Vector2& value);
        void setShaderParameter(const std::string& collection, const std::string& name, float value);
        Vector4 getShaderParameter(const std::string& collection, const std::string& name) const;
        bool clearShaderParameter(const std::string& collection, const std::string& name);

        // saved with the scene, by "Collection.name"
        void setShaderParameterDefaults(const ShaderUniformValues& values);
        const ShaderUniformValues& getShaderParameterDefaults() const;
        // drops every runtime scene and view value, and the wind travel
        void resetRuntimeShaderParameters();

        // runtime values of "#pragma view Collection.name" parameters for one camera
        void setViewShaderParameter(Entity camera, const std::string& collection, const std::string& name, const Vector4& value);
        void setViewShaderParameter(Entity camera, const std::string& collection, const std::string& name, const Vector3& value);
        void setViewShaderParameter(Entity camera, const std::string& collection, const std::string& name, const Vector2& value);
        void setViewShaderParameter(Entity camera, const std::string& collection, const std::string& name, float value);
        Vector4 getViewShaderParameter(Entity camera, const std::string& collection, const std::string& name) const;
        bool clearViewShaderParameter(Entity camera, const std::string& collection, const std::string& name);

        // runtime view values of whichever camera renders the scene
        void setMainViewShaderParameter(const std::string& collection, const std::string& name, const Vector4& value);
        void setMainViewShaderParameter(const std::string& collection, const std::string& name, const Vector3& value);
        void setMainViewShaderParameter(const std::string& collection, const std::string& name, const Vector2& value);
        void setMainViewShaderParameter(const std::string& collection, const std::string& name, float value);
        Vector4 getMainViewShaderParameter(const std::string& collection, const std::string& name) const;
        bool clearMainViewShaderParameter(const std::string& collection, const std::string& name);

        void updateShaderParameters(double dt, bool paused);
        const ShaderParameterTable& getShaderParameterTable();
        void resolveViewShaderParameters(Entity camera, ShaderParameterTable& table);

        /// Enables screen-space reflections. SSR reflects on-screen geometry by marching the camera
        /// depth/G-buffer, and where it finds a hit it replaces the surface's environment reflection (the
        /// IBL sky or a reflection probe) rather than adding to it, falling back to that reflection where
        /// the ray misses. Requires a framebuffer destination (editor viewport, render-to-texture camera,
        /// or engine framebuffer) and applies to the main camera. Toggling it reloads meshes to build the
        /// G-buffer shaders.
        void setSSREnabled(bool ssrEnabled);
        /// Enables screen-space reflections. SSR reflects on-screen geometry by marching the camera
        /// depth/G-buffer, and where it finds a hit it replaces the surface's environment reflection (the
        /// IBL sky or a reflection probe) rather than adding to it, falling back to that reflection where
        /// the ray misses. Requires a framebuffer destination (editor viewport, render-to-texture camera,
        /// or engine framebuffer) and applies to the main camera. Toggling it reloads meshes to build the
        /// G-buffer shaders.
        bool isSSREnabled() const;

        /// Maximum reflection ray length in view-space units. Longer rays catch more distant reflections at
        /// higher cost. Default `8.0`.
        void setSSRMaxDistance(float maxDistance);
        /// Maximum reflection ray length in view-space units. Longer rays catch more distant reflections at
        /// higher cost. Default `8.0`.
        float getSSRMaxDistance() const;

        /// Depth-compare tolerance (view-space units) for accepting a ray hit. Smaller is stricter; larger
        /// fills gaps but can smear at object contacts. Default `0.5`.
        void setSSRThickness(float thickness);
        /// Depth-compare tolerance (view-space units) for accepting a ray hit. Smaller is stricter; larger
        /// fills gaps but can smear at object contacts. Default `0.5`.
        float getSSRThickness() const;

        /// Linear march sample count. Higher gives sharper, longer reflections (and helps thin contacts
        /// register) at more cost. Default `48`.
        void setSSRMaxSteps(int maxSteps);
        /// Linear march sample count. Higher gives sharper, longer reflections (and helps thin contacts
        /// register) at more cost. Default `48`.
        int getSSRMaxSteps() const;

        /// Overall reflection strength multiplier applied in the composite. Default `1.0`.
        void setSSRIntensity(float intensity);
        /// Overall reflection strength multiplier applied in the composite. Default `1.0`.
        float getSSRIntensity() const;

        /// Glossy blur amount in `[0..1]`. `0` keeps mirror-sharp reflections; higher values blur the
        /// reflection in proportion to each surface's roughness. Default `0.0`.
        void setSSRBlur(float blur);
        /// Glossy blur amount in `[0..1]`. `0` keeps mirror-sharp reflections; higher values blur the
        /// reflection in proportion to each surface's roughness. Default `0.0`.
        float getSSRBlur() const;

        /// Debug visualization of the SSR G-buffer, rendered full-screen: `0` off, `1` reflection buffer,
        /// `2` normal, `3` roughness, `4` metallic, `5` albedo, `6` IBL specular. Not serialized.
        void setSSRDebugMode(int mode);
        /// Debug visualization of the SSR G-buffer, rendered full-screen: `0` off, `1` reflection buffer,
        /// `2` normal, `3` roughness, `4` metallic, `5` albedo, `6` IBL specular. Not serialized.
        int getSSRDebugMode() const;

        /// Adds a glow around the bright parts of the image, on the main camera, before the post-process
        /// passes. See Bloom. Default `false`.
        void setBloomEnabled(bool bloomEnabled);
        /// Adds a glow around the bright parts of the image, on the main camera, before the post-process
        /// passes. See Bloom. Default `false`.
        bool isBloomEnabled() const;

        /// Linear brightness of the brightest colour channel where the glow starts; `1` is white. Default
        /// `0.8`.
        void setBloomThreshold(float threshold);
        /// Linear brightness of the brightest colour channel where the glow starts; `1` is white. Default
        /// `0.8`.
        float getBloomThreshold() const;

        /// Soft start below the threshold, as a share of it, in `[0..1]`. `0` cuts hard at the threshold.
        /// Default `0.5`.
        void setBloomKnee(float knee);
        /// Soft start below the threshold, as a share of it, in `[0..1]`. `0` cuts hard at the threshold.
        /// Default `0.5`.
        float getBloomKnee() const;

        /// Strength of the glow added over the image. Default `1.0`.
        void setBloomIntensity(float intensity);
        /// Strength of the glow added over the image. Default `1.0`.
        float getBloomIntensity() const;

        /// How far the glow spreads, in `[0..1]`: `0` keeps it close to the bright parts, `1` spreads it
        /// wide. Default `0.7`.
        void setBloomRadius(float radius);
        /// How far the glow spreads, in `[0..1]`: `0` keeps it close to the bright parts, `1` spreads it
        /// wide. Default `0.7`.
        float getBloomRadius() const;

        /// Draws the main camera into a float buffer that keeps brightness above white until the tone
        /// curve, on devices with float render targets. See HDR and tone mapping. Default `false`.
        void setHDREnabled(bool hdrEnabled);
        /// Draws the main camera into a float buffer that keeps brightness above white until the tone
        /// curve, on devices with float render targets. See HDR and tone mapping. Default `false`.
        bool isHDREnabled() const;

        /// Linear multiplier of the scene brightness before the tone curve. Default `1.0`.
        void setExposure(float exposure);
        /// Linear multiplier of the scene brightness before the tone curve. Default `1.0`.
        float getExposure() const;

        /// The ToneMapping curve from the scene brightness to the screen, applied before the post-process
        /// passes. Default `NONE`.
        void setToneMapping(ToneMapping toneMapping);
        /// The ToneMapping curve from the scene brightness to the screen, applied before the post-process
        /// passes. Default `NONE`.
        ToneMapping getToneMapping() const;

        /// Renders the main camera into an internal buffer of fixedResolutionWidth × fixedResolutionHeight
        /// and upscales the result to the view rect, instead of rendering at the window's native
        /// resolution. Takes effect only when this scene is the Engine main scene; scenes added as layers
        /// always render at native resolution. Letterboxing, input mapping, and object coordinates keep
        /// following the canvas and scaling mode. In the editor, the fixed resolution is applied during
        /// play mode only. Toggling at runtime rebuilds the scene's render pipelines, which may cause a
        /// brief hitch — prefer changing the size instead. See Multiple Resolutions.
        void setFixedResolutionEnabled(bool fixedResolutionEnabled);
        /// Renders the main camera into an internal buffer of fixedResolutionWidth × fixedResolutionHeight
        /// and upscales the result to the view rect, instead of rendering at the window's native
        /// resolution. Takes effect only when this scene is the Engine main scene; scenes added as layers
        /// always render at native resolution. Letterboxing, input mapping, and object coordinates keep
        /// following the canvas and scaling mode. In the editor, the fixed resolution is applied during
        /// play mode only. Toggling at runtime rebuilds the scene's render pipelines, which may cause a
        /// brief hitch — prefer changing the size instead. See Multiple Resolutions.
        bool isFixedResolutionEnabled() const;

        void setFixedResolutionWidth(unsigned int width);
        unsigned int getFixedResolutionWidth() const;

        void setFixedResolutionHeight(unsigned int height);
        unsigned int getFixedResolutionHeight() const;

        void setFixedResolutionSize(unsigned int width, unsigned int height);

        /// Sampling filter used when the fixed-resolution image is upscaled to the view rect:
        /// `TextureFilter::NEAREST` (default) keeps hard pixel edges for a pixel-art look;
        /// `TextureFilter::LINEAR` interpolates smoothly, which suits fixed resolution used purely as a
        /// performance measure.
        void setFixedResolutionFilter(TextureFilter filter);
        /// Sampling filter used when the fixed-resolution image is upscaled to the view rect:
        /// `TextureFilter::NEAREST` (default) keeps hard pixel edges for a pixel-art look;
        /// `TextureFilter::LINEAR` interpolates smoothly, which suits fixed resolution used purely as a
        /// performance measure.
        TextureFilter getFixedResolutionFilter() const;

        /// Overrides automatic lighting detection. See LightState.
        void setLightState(LightState state);
        /// Controls whether the render system activates the lighting pass. See LightState.
        LightState getLightState() const;

        /// Sets the ambient (global illumination) light for the scene. Intensity scales brightness; color
        /// tints the light. Flat-shaded or unlit materials are not affected.
        void setGlobalIllumination(float intensity, Vector3 color);
        /// Sets the ambient (global illumination) light for the scene. Intensity scales brightness; color
        /// tints the light. Flat-shaded or unlit materials are not affected.
        void setGlobalIllumination(float intensity);
        /// Sets the ambient (global illumination) light for the scene. Intensity scales brightness; color
        /// tints the light. Flat-shaded or unlit materials are not affected.
        void setGlobalIllumination(Vector3 color);

        /// Part of setGlobalIllumination. Controls the brightness of the ambient light applied uniformly
        /// across the scene.
        float getGlobalIlluminationIntensity() const;
        /// Part of setGlobalIllumination. Controls the tint of the ambient light (linear color, [0,1] per
        /// channel).
        Vector3 getGlobalIlluminationColor() const;
        Vector3 getGlobalIlluminationColorLinear() const;

        /// Sets the ambient light for the 2D lighting path (see Light2D). Every Light2D adds on top of this
        /// base level, so dim the ambient to make 2D lights visible. Separate from setGlobalIllumination,
        /// which drives the 3D PBR ambient.
        void setAmbientLight2D(float intensity, Vector3 color);
        /// Sets the ambient light for the 2D lighting path (see Light2D). Every Light2D adds on top of this
        /// base level, so dim the ambient to make 2D lights visible. Separate from setGlobalIllumination,
        /// which drives the 3D PBR ambient.
        void setAmbientLight2D(float intensity);
        /// Sets the ambient light for the 2D lighting path (see Light2D). Every Light2D adds on top of this
        /// base level, so dim the ambient to make 2D lights visible. Separate from setGlobalIllumination,
        /// which drives the 3D PBR ambient.
        void setAmbientLight2D(Vector3 color);

        /// Part of setAmbientLight2D. Controls the brightness of the 2D ambient light applied to 2D-lit
        /// objects. Defaults to `1.0` (fully lit), so a scene looks unchanged until you dim it.
        float getAmbientLight2DIntensity() const;
        /// Part of setAmbientLight2D. Controls the tint of the 2D ambient light.
        Vector3 getAmbientLight2DColor() const;
        Vector3 getAmbientLight2DColorLinear() const;

        /// Filter quality of 2D light shadows (PCF taps along the 1D polar shadow map). More taps smooth
        /// the same penumbra width (set per light by Light2D — shadowSoftness), removing banding on wide
        /// penumbras. Changing it takes effect immediately (no shader rebuild).
        void setShadow2DQuality(ShadowQuality quality);
        /// Filter quality of 2D light shadows (PCF taps along the 1D polar shadow map). More taps smooth
        /// the same penumbra width (set per light by Light2D — shadowSoftness), removing banding on wide
        /// penumbras. Changing it takes effect immediately (no shader rebuild).
        ShadowQuality getShadow2DQuality() const;

        // convenience forwarders to PhysicsSystem gravity
        /// Gravity of the 2D physics world (Box2D), in meters per second squared. Affects every dynamic
        /// Body2D in the scene, scaled per body by gravityScale. Independent from gravity3D. Changing it at
        /// runtime does not wake sleeping bodies. Forwards to the scene's PhysicsSystem. Default `(0,
        /// -9.81)`.
        Vector2 getGravity2D() const;
        /// Gravity of the 2D physics world (Box2D), in meters per second squared. Affects every dynamic
        /// Body2D in the scene, scaled per body by gravityScale. Independent from gravity3D. Changing it at
        /// runtime does not wake sleeping bodies. Forwards to the scene's PhysicsSystem. Default `(0,
        /// -9.81)`.
        void setGravity2D(Vector2 gravity);
        /// Gravity of the 2D physics world (Box2D), in meters per second squared. Affects every dynamic
        /// Body2D in the scene, scaled per body by gravityScale. Independent from gravity3D. Changing it at
        /// runtime does not wake sleeping bodies. Forwards to the scene's PhysicsSystem. Default `(0,
        /// -9.81)`.
        void setGravity2D(float x, float y);

        /// Gravity of the 3D physics world (Jolt), in meters per second squared. Affects every dynamic
        /// Body3D in the scene, scaled per body by gravityFactor. Independent from gravity2D. Changing it
        /// at runtime does not wake sleeping bodies. Forwards to the scene's PhysicsSystem. Default `(0,
        /// -9.81, 0)`.
        Vector3 getGravity3D() const;
        /// Gravity of the 3D physics world (Jolt), in meters per second squared. Affects every dynamic
        /// Body3D in the scene, scaled per body by gravityFactor. Independent from gravity2D. Changing it
        /// at runtime does not wake sleeping bodies. Forwards to the scene's PhysicsSystem. Default `(0,
        /// -9.81, 0)`.
        void setGravity3D(Vector3 gravity);
        /// Gravity of the 3D physics world (Jolt), in meters per second squared. Affects every dynamic
        /// Body3D in the scene, scaled per body by gravityFactor. Independent from gravity2D. Changing it
        /// at runtime does not wake sleeping bodies. Forwards to the scene's PhysicsSystem. Default `(0,
        /// -9.81, 0)`.
        void setGravity3D(float x, float y, float z);

        /// Scene default `mesh` shader file (`.glsl`) or shader graph (`.shader`), as a project-relative
        /// path such as `"shaders/toon.glsl"`. Every submesh whose material has no shader of its own uses
        /// it; an empty string (default) means the engine built-in. A shader set on the material with
        /// Mesh.setShader always takes priority. Changing the value reloads the meshes. Its parameter
        /// values can be set for the whole scene with setDefaultShaderUniform. In C++,
        /// `setDefaultCustomShader(ShaderType type, path)` and `getDefaultCustomShader(type)` reach this
        /// and the other five defaults by type. See Custom Shaders — Scene default shaders.
        void setDefaultMeshShader(const std::string& path);
        /// Scene default `mesh` shader file (`.glsl`) or shader graph (`.shader`), as a project-relative
        /// path such as `"shaders/toon.glsl"`. Every submesh whose material has no shader of its own uses
        /// it; an empty string (default) means the engine built-in. A shader set on the material with
        /// Mesh.setShader always takes priority. Changing the value reloads the meshes. Its parameter
        /// values can be set for the whole scene with setDefaultShaderUniform. In C++,
        /// `setDefaultCustomShader(ShaderType type, path)` and `getDefaultCustomShader(type)` reach this
        /// and the other five defaults by type. See Custom Shaders — Scene default shaders.
        const std::string& getDefaultMeshShader() const;

        /// Scene default `ui` shader for UI components without a shader of their own. Same semantics as
        /// defaultMeshShader.
        void setDefaultUIShader(const std::string& path);
        /// Scene default `ui` shader for UI components without a shader of their own. Same semantics as
        /// defaultMeshShader.
        const std::string& getDefaultUIShader() const;

        /// Scene default `sky` shader for a Sky component without a shader of its own. Same semantics as
        /// defaultMeshShader.
        void setDefaultSkyShader(const std::string& path);
        /// Scene default `sky` shader for a Sky component without a shader of its own. Same semantics as
        /// defaultMeshShader.
        const std::string& getDefaultSkyShader() const;

        /// Scene default `points` shader for Points components without a shader of their own. Same
        /// semantics as defaultMeshShader.
        void setDefaultPointsShader(const std::string& path);
        /// Scene default `points` shader for Points components without a shader of their own. Same
        /// semantics as defaultMeshShader.
        const std::string& getDefaultPointsShader() const;

        /// Scene default `lines` shader for Lines components without a shader of their own. Same semantics
        /// as defaultMeshShader.
        void setDefaultLinesShader(const std::string& path);
        /// Scene default `lines` shader for Lines components without a shader of their own. Same semantics
        /// as defaultMeshShader.
        const std::string& getDefaultLinesShader() const;

        /// Scene default `water` shader for Water components without a shader of their own. Same semantics
        /// as defaultMeshShader. Such a water uses it for both hooks, the surface and the underwater fade.
        void setDefaultWaterShader(const std::string& path);
        /// Scene default `water` shader for Water components without a shader of their own. Same semantics
        /// as defaultMeshShader. Such a water uses it for both hooks, the surface and the underwater fade.
        const std::string& getDefaultWaterShader() const;

        void setDefaultCustomShader(ShaderType type, const std::string& path);
        const std::string& getDefaultCustomShader(ShaderType type) const;

        // parameter values of a default shader, under those of the components inheriting it
        void setDefaultShaderUniforms(ShaderType type, const ShaderUniformValues& values);
        const ShaderUniformValues& getDefaultShaderUniforms(ShaderType type) const;
        /// Scene values for the parameters the scene default shader of `type` declares (see ShaderType), by
        /// name. Every material or component that inherits that default reads them for the parameters it
        /// does not set itself; a value set on it with setShaderUniform wins. Setting a value only rewrites
        /// the uploaded blocks, so it can run every frame. A narrower value leaves the remaining components
        /// at zero, and a parameter with no value on either side reads its declared default. A type without
        /// a scene default is ignored. `getDefaultShaderUniform` returns the scene's stored value, zero
        /// when unset; `removeDefaultShaderUniform` drops it and returns whether it existed. The values
        /// stay when the default shader changes, so a shader with the same parameter names picks them up.
        /// See Custom Shaders — Scene default shaders.
        void setDefaultShaderUniform(ShaderType type, const std::string& name, const Vector4& value);
        /// Scene values for the parameters the scene default shader of `type` declares (see ShaderType), by
        /// name. Every material or component that inherits that default reads them for the parameters it
        /// does not set itself; a value set on it with setShaderUniform wins. Setting a value only rewrites
        /// the uploaded blocks, so it can run every frame. A narrower value leaves the remaining components
        /// at zero, and a parameter with no value on either side reads its declared default. A type without
        /// a scene default is ignored. `getDefaultShaderUniform` returns the scene's stored value, zero
        /// when unset; `removeDefaultShaderUniform` drops it and returns whether it existed. The values
        /// stay when the default shader changes, so a shader with the same parameter names picks them up.
        /// See Custom Shaders — Scene default shaders.
        void setDefaultShaderUniform(ShaderType type, const std::string& name, const Vector3& value);
        /// Scene values for the parameters the scene default shader of `type` declares (see ShaderType), by
        /// name. Every material or component that inherits that default reads them for the parameters it
        /// does not set itself; a value set on it with setShaderUniform wins. Setting a value only rewrites
        /// the uploaded blocks, so it can run every frame. A narrower value leaves the remaining components
        /// at zero, and a parameter with no value on either side reads its declared default. A type without
        /// a scene default is ignored. `getDefaultShaderUniform` returns the scene's stored value, zero
        /// when unset; `removeDefaultShaderUniform` drops it and returns whether it existed. The values
        /// stay when the default shader changes, so a shader with the same parameter names picks them up.
        /// See Custom Shaders — Scene default shaders.
        void setDefaultShaderUniform(ShaderType type, const std::string& name, const Vector2& value);
        /// Scene values for the parameters the scene default shader of `type` declares (see ShaderType), by
        /// name. Every material or component that inherits that default reads them for the parameters it
        /// does not set itself; a value set on it with setShaderUniform wins. Setting a value only rewrites
        /// the uploaded blocks, so it can run every frame. A narrower value leaves the remaining components
        /// at zero, and a parameter with no value on either side reads its declared default. A type without
        /// a scene default is ignored. `getDefaultShaderUniform` returns the scene's stored value, zero
        /// when unset; `removeDefaultShaderUniform` drops it and returns whether it existed. The values
        /// stay when the default shader changes, so a shader with the same parameter names picks them up.
        /// See Custom Shaders — Scene default shaders.
        void setDefaultShaderUniform(ShaderType type, const std::string& name, float value);
        Vector4 getDefaultShaderUniform(ShaderType type, const std::string& name) const;
        bool removeDefaultShaderUniform(ShaderType type, const std::string& name);
        // inherited values of this shader, null when it has its own
        const ShaderUniformValues* getInheritedShaderUniforms(ShaderType type, const std::string& shader) const;

        // ordered user post-process chain; setting it rebuilds the RenderSystem passes
        // unless only uniform values changed
        /// Ordered chain of fullscreen post-process passes run over the scene's finished image, on the main
        /// camera only. Each entry is a PostProcessPass with the shader file to run, an enable flag, and
        /// the values and textures of the parameters it declares. In Lua the property is a 1-based sequence
        /// of `PostProcessPass` values (a copy — assign it back to apply changes); build the chain as a
        /// sequence (a `{...}` literal or `table.insert`), whose array order is the pass order, and note
        /// that `pass_index` arguments such as setPostProcessUniform count from 0.
        const std::vector<PostProcessPass>& getPostProcessPasses() const;
        /// Ordered chain of fullscreen post-process passes run over the scene's finished image, on the main
        /// camera only. Each entry is a PostProcessPass with the shader file to run, an enable flag, and
        /// the values and textures of the parameters it declares. In Lua the property is a 1-based sequence
        /// of `PostProcessPass` values (a copy — assign it back to apply changes); build the chain as a
        /// sequence (a `{...}` literal or `table.insert`), whose array order is the pass order, and note
        /// that `pass_index` arguments such as setPostProcessUniform count from 0.
        void setPostProcessPasses(const std::vector<PostProcessPass>& passes);

        // one #pragma param value of a pass; rewrites the value without rebuilding the chain
        /// Sets one parameter of the pass at `index` (0 = first pass of postProcessPasses), by the name its
        /// shader declares with `#pragma param`. Only the uploaded block is rewritten, and the chain is not
        /// rebuilt, so it can run every frame. A narrower value leaves the remaining components at zero; a
        /// parameter with no value reads its declared default. An index past the chain logs an error and is
        /// ignored. `getPostProcessUniform` returns the stored value, zero when unset;
        /// `removePostProcessUniform` drops it (the parameter reads its declared default again) and returns
        /// whether it existed.
        void setPostProcessUniform(unsigned int index, const std::string& name, const Vector4& value);
        /// Sets one parameter of the pass at `index` (0 = first pass of postProcessPasses), by the name its
        /// shader declares with `#pragma param`. Only the uploaded block is rewritten, and the chain is not
        /// rebuilt, so it can run every frame. A narrower value leaves the remaining components at zero; a
        /// parameter with no value reads its declared default. An index past the chain logs an error and is
        /// ignored. `getPostProcessUniform` returns the stored value, zero when unset;
        /// `removePostProcessUniform` drops it (the parameter reads its declared default again) and returns
        /// whether it existed.
        void setPostProcessUniform(unsigned int index, const std::string& name, const Vector3& value);
        /// Sets one parameter of the pass at `index` (0 = first pass of postProcessPasses), by the name its
        /// shader declares with `#pragma param`. Only the uploaded block is rewritten, and the chain is not
        /// rebuilt, so it can run every frame. A narrower value leaves the remaining components at zero; a
        /// parameter with no value reads its declared default. An index past the chain logs an error and is
        /// ignored. `getPostProcessUniform` returns the stored value, zero when unset;
        /// `removePostProcessUniform` drops it (the parameter reads its declared default again) and returns
        /// whether it existed.
        void setPostProcessUniform(unsigned int index, const std::string& name, const Vector2& value);
        /// Sets one parameter of the pass at `index` (0 = first pass of postProcessPasses), by the name its
        /// shader declares with `#pragma param`. Only the uploaded block is rewritten, and the chain is not
        /// rebuilt, so it can run every frame. A narrower value leaves the remaining components at zero; a
        /// parameter with no value reads its declared default. An index past the chain logs an error and is
        /// ignored. `getPostProcessUniform` returns the stored value, zero when unset;
        /// `removePostProcessUniform` drops it (the parameter reads its declared default again) and returns
        /// whether it existed.
        void setPostProcessUniform(unsigned int index, const std::string& name, float value);
        Vector4 getPostProcessUniform(unsigned int index, const std::string& name) const;
        bool removePostProcessUniform(unsigned int index, const std::string& name);
        /// Sets a texture parameter of the pass at `index` (0 = first pass of postProcessPasses), by the
        /// name its shader declares with `#pragma param texture2D` or `textureCube`. An empty texture draws
        /// the declared default. A change rebuilds the chain on the next frame, so it is not something to
        /// call every frame. An index past the chain logs an error and is ignored. `getPostProcessTexture`
        /// returns the stored texture, empty when none or when the index is past the chain.
        void setPostProcessTexture(unsigned int index, const std::string& name, const Texture& texture);
        Texture getPostProcessTexture(unsigned int index, const std::string& name) const;
        /// Turns the pass at `index` on or off. A change rebuilds the chain on the next frame (the compiled
        /// shader is kept, so it is cheap, but not something to toggle every frame). An index past the
        /// chain logs an error; `isPostProcessPassEnabled` returns `false` for it.
        void setPostProcessPassEnabled(unsigned int index, bool enabled);
        bool isPostProcessPassEnabled(unsigned int index) const;

        /// Returns `true` if this scene is currently the topmost scene that is able to receive UI pointer
        /// events. The engine calls this internally to route events to the correct scene layer.
        bool canReceiveUIEvents();

        /// Per-scene override for UI event routing. See UIEventState.
        UIEventState getEnableUIEvents() const;
        /// Per-scene override for UI event routing. See UIEventState.
        void setEnableUIEvents(UIEventState enableUIEvents);
        /// Per-scene override for UI event routing. See UIEventState.
        void enableUIEvents();

        /// Returns `true` if UI events are enabled for this scene (either via explicit `ENABLED` state or
        /// engine default).
        bool isEnableUIEvents() const;
        /// Per-scene override for UI event routing. See UIEventState.
        void setEnableUIEvents(bool enableUIEvents);

        // System methods

        template<typename T>
        std::shared_ptr<T> registerSystem(){
            const char* typeName = typeid(T).name();

            auto it = std::find_if(systems.begin(), systems.end(), [&](const auto& pair) { return pair.first == typeName; });

            assert(it == systems.end() && "Registering system more than once");

            auto system = std::make_shared<T>(this);
            systems.push_back(std::make_pair(typeName, system));
            return system;
        }

        template<typename T>
        std::shared_ptr<T> getSystem(){
            const char* typeName = typeid(T).name();

            auto it = std::find_if(systems.begin(), systems.end(), [&](const auto& pair) { return pair.first == typeName; });

            assert(it != systems.end() && "System not found.");

            return std::dynamic_pointer_cast<T>(it->second);
        }
    };

}

#endif //SCENE_H