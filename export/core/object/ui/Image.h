// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef IMAGE_H
#define IMAGE_H

#include "UILayout.h"

namespace doriax{
    /// The foundational 2D UI visual element. `Image` renders a textured or colour-filled rectangle
    /// with optional 9-patch scaling. It is the base class for Button, Panel, Progressbar, Scrollbar,
    /// and TextEdit.
    /// https://docs.doriax.org/reference/classes/image/
    class DORIAX_API Image: public UILayout{
    public:
        Image(Scene* scene);
        Image(Scene* scene, Entity entity);
        virtual ~Image();

        /// Explicitly builds the image geometry and GPU buffers. This method is C++ only and is normally
        /// optional because the UI system builds and rebuilds images automatically. Use it when C++ code
        /// needs the geometry immediately.
        bool createImage();
        bool load();

        void setPatchMargin(unsigned int margin);
        void setPatchMargin(unsigned int marginLeft, unsigned int marginRight, unsigned int marginTop, unsigned int marginBottom);

        void setPatchMarginBottom(unsigned int marginBottom);
        void setPatchMarginLeft(unsigned int marginLeft);
        void setPatchMarginRight(unsigned int marginRight);
        void setPatchMarginTop(unsigned int marginTop);

        unsigned int getPatchMarginBottom() const;
        unsigned int getPatchMarginLeft() const;
        unsigned int getPatchMarginRight() const;
        unsigned int getPatchMarginTop() const;

        /// Assigns the texture to display. Pass a file path, in-memory pixel data with a cache id, or a
        /// framebuffer for render-to-texture UI.
        void setTexture(const std::string& path);
        /// Assigns the texture to display. Pass a file path, in-memory pixel data with a cache id, or a
        /// framebuffer for render-to-texture UI.
        void setTexture(const std::string& id, TextureData data);
        /// Assigns the texture to display. Pass a file path, in-memory pixel data with a cache id, or a
        /// framebuffer for render-to-texture UI.
        void setTexture(Framebuffer* framebuffer);

        /// Insets the UV rectangle by this many texels on every side, `0.0` by default. A small value such
        /// as `0.5` pulls the sampled area away from the edges of a packed atlas cell, hiding the
        /// neighbouring pixels that bilinear filtering would otherwise bleed in.
        void setTextureScaleFactor(float textureScaleFactor);
        /// Insets the UV rectangle by this many texels on every side, `0.0` by default. A small value such
        /// as `0.5` pulls the sampled area away from the edges of a packed atlas cell, hiding the
        /// neighbouring pixels that bilinear filtering would otherwise bleed in.
        float getTextureScaleFactor() const;

        /// The tint colour multiplied with the texture, in sRGB. `(1,1,1,1)` renders the texture as-is.
        /// Changing the colour is a cheap way to create hover/pressed states without separate textures.
        void setColor(Vector4 color);
        /// The tint colour multiplied with the texture, in sRGB. `(1,1,1,1)` renders the texture as-is.
        /// Changing the colour is a cheap way to create hover/pressed states without separate textures.
        void setColor(const float red, const float green, const float blue, const float alpha);
        /// The tint colour multiplied with the texture, in sRGB. `(1,1,1,1)` renders the texture as-is.
        /// Changing the colour is a cheap way to create hover/pressed states without separate textures.
        void setColor(const float red, const float green, const float blue);
        void setAlpha(const float alpha);
        /// The tint colour multiplied with the texture, in sRGB. `(1,1,1,1)` renders the texture as-is.
        /// Changing the colour is a cheap way to create hover/pressed states without separate textures.
        Vector4 getColor() const;
        float getAlpha() const;

        /// Flips the texture vertically. Useful when a texture is loaded upside-down or for certain
        /// rendering passes.
        void setFlipY(bool flipY);
        /// Flips the texture vertically. Useful when a texture is loaded upside-down or for certain
        /// rendering passes.
        bool isFlipY() const;

        /// Returns the axis-aligned bounding box in local or world space. Useful for hit-testing or layout
        /// calculations.
        AABB getAABB() const;
        /// Returns the axis-aligned bounding box in local or world space. Useful for hit-testing or layout
        /// calculations.
        AABB getWorldAABB() const;

        // .glsl file with the shader hooks
        /// Project-relative path of the `ui` shader file (`.glsl`) or shader graph (`.shader`) the image
        /// draws with, such as `"shaders/glow.glsl"`. Empty (default) uses the scene's defaultUIShader, or
        /// the engine built-in. Changing it reloads the component, and a shader that fails to build draws
        /// as the built-in one. It is the `shader` field of UIComponent; see Custom Shaders.
        void setShader(const std::string& path);
        /// Project-relative path of the `ui` shader file (`.glsl`) or shader graph (`.shader`) the image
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

#endif //IMAGE_H