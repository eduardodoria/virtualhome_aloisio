// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef LINES_H
#define LINES_H

#include "Object.h"

namespace doriax{

    /// Renders a collection of 3D line segments. Useful for debug overlays, grids, trajectory paths,
    /// and other wireframe visuals. Each line is defined by two endpoints and an optional per-endpoint
    /// colour for gradient lines.
    /// https://docs.doriax.org/reference/classes/lines/
    class DORIAX_API Lines: public Object{
    public:
        Lines(Scene* scene);
        Lines(Scene* scene, Entity entity);
        virtual ~Lines();

        /// Explicitly initialises the GPU buffer. This method is C++ only and is normally optional because
        /// the render system initialises lines automatically.
        bool load();

        /// Pre-allocates buffer space for this many lines. Resize before calling `load()` for best
        /// performance.
        void setMaxLines(unsigned int maxLines);
        /// Pre-allocates buffer space for this many lines. Resize before calling `load()` for best
        /// performance.
        unsigned int getMaxLines() const;

        /// Several overloads are available:
        void addLine(LineData line);
        /// Several overloads are available:
        void addLine(Vector3 pointA, Vector3 pointB);
        /// Several overloads are available:
        void addLine(Vector3 pointA, Vector3 pointB, Vector3 color);
        /// Several overloads are available:
        void addLine(Vector3 pointA, Vector3 pointB, Vector4 color);
        /// Several overloads are available:
        void addLine(Vector3 pointA, Vector3 pointB, Vector4 colorA, Vector4 colorB);

        /// Returns a reference to the LineData at the given index. Modify in-place then call
        /// `updateLines()`.
        LineData& getLine(size_t index);

        /// Overwrites an existing line's endpoints and/or colour. Multiple overloads mirror `addLine()`.
        /// Call `updateLines()` afterwards.
        void updateLine(size_t index, LineData line);
        /// Overwrites an existing line's endpoints and/or colour. Multiple overloads mirror `addLine()`.
        /// Call `updateLines()` afterwards.
        void updateLine(size_t index, Vector3 pointA, Vector3 pointB);
        /// Overwrites an existing line's endpoints and/or colour. Multiple overloads mirror `addLine()`.
        /// Call `updateLines()` afterwards.
        void updateLine(size_t index, Vector3 pointA, Vector3 pointB, Vector3 color);
        /// Overwrites an existing line's endpoints and/or colour. Multiple overloads mirror `addLine()`.
        /// Call `updateLines()` afterwards.
        void updateLine(size_t index, Vector3 pointA, Vector3 pointB, Vector4 color);
        /// Overwrites an existing line's endpoints and/or colour. Multiple overloads mirror `addLine()`.
        /// Call `updateLines()` afterwards.
        void updateLine(size_t index, Vector3 pointA, Vector3 pointB, Vector4 colorA, Vector4 colorB);
        /// Overwrites an existing line's endpoints and/or colour. Multiple overloads mirror `addLine()`.
        /// Call `updateLines()` afterwards.
        void updateLine(size_t index, Vector3 color);
        /// Overwrites an existing line's endpoints and/or colour. Multiple overloads mirror `addLine()`.
        /// Call `updateLines()` afterwards.
        void updateLine(size_t index, Vector4 color);
        /// Overwrites an existing line's endpoints and/or colour. Multiple overloads mirror `addLine()`.
        /// Call `updateLines()` afterwards.
        void updateLine(size_t index, Vector4 colorA, Vector4 colorB);

        /// Removes the line at `index`. All subsequent indices shift down.
        void removeLine(size_t index);

        /// Uploads all pending line changes to the GPU. Must be called after any `addLine`, `updateLine`,
        /// or `removeLine` call.
        void updateLines();
        /// Returns the current number of line segments.
        size_t getNumLines();

        /// Removes all line segments.
        void clearLines();

        // .glsl file with the shader hooks
        /// Project-relative path of the `lines` shader file (`.glsl`) or shader graph (`.shader`) the lines
        /// draw with, such as `"shaders/laser.glsl"`. Empty (default) uses the scene's defaultLinesShader,
        /// or the engine built-in. Changing it reloads the component, and a shader that fails to build
        /// draws as the built-in one. See Custom Shaders.
        void setShader(const std::string& path);
        /// Project-relative path of the `lines` shader file (`.glsl`) or shader graph (`.shader`) the lines
        /// draw with, such as `"shaders/laser.glsl"`. Empty (default) uses the scene's defaultLinesShader,
        /// or the engine built-in. Changing it reloads the component, and a shader that fails to build
        /// draws as the built-in one. See Custom Shaders.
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
        /// name (see Textures). An empty Texture draws the declared default. Changing it reloads the
        /// component. `getShaderTexture` returns the texture set, empty when none.
        void setShaderTexture(const std::string& name, const Texture& texture);
        Texture getShaderTexture(const std::string& name) const;
    };
}

#endif //LINES_H