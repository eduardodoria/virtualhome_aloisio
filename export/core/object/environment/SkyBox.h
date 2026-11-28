// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef SKYBOX_H
#define SKYBOX_H

#include "object/EntityHandle.h"

namespace doriax{
    /// https://docs.doriax.org/reference/classes/skybox/
    class DORIAX_API SkyBox: public EntityHandle{

    public:
        SkyBox(Scene* scene);
        SkyBox(Scene* scene, Entity entity);
        virtual ~SkyBox();

        bool load();

        void setTextures(const std::string& id,
                        TextureData texturePositiveX, TextureData textureNegativeX,
                        TextureData texturePositiveY, TextureData textureNegativeY,
                        TextureData texturePositiveZ, TextureData textureNegativeZ);

        void setTextures(const std::string& texturePositiveX, const std::string& textureNegativeX,
                        const std::string& texturePositiveY, const std::string& textureNegativeY,
                        const std::string& texturePositiveZ, const std::string& textureNegativeZ);

        void setTexture(const std::string& texture);

        void setTexturePositiveX(const std::string& texture);
        void setTextureNegativeX(const std::string& texture);
        void setTexturePositiveY(const std::string& texture);
        void setTextureNegativeY(const std::string& texture);
        void setTexturePositiveZ(const std::string& texture);
        void setTextureNegativeZ(const std::string& texture);

        void setColor(Vector4 color);
        void setColor(const float r, const float g, const float b);
        void setColor(const float r, const float g, const float b, const float a);
        void setAlpha(const float alpha);
        Vector4 getColor() const;
        float getAlpha() const;

        void setRotation(float angle);
        float getRotation() const;

        // .glsl file with the shader hooks
        /// Project-relative path of the `sky` shader file (`.glsl`) or shader graph (`.shader`) the sky
        /// draws with, such as `"shaders/dayNight.glsl"`. Its `getColor` hook receives the cube map sample
        /// times the sky's color and returns the color drawn. Empty (default) uses the scene's
        /// defaultSkyShader, or the engine built-in. Changing it reloads the component, and a shader that
        /// fails to build draws as the built-in one. See Custom Shaders.
        void setShader(const std::string& path);
        /// Project-relative path of the `sky` shader file (`.glsl`) or shader graph (`.shader`) the sky
        /// draws with, such as `"shaders/dayNight.glsl"`. Its `getColor` hook receives the cube map sample
        /// times the sky's color and returns the color drawn. Empty (default) uses the scene's
        /// defaultSkyShader, or the engine built-in. Changing it reloads the component, and a shader that
        /// fails to build draws as the built-in one. See Custom Shaders.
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

#endif //SKYBOX_H