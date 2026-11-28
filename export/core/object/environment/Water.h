// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef WATER_H
#define WATER_H

#include "object/Object.h"
#include "component/WaterComponent.h"

namespace doriax{

    /// A water surface: a flat grid at the entity's height, displaced by Gerstner waves and shaded with
    /// scrolling ripples, sky or planar reflections, refraction of the scene behind it, shore and crest
    /// foam, and a fade seen from below the surface. Constructing a `Water` attaches a `WaterComponent`
    /// to the entity. Water has its own render path, so it is not a Mesh and needs no material,
    /// texture, or camera wiring.
    /// https://docs.doriax.org/reference/classes/water/
    class DORIAX_API Water: public Object{

    public:
        Water(Scene* scene);
        Water(Scene* scene, Entity entity);
        virtual ~Water();

        /// Builds the grid and loads the shaders now instead of on the next frame. Not needed in normal
        /// use: the render system loads a water the first time it updates.
        bool load();

        /// `size` is the width (X) and depth (Z) of the surface, centered on the entity and scaled by its
        /// transform. `subdivisions` is the number of grid cells along each side, capped at `512`. Short
        /// waves need more cells to keep their shape; the grid has `(subdivisions + 1)²` vertices, so raise
        /// it only as far as the waves need. Changing either rebuilds the grid.
        void setSize(Vector2 size);
        /// `size` is the width (X) and depth (Z) of the surface, centered on the entity and scaled by its
        /// transform. `subdivisions` is the number of grid cells along each side, capped at `512`. Short
        /// waves need more cells to keep their shape; the grid has `(subdivisions + 1)²` vertices, so raise
        /// it only as far as the waves need. Changing either rebuilds the grid.
        void setSize(const float width, const float depth);
        /// `size` is the width (X) and depth (Z) of the surface, centered on the entity and scaled by its
        /// transform. `subdivisions` is the number of grid cells along each side, capped at `512`. Short
        /// waves need more cells to keep their shape; the grid has `(subdivisions + 1)²` vertices, so raise
        /// it only as far as the waves need. Changing either rebuilds the grid.
        Vector2 getSize() const;

        /// `size` is the width (X) and depth (Z) of the surface, centered on the entity and scaled by its
        /// transform. `subdivisions` is the number of grid cells along each side, capped at `512`. Short
        /// waves need more cells to keep their shape; the grid has `(subdivisions + 1)²` vertices, so raise
        /// it only as far as the waves need. Changing either rebuilds the grid.
        void setSubdivisions(unsigned int subdivisions);
        /// `size` is the width (X) and depth (Z) of the surface, centered on the entity and scaled by its
        /// transform. `subdivisions` is the number of grid cells along each side, capped at `512`. Short
        /// waves need more cells to keep their shape; the grid has `(subdivisions + 1)²` vertices, so raise
        /// it only as far as the waves need. Changing either rebuilds the grid.
        unsigned int getSubdivisions() const;

        /// The water colour, in sRGB (stored linear, so the value read back is the sRGB form of the stored
        /// one). Shallow water takes `shallowColor` and turns to `deepColor` as it deepens; `depthFade` is
        /// the depth in world units where the deep colour takes over. Shallower water is lighter and
        /// clearer.
        void setShallowColor(Vector3 color);
        /// The water colour, in sRGB (stored linear, so the value read back is the sRGB form of the stored
        /// one). Shallow water takes `shallowColor` and turns to `deepColor` as it deepens; `depthFade` is
        /// the depth in world units where the deep colour takes over. Shallower water is lighter and
        /// clearer.
        void setShallowColor(const float r, const float g, const float b);
        /// The water colour, in sRGB (stored linear, so the value read back is the sRGB form of the stored
        /// one). Shallow water takes `shallowColor` and turns to `deepColor` as it deepens; `depthFade` is
        /// the depth in world units where the deep colour takes over. Shallower water is lighter and
        /// clearer.
        Vector3 getShallowColor() const;

        /// The water colour, in sRGB (stored linear, so the value read back is the sRGB form of the stored
        /// one). Shallow water takes `shallowColor` and turns to `deepColor` as it deepens; `depthFade` is
        /// the depth in world units where the deep colour takes over. Shallower water is lighter and
        /// clearer.
        void setDeepColor(Vector3 color);
        /// The water colour, in sRGB (stored linear, so the value read back is the sRGB form of the stored
        /// one). Shallow water takes `shallowColor` and turns to `deepColor` as it deepens; `depthFade` is
        /// the depth in world units where the deep colour takes over. Shallower water is lighter and
        /// clearer.
        void setDeepColor(const float r, const float g, const float b);
        /// The water colour, in sRGB (stored linear, so the value read back is the sRGB form of the stored
        /// one). Shallow water takes `shallowColor` and turns to `deepColor` as it deepens; `depthFade` is
        /// the depth in world units where the deep colour takes over. Shallower water is lighter and
        /// clearer.
        Vector3 getDeepColor() const;

        /// The water colour, in sRGB (stored linear, so the value read back is the sRGB form of the stored
        /// one). Shallow water takes `shallowColor` and turns to `deepColor` as it deepens; `depthFade` is
        /// the depth in world units where the deep colour takes over. Shallower water is lighter and
        /// clearer.
        void setDepthFade(float depthFade);
        /// The water colour, in sRGB (stored linear, so the value read back is the sRGB form of the stored
        /// one). Shallow water takes `shallowColor` and turns to `deepColor` as it deepens; `depthFade` is
        /// the depth in world units where the deep colour takes over. Shallower water is lighter and
        /// clearer.
        float getDepthFade() const;

        void setWaveHeight(float waveHeight);
        float getWaveHeight() const;

        void setWaveLength(float waveLength);
        float getWaveLength() const;

        void setWaveSpeed(float waveSpeed);
        float getWaveSpeed() const;

        void setWaveDirection(float waveDirection);
        float getWaveDirection() const;

        void setWaveSteepness(float waveSteepness);
        float getWaveSteepness() const;

        // an empty path restores the built-in ripples
        void setNormalTexture(const std::string& path);

        void setNormalScale(float normalScale);
        float getNormalScale() const;

        void setNormalStrength(float normalStrength);
        float getNormalStrength() const;

        void setRippleSpeed(float rippleSpeed);
        float getRippleSpeed() const;

        /// `reflectivity` scales the reflection (sky, or the scene with planarReflection),
        /// `specularIntensity` scales the sun glints, and `roughness` (`0`–`1`) spreads the highlight: low
        /// values give sharp glints.
        void setReflectivity(float reflectivity);
        /// `reflectivity` scales the reflection (sky, or the scene with planarReflection),
        /// `specularIntensity` scales the sun glints, and `roughness` (`0`–`1`) spreads the highlight: low
        /// values give sharp glints.
        float getReflectivity() const;

        /// `reflectivity` scales the reflection (sky, or the scene with planarReflection),
        /// `specularIntensity` scales the sun glints, and `roughness` (`0`–`1`) spreads the highlight: low
        /// values give sharp glints.
        void setSpecularIntensity(float specularIntensity);
        /// `reflectivity` scales the reflection (sky, or the scene with planarReflection),
        /// `specularIntensity` scales the sun glints, and `roughness` (`0`–`1`) spreads the highlight: low
        /// values give sharp glints.
        float getSpecularIntensity() const;

        /// `reflectivity` scales the reflection (sky, or the scene with planarReflection),
        /// `specularIntensity` scales the sun glints, and `roughness` (`0`–`1`) spreads the highlight: low
        /// values give sharp glints.
        void setRoughness(float roughness);
        /// `reflectivity` scales the reflection (sky, or the scene with planarReflection),
        /// `specularIntensity` scales the sun glints, and `roughness` (`0`–`1`) spreads the highlight: low
        /// values give sharp glints.
        float getRoughness() const;

        /// `foamColor` is in sRGB. `shoreFoam` is the water depth the shore foam covers (needs
        /// depthEffects); `crestFoam` (`0`–`1`) is how much of the surface breaks into whitecaps, `0` for
        /// none. See Rendering Pipeline — Foam for how the foam is drawn.
        void setFoamColor(Vector3 color);
        /// `foamColor` is in sRGB. `shoreFoam` is the water depth the shore foam covers (needs
        /// depthEffects); `crestFoam` (`0`–`1`) is how much of the surface breaks into whitecaps, `0` for
        /// none. See Rendering Pipeline — Foam for how the foam is drawn.
        void setFoamColor(const float r, const float g, const float b);
        /// `foamColor` is in sRGB. `shoreFoam` is the water depth the shore foam covers (needs
        /// depthEffects); `crestFoam` (`0`–`1`) is how much of the surface breaks into whitecaps, `0` for
        /// none. See Rendering Pipeline — Foam for how the foam is drawn.
        Vector3 getFoamColor() const;

        /// `foamColor` is in sRGB. `shoreFoam` is the water depth the shore foam covers (needs
        /// depthEffects); `crestFoam` (`0`–`1`) is how much of the surface breaks into whitecaps, `0` for
        /// none. See Rendering Pipeline — Foam for how the foam is drawn.
        void setShoreFoam(float shoreFoam);
        /// `foamColor` is in sRGB. `shoreFoam` is the water depth the shore foam covers (needs
        /// depthEffects); `crestFoam` (`0`–`1`) is how much of the surface breaks into whitecaps, `0` for
        /// none. See Rendering Pipeline — Foam for how the foam is drawn.
        float getShoreFoam() const;

        /// `foamColor` is in sRGB. `shoreFoam` is the water depth the shore foam covers (needs
        /// depthEffects); `crestFoam` (`0`–`1`) is how much of the surface breaks into whitecaps, `0` for
        /// none. See Rendering Pipeline — Foam for how the foam is drawn.
        void setCrestFoam(float crestFoam);
        /// `foamColor` is in sRGB. `shoreFoam` is the water depth the shore foam covers (needs
        /// depthEffects); `crestFoam` (`0`–`1`) is how much of the surface breaks into whitecaps, `0` for
        /// none. See Rendering Pipeline — Foam for how the foam is drawn.
        float getCrestFoam() const;

        /// Shadows of the scene lights darken the sun glints and the light under the surface. Takes effect
        /// only when the scene has a shadow-casting light. Deep, clear water shows shadows only faintly,
        /// because most of its colour is reflected sky.
        void setReceiveShadows(bool receiveShadows);
        /// Shadows of the scene lights darken the sun glints and the light under the surface. Takes effect
        /// only when the scene has a shadow-casting light. Deep, clear water shows shadows only faintly,
        /// because most of its colour is reflected sky.
        bool isReceiveShadows() const;

        /// Uses the scene depth for shore foam, soft edges where the water meets geometry, and the shallow-
        /// to-deep tint. The depth comes from SSR or GTAO when the scene already has one of them on;
        /// otherwise the engine adds a depth pre-pass for the water. Only the main camera has the scene
        /// depth.
        void setDepthEffects(bool depthEffects);
        /// Uses the scene depth for shore foam, soft edges where the water meets geometry, and the shallow-
        /// to-deep tint. The depth comes from SSR or GTAO when the scene already has one of them on;
        /// otherwise the engine adds a depth pre-pass for the water. Only the main camera has the scene
        /// depth.
        bool isDepthEffects() const;

        /// Reflects the scene, not only the sky, like a Mirror: the scene is drawn a second time, at half
        /// resolution, from a camera reflected across the water plane. `reflectionDistortion` is how much
        /// the ripples bend the reflection.
        void setPlanarReflection(bool planarReflection);
        /// Reflects the scene, not only the sky, like a Mirror: the scene is drawn a second time, at half
        /// resolution, from a camera reflected across the water plane. `reflectionDistortion` is how much
        /// the ripples bend the reflection.
        bool isPlanarReflection() const;

        /// Reflects the scene, not only the sky, like a Mirror: the scene is drawn a second time, at half
        /// resolution, from a camera reflected across the water plane. `reflectionDistortion` is how much
        /// the ripples bend the reflection.
        void setReflectionDistortion(float reflectionDistortion);
        /// Reflects the scene, not only the sky, like a Mirror: the scene is drawn a second time, at half
        /// resolution, from a camera reflected across the water plane. `reflectionDistortion` is how much
        /// the ripples bend the reflection.
        float getReflectionDistortion() const;

        /// Shows the scene behind the water, bent by the ripples and tinted by the water it crosses (see
        /// shallowColor). The engine copies the scene once per frame for it. `refractionDistortion` is how
        /// much the ripples bend what is seen through.
        void setRefraction(bool refraction);
        /// Shows the scene behind the water, bent by the ripples and tinted by the water it crosses (see
        /// shallowColor). The engine copies the scene once per frame for it. `refractionDistortion` is how
        /// much the ripples bend what is seen through.
        bool isRefraction() const;

        /// Shows the scene behind the water, bent by the ripples and tinted by the water it crosses (see
        /// shallowColor). The engine copies the scene once per frame for it. `refractionDistortion` is how
        /// much the ripples bend what is seen through.
        void setRefractionDistortion(float refractionDistortion);
        /// Shows the scene behind the water, bent by the ripples and tinted by the water it crosses (see
        /// shallowColor). The engine copies the scene once per frame for it. `refractionDistortion` is how
        /// much the ripples bend what is seen through.
        float getRefractionDistortion() const;

        // needs refraction and depth effects
        /// Brightness of the sunlight patterns on the floor seen through the water; `0` turns them off.
        /// `causticsScale` is the world size of one cell of the pattern. They need refraction and
        /// depthEffects, are brightest in shallow water, and scale with the directional lights reaching the
        /// surface.
        void setCaustics(float caustics);
        /// Brightness of the sunlight patterns on the floor seen through the water; `0` turns them off.
        /// `causticsScale` is the world size of one cell of the pattern. They need refraction and
        /// depthEffects, are brightest in shallow water, and scale with the directional lights reaching the
        /// surface.
        float getCaustics() const;

        /// Brightness of the sunlight patterns on the floor seen through the water; `0` turns them off.
        /// `causticsScale` is the world size of one cell of the pattern. They need refraction and
        /// depthEffects, are brightest in shallow water, and scale with the directional lights reaching the
        /// surface.
        void setCausticsScale(float causticsScale);
        /// Brightness of the sunlight patterns on the floor seen through the water; `0` turns them off.
        /// `causticsScale` is the world size of one cell of the pattern. They need refraction and
        /// depthEffects, are brightest in shallow water, and scale with the directional lights reaching the
        /// surface.
        float getCausticsScale() const;

        /// When the main camera goes below the surface, inside the water's area, the scene fades into the
        /// water with distance, using the same colours and depth fade, unless the camera is in a
        /// WaterExclusion. With depthEffects off the fade is even, as if everything were `depthFade` away.
        void setUnderwater(bool underwater);
        /// When the main camera goes below the surface, inside the water's area, the scene fades into the
        /// water with distance, using the same colours and depth fade, unless the camera is in a
        /// WaterExclusion. With depthEffects off the fade is even, as if everything were `depthFade` away.
        bool isUnderwater() const;

        /// `buoyancy` lets the water float the dynamic bodies whose Body3D buoyancy is above `0`; turn it
        /// off for water that is only for show. `buoyancyDepth` gives the water a bottom: a body whose
        /// centre of mass goes deeper than that below the surface no longer floats in it. `0` has no
        /// bottom.
        void setBuoyancy(bool buoyancy);
        /// `buoyancy` lets the water float the dynamic bodies whose Body3D buoyancy is above `0`; turn it
        /// off for water that is only for show. `buoyancyDepth` gives the water a bottom: a body whose
        /// centre of mass goes deeper than that below the surface no longer floats in it. `0` has no
        /// bottom.
        bool isBuoyancy() const;

        /// `buoyancy` lets the water float the dynamic bodies whose Body3D buoyancy is above `0`; turn it
        /// off for water that is only for show. `buoyancyDepth` gives the water a bottom: a body whose
        /// centre of mass goes deeper than that below the surface no longer floats in it. `0` has no
        /// bottom.
        void setBuoyancyDepth(float buoyancyDepth);
        /// `buoyancy` lets the water float the dynamic bodies whose Body3D buoyancy is above `0`; turn it
        /// off for water that is only for show. `buoyancyDepth` gives the water a bottom: a body whose
        /// centre of mass goes deeper than that below the surface no longer floats in it. `0` has no
        /// bottom.
        float getBuoyancyDepth() const;

        // world size of the wake map around the camera
        /// The wakes of the Water Exclusions moving across the water are kept in a square around what the
        /// main camera looks at, `wakeArea` world units on a side, in 256 × 256 texels: the default 64
        /// resolves a quarter of a unit, enough for the foam along a small boat. A larger area reaches
        /// farther with coarser foam. The square moves with the camera without moving what it holds; a wake
        /// that leaves it is dropped. `wakeFade` is the seconds a wake takes to fade, foam and waves alike.
        void setWakeArea(float wakeArea);
        /// The wakes of the Water Exclusions moving across the water are kept in a square around what the
        /// main camera looks at, `wakeArea` world units on a side, in 256 × 256 texels: the default 64
        /// resolves a quarter of a unit, enough for the foam along a small boat. A larger area reaches
        /// farther with coarser foam. The square moves with the camera without moving what it holds; a wake
        /// that leaves it is dropped. `wakeFade` is the seconds a wake takes to fade, foam and waves alike.
        float getWakeArea() const;

        /// The wakes of the Water Exclusions moving across the water are kept in a square around what the
        /// main camera looks at, `wakeArea` world units on a side, in 256 × 256 texels: the default 64
        /// resolves a quarter of a unit, enough for the foam along a small boat. A larger area reaches
        /// farther with coarser foam. The square moves with the camera without moving what it holds; a wake
        /// that leaves it is dropped. `wakeFade` is the seconds a wake takes to fade, foam and waves alike.
        void setWakeFade(float wakeFade);
        /// The wakes of the Water Exclusions moving across the water are kept in a square around what the
        /// main camera looks at, `wakeArea` world units on a side, in 256 × 256 texels: the default 64
        /// resolves a quarter of a unit, enough for the foam along a small boat. A larger area reaches
        /// farther with coarser foam. The square moves with the camera without moving what it holds; a wake
        /// that leaves it is dropped. `wakeFade` is the seconds a wake takes to fade, foam and waves alike.
        float getWakeFade() const;

        // shader hooks of the surface and the underwater fade
        /// Project-relative path of the `water` shader file (`.glsl`) or shader graph (`.shader`). One file
        /// fills both hooks of the water: `getColor` on the surface, and `getUnderwaterColor` on the fade
        /// of the underwater view. An empty path uses the scene's default water shader, then the built-in.
        /// Changing it reloads the water, and a shader that fails to build draws as the built-in one. The
        /// waves stay the engine's, so getHeight and buoyancy still match the surface. See Custom Shaders —
        /// Water shaders.
        void setShader(const std::string& path);
        /// Project-relative path of the `water` shader file (`.glsl`) or shader graph (`.shader`). One file
        /// fills both hooks of the water: `getColor` on the surface, and `getUnderwaterColor` on the fade
        /// of the underwater view. An empty path uses the scene's default water shader, then the built-in.
        /// Changing it reloads the water, and a shader that fails to build draws as the built-in one. The
        /// waves stay the engine's, so getHeight and buoyancy still match the surface. See Custom Shaders —
        /// Water shaders.
        std::string getShader() const;

        /// Values of the parameters the shader declares with `#pragma param`, by name. The surface and the
        /// underwater fade read the same values. Setting a value only rewrites the uploaded block, so it
        /// can run every frame. Same semantics as Mesh.setShaderUniform; see Custom Shaders — Shader
        /// parameters.
        void setShaderUniform(const std::string& name, const Vector4& value);
        /// Values of the parameters the shader declares with `#pragma param`, by name. The surface and the
        /// underwater fade read the same values. Setting a value only rewrites the uploaded block, so it
        /// can run every frame. Same semantics as Mesh.setShaderUniform; see Custom Shaders — Shader
        /// parameters.
        void setShaderUniform(const std::string& name, const Vector3& value);
        /// Values of the parameters the shader declares with `#pragma param`, by name. The surface and the
        /// underwater fade read the same values. Setting a value only rewrites the uploaded block, so it
        /// can run every frame. Same semantics as Mesh.setShaderUniform; see Custom Shaders — Shader
        /// parameters.
        void setShaderUniform(const std::string& name, const Vector2& value);
        /// Values of the parameters the shader declares with `#pragma param`, by name. The surface and the
        /// underwater fade read the same values. Setting a value only rewrites the uploaded block, so it
        /// can run every frame. Same semantics as Mesh.setShaderUniform; see Custom Shaders — Shader
        /// parameters.
        void setShaderUniform(const std::string& name, float value);
        Vector4 getShaderUniform(const std::string& name) const;
        bool removeShaderUniform(const std::string& name);

        /// Sets a texture parameter the shader declares with `#pragma param texture2D` or `textureCube`, by
        /// name (see Textures); the surface and the underwater fade both bind it. An empty Texture draws
        /// the declared default. Changing it reloads the water. `getShaderTexture` returns the texture set,
        /// empty when none.
        void setShaderTexture(const std::string& name, const Texture& texture);
        Texture getShaderTexture(const std::string& name) const;

        // surface at the world point (x, z), waves included
        /// The world height and the unit normal of the surface over the world point `(x, z)`, waves
        /// included. The result matches the surface the next frame draws, so calling it in `onUpdate` keeps
        /// a buoy, a boat without physics, or a camera on the waves:
        float getHeight(float x, float z) const;
        /// The world height and the unit normal of the surface over the world point `(x, z)`, waves
        /// included. The result matches the surface the next frame draws, so calling it in `onUpdate` keeps
        /// a buoy, a boat without physics, or a camera on the waves:
        Vector3 getNormal(float x, float z) const;
    };
}

#endif //WATER_H
