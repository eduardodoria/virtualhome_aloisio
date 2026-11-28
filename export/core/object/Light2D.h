// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef LIGHT2D_H
#define LIGHT2D_H

#include "Object.h"

namespace doriax{

    /// A point light for 2D scenes. Unlike Light, which drives the 3D PBR pipeline, a `Light2D` lives
    /// in the scene's XY plane and uses a simple radius falloff designed for the classic 2D look. Light
    /// from every `Light2D` is added on top of the scene's 2D ambient light (see Scene —
    /// setAmbientLight2D); dim the ambient to make lights visible.
    /// https://docs.doriax.org/reference/classes/light2d/
    class DORIAX_API Light2D: public Object{
    public:
        Light2D(Scene* scene);
        Light2D(Scene* scene, Entity entity);
        virtual ~Light2D();

        /// The RGB color of the emitted light, in sRGB. Each channel ranges from `0.0` to `1.0`. It is
        /// stored linear internally, so the value read back is the sRGB form of the stored one.
        void setColor(Vector3 color);
        /// The RGB color of the emitted light, in sRGB. Each channel ranges from `0.0` to `1.0`. It is
        /// stored linear internally, so the value read back is the sRGB form of the stored one.
        void setColor(const float r, const float g, const float b);
        /// The RGB color of the emitted light, in sRGB. Each channel ranges from `0.0` to `1.0`. It is
        /// stored linear internally, so the value read back is the sRGB form of the stored one.
        Vector3 getColor() const;

        /// A multiplier applied to the light's color. `1.0` is the default. Higher values create a brighter
        /// light without altering the hue.
        void setIntensity(float intensity);
        /// A multiplier applied to the light's color. `1.0` is the default. Higher values create a brighter
        /// light without altering the hue.
        float getIntensity() const;

        /// The radius of the light in world units. Nothing beyond this distance receives any light. In the
        /// editor, the range is drawn as a circle around the selected light.
        void setRange(float range);
        /// The radius of the light in world units. Nothing beyond this distance receives any light. In the
        /// editor, the range is drawn as a circle around the selected light.
        float getRange() const;

        /// The attenuation exponent. Brightness fades as `pow(1 - distance/range, falloff)`: `1.0` is a
        /// linear fade, higher values concentrate the light near its center, values below `1.0` push light
        /// towards the edge of the range.
        void setFalloff(float falloff);
        /// The attenuation exponent. Brightness fades as `pow(1 - distance/range, falloff)`: `1.0` is a
        /// linear fade, higher values concentrate the light near its center, values below `1.0` push light
        /// towards the edge of the range.
        float getFalloff() const;

        /// A virtual Z height of the light above the 2D plane. With a height greater than zero, the light
        /// has a direction relative to each surface point, so normal maps on sprites produce relief shading
        /// that shifts as the light moves. With `0.0` (default) the light is purely radial and normals are
        /// ignored.
        void setHeight(float height);
        /// A virtual Z height of the light above the 2D plane. With a height greater than zero, the light
        /// has a direction relative to each surface point, so normal maps on sprites produce relief shading
        /// that shifts as the light moves. With `0.0` (default) the light is purely radial and normals are
        /// ignored.
        float getHeight() const;

        /// Enables shadow casting for this light. Shadows are produced by Occluder2D components in the
        /// scene; the receiver mesh must have `receiveShadows` enabled. Each light's shadow darkens only
        /// that light's contribution — the scene's ambient light is never shadowed.
        void setShadows(bool shadows);
        /// Enables shadow casting for this light. Shadows are produced by Occluder2D components in the
        /// scene; the receiver mesh must have `receiveShadows` enabled. Each light's shadow darkens only
        /// that light's contribution — the scene's ambient light is never shadowed.
        bool isShadows() const;

        /// Depth bias for the shadow comparison, in normalized units of the light's range. Increase it if
        /// surfaces right at an occluder edge show shadow acne; decrease it if shadows detach from their
        /// occluders.
        void setShadowBias(float shadowBias);
        /// Depth bias for the shadow comparison, in normalized units of the light's range. Increase it if
        /// surfaces right at an occluder edge show shadow acne; decrease it if shadows detach from their
        /// occluders.
        float getShadowBias() const;

        /// The penumbra half-width, in shadow-map texels. `0.0` gives hard edges; values around `2.0`–`4.0`
        /// give a soft natural edge. If a wide penumbra shows banding, raise the scene-wide filter quality
        /// — see Scene — shadow2DQuality.
        void setShadowSoftness(float shadowSoftness);
        /// The penumbra half-width, in shadow-map texels. `0.0` gives hard edges; values around `2.0`–`4.0`
        /// give a soft natural edge. If a wide penumbra shows banding, raise the scene-wide filter quality
        /// — see Scene — shadow2DQuality.
        float getShadowSoftness() const;

        /// The width in pixels of this light's 1D polar shadow map. Higher values give more angular
        /// precision for distant or thin occluders. The shadow atlas is sized by the largest
        /// `mapResolution` among the shadow-casting lights.
        void setMapResolution(unsigned int mapResolution);
        /// The width in pixels of this light's 1D polar shadow map. Higher values give more angular
        /// precision for distant or thin occluders. The shadow atlas is sized by the largest
        /// `mapResolution` among the shadow-casting lights.
        unsigned int getMapResolution() const;
    };

}

#endif //LIGHT2D_H
