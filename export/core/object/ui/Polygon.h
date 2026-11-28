// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef POLYGON_H
#define POLYGON_H

#include "UILayout.h"

namespace doriax{
    /// https://docs.doriax.org/reference/classes/polygon/
    class DORIAX_API Polygon: public UILayout{

    public:
        Polygon(Scene* scene);
        Polygon(Scene* scene, Entity entity);
        virtual ~Polygon();

        bool createPolygon();
        bool load();

        void addVertex(Vector3 vertex);
        void addVertex(float x, float y);

        void clearVertices();

        void setTexture(const std::string& path);
        void setTexture(const std::string& id, TextureData data);
        void setTexture(Framebuffer* framebuffer);

        void setColor(Vector4 color);
        void setColor(const float red, const float green, const float blue, const float alpha);
        void setColor(const float red, const float green, const float blue);
        void setAlpha(const float alpha);
        Vector4 getColor() const;
        float getAlpha() const;

        void setFlipY(bool flipY);
        bool isFlipY() const;

        AABB getAABB() const;
        AABB getWorldAABB() const;

        // .glsl file with the shader hooks
        /// Project-relative path of the `ui` shader file (`.glsl`) or shader graph (`.shader`) the polygon
        /// draws with, such as `"shaders/glow.glsl"`. Empty (default) uses the scene's defaultUIShader, or
        /// the engine built-in. Changing it reloads the component, and a shader that fails to build draws
        /// as the built-in one. It is the `shader` field of UIComponent; see Custom Shaders.
        void setShader(const std::string& path);
        /// Project-relative path of the `ui` shader file (`.glsl`) or shader graph (`.shader`) the polygon
        /// draws with, such as `"shaders/glow.glsl"`. Empty (default) uses the scene's defaultUIShader, or
        /// the engine built-in. Changing it reloads the component, and a shader that fails to build draws
        /// as the built-in one. It is the `shader` field of UIComponent; see Custom Shaders.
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

#endif //POLYGON_H