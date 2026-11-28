// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef POINTS_H
#define POINTS_H

#include "Object.h"
#include "buffer/ExternalBuffer.h"

namespace doriax{

    /// Renders a collection of 3D billboard points (sprites). Each point is a camera-facing quad with
    /// an individual position, colour, size, rotation, and optional texture atlas frame. Useful for
    /// particle-like effects, star fields, or any situation where a large number of individually
    /// controlled sprites is needed.
    /// https://docs.doriax.org/reference/classes/points/
    class DORIAX_API Points: public Object{
    public:
        Points(Scene* scene);
        Points(Scene* scene, Entity entity);
        virtual ~Points();

        /// Explicitly initialises the GPU buffer. This method is C++ only and is normally optional because
        /// the render system initialises points automatically.
        bool load();

        /// Pre-allocates GPU buffer space for this many points.
        void setMaxPoints(unsigned int maxPoints);
        /// Pre-allocates GPU buffer space for this many points.
        unsigned int getMaxPoints() const;

        /// Several overloads:
        void addPoint(PointData point);
        /// Several overloads:
        void addPoint(Vector3 position);
        /// Several overloads:
        void addPoint(float x, float y, float z);
        /// Several overloads:
        void addPoint(Vector3 position, Vector4 color);
        /// Several overloads:
        void addPoint(Vector3 position, Vector4 color, float size);
        /// Several overloads:
        void addPoint(Vector3 position, Vector4 color, float size, float rotation);
        /// Several overloads:
        void addPoint(Vector3 position, Vector4 color, float size, float rotation, Rect textureRect);

        /// Returns a reference to the `PointData` at `index`. Modify in-place then call `updatePoints()`.
        PointData& getPoint(size_t index);

        /// Overloads mirror `addPoint()`. Replaces data at `index`.
        void updatePoint(size_t index, PointData point);
        /// Overloads mirror `addPoint()`. Replaces data at `index`.
        void updatePoint(size_t index, Vector3 position);
        /// Overloads mirror `addPoint()`. Replaces data at `index`.
        void updatePoint(size_t index, float x, float y, float z);
        /// Overloads mirror `addPoint()`. Replaces data at `index`.
        void updatePoint(size_t index, Vector3 position, Vector4 color);
        /// Overloads mirror `addPoint()`. Replaces data at `index`.
        void updatePoint(size_t index, Vector3 position, Vector4 color, float size);
        /// Overloads mirror `addPoint()`. Replaces data at `index`.
        void updatePoint(size_t index, Vector3 position, Vector4 color, float size, float rotation);
        /// Overloads mirror `addPoint()`. Replaces data at `index`.
        void updatePoint(size_t index, Vector3 position, Vector4 color, float size, float rotation, Rect textureRect);

        /// Removes the point at `index`.
        void removePoint(size_t index);

        /// Show or hide individual points without removing them from the buffer.
        bool isPointVisible(size_t index);
        /// Show or hide individual points without removing them from the buffer.
        void setPointVisible(size_t index, bool visible) const;

        /// Uploads changes to the GPU. Must be called after any modification.
        void updatePoints();
        /// Returns the current number of points.
        size_t getNumPoints();

        /// Removes all points.
        void clearPoints();

        /// Defines a named atlas frame for use with the `textureRect` field of PointData. This enables
        /// different points to show different sub-regions of the same texture atlas.
        void addSpriteFrame(int id, const std::string& name, Rect rect);
        /// Defines a named atlas frame for use with the `textureRect` field of PointData. This enables
        /// different points to show different sub-regions of the same texture atlas.
        void addSpriteFrame(const std::string& name, float x, float y, float width, float height);
        /// Defines a named atlas frame for use with the `textureRect` field of PointData. This enables
        /// different points to show different sub-regions of the same texture atlas.
        void addSpriteFrame(float x, float y, float width, float height);
        /// Defines a named atlas frame for use with the `textureRect` field of PointData. This enables
        /// different points to show different sub-regions of the same texture atlas.
        void addSpriteFrame(Rect rect);
        void removeSpriteFrame(int id);
        void removeSpriteFrame(const std::string& name);

        /// Sets the texture used for all points. When using a texture atlas, call addSpriteFrame to define
        /// the atlas regions.
        void setTexture(const std::string& path);
        /// Sets the texture used for all points. When using a texture atlas, call addSpriteFrame to define
        /// the atlas regions.
        void setTexture(const std::string& id, TextureData data);
        /// Sets the texture used for all points. When using a texture atlas, call addSpriteFrame to define
        /// the atlas regions.
        void setTexture(Framebuffer* framebuffer);

        /// Controls transparency rendering for this points object. See Mesh for details.
        void setTransparent(bool transparent);
        /// Controls transparency rendering for this points object. See Mesh for details.
        bool isTransparent() const;

        /// Controls transparency rendering for this points object. See Mesh for details.
        void setAutoTransparency(bool autoTransparency);
        /// Controls transparency rendering for this points object. See Mesh for details.
        bool isAutoTransparency() const;

        // .glsl file with the shader hooks
        /// Project-relative path of the `points` shader file (`.glsl`) or shader graph (`.shader`) the
        /// points draw with, such as `"shaders/sparks.glsl"`. Empty (default) uses the scene's
        /// defaultPointsShader, or the engine built-in. Changing it reloads the component, and a shader
        /// that fails to build draws as the built-in one. See Custom Shaders.
        void setShader(const std::string& path);
        /// Project-relative path of the `points` shader file (`.glsl`) or shader graph (`.shader`) the
        /// points draw with, such as `"shaders/sparks.glsl"`. Empty (default) uses the scene's
        /// defaultPointsShader, or the engine built-in. Changing it reloads the component, and a shader
        /// that fails to build draws as the built-in one. See Custom Shaders.
        std::string getShader() const;

        /// Values of the parameters the shader declares with `#pragma param`, by name. Setting a value only
        /// rewrites the uploaded block, so it can run every frame; a parameter with no value reads the
        /// scene's value under a scene default shader, else its declared default. Same semantics as
        /// Mesh.setShaderUniform; see Custom Shaders — Shader parameters.
        void setShaderUniform(const std::string& name, const Vector4& value);
        /// Values of the parameters the shader declares with `#pragma param`, by name. Setting a value only
        /// rewrites the uploaded block, so it can run every frame; a parameter with no value reads the
        /// scene's value under a scene default shader, else its declared default. Same semantics as
        /// Mesh.setShaderUniform; see Custom Shaders — Shader parameters.
        void setShaderUniform(const std::string& name, const Vector3& value);
        /// Values of the parameters the shader declares with `#pragma param`, by name. Setting a value only
        /// rewrites the uploaded block, so it can run every frame; a parameter with no value reads the
        /// scene's value under a scene default shader, else its declared default. Same semantics as
        /// Mesh.setShaderUniform; see Custom Shaders — Shader parameters.
        void setShaderUniform(const std::string& name, const Vector2& value);
        /// Values of the parameters the shader declares with `#pragma param`, by name. Setting a value only
        /// rewrites the uploaded block, so it can run every frame; a parameter with no value reads the
        /// scene's value under a scene default shader, else its declared default. Same semantics as
        /// Mesh.setShaderUniform; see Custom Shaders — Shader parameters.
        void setShaderUniform(const std::string& name, float value);
        Vector4 getShaderUniform(const std::string& name) const;
        bool removeShaderUniform(const std::string& name);

        /// Sets a texture parameter the shader declares with `#pragma param texture2D` or `textureCube`, by
        /// name (see Textures). An empty Texture draws the declared default. The texture is bound again
        /// without reloading the component. `getShaderTexture` returns the texture set, empty when none.
        void setShaderTexture(const std::string& name, const Texture& texture);
        Texture getShaderTexture(const std::string& name) const;
    };
}

#endif //POINTS_H
