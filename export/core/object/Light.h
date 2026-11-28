// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef LIGHT_H
#define LIGHT_H

#include "Object.h"

namespace doriax{

    /// Represents a light source in a 3D scene. Doriax supports three light types — directional, point,
    /// and spot — all sharing the same `Light` class. The light type determines which properties have
    /// effect: a directional light uses `direction` and an unlimited `range`, a point light radiates in
    /// all directions with a finite `range`, and a spot light uses `direction` with either cone angles
    /// or an optional projected mask.
    /// https://docs.doriax.org/reference/classes/light/
    class DORIAX_API Light: public Object{
    public:
        Light(Scene* scene);
        Light(Scene* scene, Entity entity);
        virtual ~Light();

        /// The light model to use. See LightType for the available values. Changing the type at run-time is
        /// supported.
        void setType(LightType type);
        /// The light model to use. See LightType for the available values. Changing the type at run-time is
        /// supported.
        LightType getType() const;

        /// The normalised direction vector the light shines towards. Used by `DIRECTIONAL` and `SPOT`
        /// lights.
        void setDirection(Vector3 direction);
        /// The normalised direction vector the light shines towards. Used by `DIRECTIONAL` and `SPOT`
        /// lights.
        void setDirection(const float x, const float y, const float z);
        /// The normalised direction vector the light shines towards. Used by `DIRECTIONAL` and `SPOT`
        /// lights.
        Vector3 getDirection() const;

        /// The RGB color of the emitted light, in sRGB. Each channel ranges from `0.0` to `1.0` for
        /// standard colours, though values above `1.0` are valid for HDR scenes. It is stored linear
        /// internally, so the value read back is the sRGB form of the stored one.
        void setColor(Vector3 color);
        /// The RGB color of the emitted light, in sRGB. Each channel ranges from `0.0` to `1.0` for
        /// standard colours, though values above `1.0` are valid for HDR scenes. It is stored linear
        /// internally, so the value read back is the sRGB form of the stored one.
        void setColor(const float r, const float g, const float b);
        /// The RGB color of the emitted light, in sRGB. Each channel ranges from `0.0` to `1.0` for
        /// standard colours, though values above `1.0` are valid for HDR scenes. It is stored linear
        /// internally, so the value read back is the sRGB form of the stored one.
        Vector3 getColor() const;

        /// The maximum distance (in world units) at which the light has any effect. Relevant for `POINT`
        /// and `SPOT` lights. `DIRECTIONAL` lights have an infinite range and ignore this value.
        void setRange(float range);
        /// The maximum distance (in world units) at which the light has any effect. Relevant for `POINT`
        /// and `SPOT` lights. `DIRECTIONAL` lights have an infinite range and ignore this value.
        float getRange() const;

        /// A multiplier applied to the light's color. `1.0` is the default. Higher values create a brighter
        /// light without altering the hue. At `0` the light is off and leaves its slot to another light.
        void setIntensity(float intensity);
        /// A multiplier applied to the light's color. `1.0` is the default. Higher values create a brighter
        /// light without altering the hue. At `0` the light is off and leaves its slot to another light.
        float getIntensity() const;

        void setConeAngle(float inner, float outer);
        /// Define the shape of a `SPOT` light. The angle is specified in degrees (or radians if
        /// `Engine::useDegrees` is `false`).
        void setInnerConeAngle(float inner);
        /// Define the shape of a `SPOT` light. The angle is specified in degrees (or radians if
        /// `Engine::useDegrees` is `false`).
        float getInnerConeAngle() const;
        /// Define the shape of a `SPOT` light. The angle is specified in degrees (or radians if
        /// `Engine::useDegrees` is `false`).
        void setOuterConeAngle(float outer);
        /// Define the shape of a `SPOT` light. The angle is specified in degrees (or radians if
        /// `Engine::useDegrees` is `false`).
        float getOuterConeAngle() const;

        void setSpotMask(const std::string& texture);
        void setSpotMask(const std::string& id, TextureData data);
        void clearSpotMask();
        /// An optional image projected by a `SPOT` light. It replaces the default circular cone
        /// attenuation, allowing shapes such as windows, logos, arrows, and soft-edged patterns without a
        /// separate spot-shape setting. The `spotMask` property only reads the current mask in either
        /// language; `setSpotMask` and `clearSpotMask` are the write path, Lua included.
        Texture getSpotMask() const;

        /// Enables shadow map generation for this light. Shadow casting also requires the caster mesh to
        /// have `castShadows` enabled and the receiver mesh to have `receiveShadows` enabled. See the Mesh
        /// documentation.
        void setShadows(bool shadows);
        /// Enables shadow map generation for this light. Shadow casting also requires the caster mesh to
        /// have `castShadows` enabled and the receiver mesh to have `receiveShadows` enabled. See the Mesh
        /// documentation.
        bool isShadows() const;

        /// The shadow-map depth bias added to prevent self-shadowing artefacts (shadow acne). Increase this
        /// value if you see acne on surfaces; decrease it if you see shadows detaching from geometry
        /// (Peter-panning). A good starting value is `0.005`.
        void setBias(float bias);
        /// The shadow-map depth bias added to prevent self-shadowing artefacts (shadow acne). Increase this
        /// value if you see acne on surfaces; decrease it if you see shadows detaching from geometry
        /// (Peter-panning). A good starting value is `0.005`.
        float getBias() const;

        /// The resolution of the shadow map texture in pixels (e.g. `512`, `1024`, `2048`). Higher values
        /// produce sharper shadows at the cost of GPU memory and fillrate. Must be a power of two.
        void setShadowMapSize(unsigned int size);
        /// The resolution of the shadow map texture in pixels (e.g. `512`, `1024`, `2048`). Higher values
        /// produce sharper shadows at the cost of GPU memory and fillrate. Must be a power of two.
        unsigned int getShadowMapSize() const;

        void setShadowCameraNearFar(float nearValue, float farValue);
        /// The near and far clip planes of the shadow-map camera. Tighten these around the scene geometry
        /// to maximise shadow-map precision. `setShadowCameraNearFar()` sets both at once.
        void setCameraNear(float nearValue);
        /// The near and far clip planes of the shadow-map camera. Tighten these around the scene geometry
        /// to maximise shadow-map precision. `setShadowCameraNearFar()` sets both at once.
        float getCameraNear() const;
        /// The near and far clip planes of the shadow-map camera. Tighten these around the scene geometry
        /// to maximise shadow-map precision. `setShadowCameraNearFar()` sets both at once.
        void setCameraFar(float farValue);
        /// The near and far clip planes of the shadow-map camera. Tighten these around the scene geometry
        /// to maximise shadow-map precision. `setShadowCameraNearFar()` sets both at once.
        float getCameraFar() const;

        /// When `true`, the engine automatically fits the shadow-map camera frustum around the visible
        /// scene each frame, optimising shadow quality. Disable this if you need manual control over
        /// cameraNear / cameraFar.
        void setAutomaticShadowCamera(bool automatic);
        /// When `true`, the engine automatically fits the shadow-map camera frustum around the visible
        /// scene each frame, optimising shadow quality. Disable this if you need manual control over
        /// cameraNear / cameraFar.
        bool isAutomaticShadowCamera() const;

        /// Number of cascades for Cascaded Shadow Maps (CSM). Only relevant for `DIRECTIONAL` lights. More
        /// cascades distribute shadow-map resolution more evenly across the view frustum, reducing the
        /// "blurry distant shadows" artefact at the cost of additional render passes. Typical values are
        /// `1` (off) to `4`.
        void setNumCascades(unsigned int numCascades);
        /// Number of cascades for Cascaded Shadow Maps (CSM). Only relevant for `DIRECTIONAL` lights. More
        /// cascades distribute shadow-map resolution more evenly across the view frustum, reducing the
        /// "blurry distant shadows" artefact at the cost of additional render passes. Typical values are
        /// `1` (off) to `4`.
        float getNumCascades() const;

        /// Fades each cascade into the next over a short band past its split, which hides the line where
        /// the shadow resolution changes. Only relevant for `DIRECTIONAL` lights with more than one
        /// cascade. It is off by default because the band samples two cascades and the finer one draws more
        /// casters.
        void setCascadeBlend(bool cascadeBlend);
        /// Fades each cascade into the next over a short band past its split, which hides the line where
        /// the shadow resolution changes. Only relevant for `DIRECTIONAL` lights with more than one
        /// cascade. It is off by default because the band samples two cascades and the finer one draws more
        /// casters.
        bool isCascadeBlend() const;
    };
}

#endif //LIGHT_H
