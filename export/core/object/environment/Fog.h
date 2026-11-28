// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef FOG_H
#define FOG_H

#include "object/EntityHandle.h"
#include "component/FogComponent.h"

namespace doriax{

    /// Applies atmospheric fog to a scene. Fog blends the scene's rendered colour towards a fog colour
    /// based on the depth of each fragment from the camera, simulating haze, mist, or distance-based
    /// visibility falloff.
    /// https://docs.doriax.org/reference/classes/fog/
    class DORIAX_API Fog: public EntityHandle {

    public:
        Fog(Scene* scene);
        Fog(Scene* scene, Entity entity);
        virtual ~Fog();

        /// The fog calculation model.
        FogType getType() const;
        /// The fog colour in linear space. Match this to your sky colour for a natural-looking effect, or
        /// let skyBlend take the sky's own.
        Vector3 getColor() const;
        /// The density coefficient for `EXPONENTIAL` and `EXPONENTIALSQUARED` modes. Larger values produce
        /// thicker fog.
        float getDensity() const;
        /// The near and far clip distances for `LINEAR` fog. Objects closer than `linearStart` are
        /// unaffected; objects beyond `linearEnd` are fully in the fog colour.
        float getLinearStart() const;
        /// The near and far clip distances for `LINEAR` fog. Objects closer than `linearStart` are
        /// unaffected; objects beyond `linearEnd` are fully in the fog colour.
        float getLinearEnd() const;
        /// How much the fog takes the color of the sky behind each point, from 0 (the fog color only) to 1
        /// (the sky's only). Far things then fade into the sky behind them: blue at noon, gold toward a low
        /// sun. It reads the sky's lighting maps, so it needs a Sky with a cube map or a shader file;
        /// without one the fog keeps its color.
        float getSkyBlend() const;

        /// The fog calculation model.
        void setType(FogType type);
        /// The fog colour in linear space. Match this to your sky colour for a natural-looking effect, or
        /// let skyBlend take the sky's own.
        void setColor(Vector3 color);
        /// The fog colour in linear space. Match this to your sky colour for a natural-looking effect, or
        /// let skyBlend take the sky's own.
        void setColor(float red, float green, float blue);
        /// The density coefficient for `EXPONENTIAL` and `EXPONENTIALSQUARED` modes. Larger values produce
        /// thicker fog.
        void setDensity(float density);
        /// The near and far clip distances for `LINEAR` fog. Objects closer than `linearStart` are
        /// unaffected; objects beyond `linearEnd` are fully in the fog colour.
        void setLinearStart(float start);
        /// The near and far clip distances for `LINEAR` fog. Objects closer than `linearStart` are
        /// unaffected; objects beyond `linearEnd` are fully in the fog colour.
        void setLinearEnd(float end);
        void setLinearStartEnd(float start, float end);
        /// How much the fog takes the color of the sky behind each point, from 0 (the fog color only) to 1
        /// (the sky's only). Far things then fade into the sky behind them: blue at noon, gold toward a low
        /// sun. It reads the sky's lighting maps, so it needs a Sky with a cube map or a shader file;
        /// without one the fog keeps its color.
        void setSkyBlend(float skyBlend);
    };
}

#endif //FOG_H