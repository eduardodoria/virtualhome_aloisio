// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef TEXT_H
#define TEXT_H

#include "UILayout.h"

namespace doriax{
    class DORIAX_API STBText;

    /// Renders a unicode string with a TrueType or OpenType font. `Text` produces a quad mesh from
    /// glyph data at the specified font size. It supports multi-line wrapping, fixed-size constraints,
    /// and exposes per-character layout information for custom cursor or selection rendering.
    /// https://docs.doriax.org/reference/classes/text/
    class DORIAX_API Text: public UILayout{

    public:
        Text(Scene* scene);
        Text(Scene* scene, Entity entity);
        virtual ~Text();

        /// Explicitly builds the text geometry and GPU buffers. This method is C++ only and is normally
        /// optional because the UI system builds and rebuilds text automatically. Use it when C++ code
        /// needs the geometry immediately.
        bool createText();
        bool load();

        void setFixedSize(bool fixedSize);

        /// When `fixedWidth` is `false`, the text element automatically resizes its width to fit the
        /// rendered text. Same applies for height. Set to `true` to keep a fixed size and clip/wrap text
        /// instead.
        void setFixedWidth(bool fixedWidth);
        /// When `fixedWidth` is `false`, the text element automatically resizes its width to fit the
        /// rendered text. Same applies for height. Set to `true` to keep a fixed size and clip/wrap text
        /// instead.
        bool isFixedWidth() const;

        /// When `fixedWidth` is `false`, the text element automatically resizes its width to fit the
        /// rendered text. Same applies for height. Set to `true` to keep a fixed size and clip/wrap text
        /// instead.
        void setFixedHeight(bool fixedHeight);
        /// When `fixedWidth` is `false`, the text element automatically resizes its width to fit the
        /// rendered text. Same applies for height. Set to `true` to keep a fixed size and clip/wrap text
        /// instead.
        bool isFixedHeight() const;

        /// Number of characters the vertex buffer is preallocated for. It is not a limit: a longer string
        /// grows the buffer automatically and logs a warning. Raise it up front for text that is known to
        /// be long, to avoid the reallocation.
        void setMaxTextSize(unsigned int maxTextSize);
        /// Number of characters the vertex buffer is preallocated for. It is not a limit: a longer string
        /// grows the buffer automatically and logs a warning. Raise it up front for text that is known to
        /// be long, to avoid the reallocation.
        unsigned int getMaxTextSize() const;

        /// The string to render. Supports UTF-8 encoded unicode.
        void setText(const std::string& text);
        /// The string to render. Supports UTF-8 encoded unicode.
        std::string getText() const;

        // index 0 is the main font, the next ones are fallbacks for what it misses
        /// File path to a TTF/OTF font file, or a TrueType collection (`.ttc`). The `font` property and the
        /// overloads without an index read or write slot `0`, the main font. Setting the main font does not
        /// clear the fallback slots.
        void setFont(const std::string& font);
        /// File path to a TTF/OTF font file, or a TrueType collection (`.ttc`). The `font` property and the
        /// overloads without an index read or write slot `0`, the main font. Setting the main font does not
        /// clear the fallback slots.
        void setFont(unsigned int index, const std::string& font);
        /// File path to a TTF/OTF font file, or a TrueType collection (`.ttc`). The `font` property and the
        /// overloads without an index read or write slot `0`, the main font. Setting the main font does not
        /// clear the fallback slots.
        std::string getFont() const;
        /// File path to a TTF/OTF font file, or a TrueType collection (`.ttc`). The `font` property and the
        /// overloads without an index read or write slot `0`, the main font. Setting the main font does not
        /// clear the fallback slots.
        std::string getFont(unsigned int index) const;

        /// The glyph render size in pixels (points at 72 DPI).
        void setFontSize(unsigned int fontSize);
        /// The glyph render size in pixels (points at 72 DPI).
        unsigned int getFontSize() const;

        /// When `true`, the text wraps to multiple lines at the element's width boundary.
        void setMultiline(bool multiline);
        /// When `true`, the text wraps to multiple lines at the element's width boundary.
        bool getMultiline() const;

        /// RGBA tint colour applied to all glyphs, in sRGB. It is stored linear internally, so the value
        /// read back is the sRGB form of the stored one.
        void setColor(Vector4 color);
        /// RGBA tint colour applied to all glyphs, in sRGB. It is stored linear internally, so the value
        /// read back is the sRGB form of the stored one.
        void setColor(const float red, const float green, const float blue, const float alpha);
        /// RGBA tint colour applied to all glyphs, in sRGB. It is stored linear internally, so the value
        /// read back is the sRGB form of the stored one.
        void setColor(const float red, const float green, const float blue);
        void setAlpha(const float alpha);
        /// RGBA tint colour applied to all glyphs, in sRGB. It is stored linear internally, so the value
        /// read back is the sRGB form of the stored one.
        Vector4 getColor() const;
        float getAlpha() const;

        /// Font metrics in pixels for the current `fontSize`. Useful for precise cursor or selection
        /// rendering.
        float getAscent() const;
        /// Font metrics in pixels for the current `fontSize`. Useful for precise cursor or selection
        /// rendering.
        float getDescent() const;
        /// Font metrics in pixels for the current `fontSize`. Useful for precise cursor or selection
        /// rendering.
        float getLineGap() const;
        /// Font metrics in pixels for the current `fontSize`. Useful for precise cursor or selection
        /// rendering.
        int getLineHeight() const;
        /// Number of codepoints in the current string, excluding line breaks. This differs from `strlen`
        /// for multi-byte UTF-8 input, and from the number of glyphs drawn: shaping can merge codepoints
        /// into one ligature or expand one into several marks.
        unsigned int getNumChars() const;
        /// Returns the local-space pen position after the codepoint at `index`, in logical (string) order.
        /// Codepoints that shaping merged into a single cluster share one position.
        Vector2 getCharPosition(unsigned int index) const;
        /// Returns the advance width of `codepoint` in pixels at the current font size, taken from the
        /// first font in the chain that covers it. Returns `0` when the font is not loaded yet.
        float getCharWidth(uint32_t codepoint) const;

        /// Flips glyph texture coordinates vertically. The engine normally picks this automatically from
        /// the camera; calling the setter takes over and pins the value.
        void setFlipY(bool flipY);
        /// Flips glyph texture coordinates vertically. The engine normally picks this automatically from
        /// the camera; calling the setter takes over and pins the value.
        bool isFlipY() const;

        /// Controls the local-space pivot point. `pivotBaseline` moves the pivot to the text baseline;
        /// `pivotCentered` centres it on the bounding box.
        void setPivotBaseline(bool pivotBaseline);
        /// Controls the local-space pivot point. `pivotBaseline` moves the pivot to the text baseline;
        /// `pivotCentered` centres it on the bounding box.
        bool isPivotBaseline() const;

        /// Controls the local-space pivot point. `pivotBaseline` moves the pivot to the text baseline;
        /// `pivotCentered` centres it on the bounding box.
        void setPivotCentered(bool pivotCentered);
        /// Controls the local-space pivot point. `pivotBaseline` moves the pivot to the text baseline;
        /// `pivotCentered` centres it on the bounding box.
        bool isPivotCentered() const;

        /// Returns the axis-aligned bounding box of the rendered text in local or world space.
        AABB getAABB() const;
        /// Returns the axis-aligned bounding box of the rendered text in local or world space.
        AABB getWorldAABB() const;

        // .glsl file with the shader hooks
        /// Project-relative path of the `ui` shader file (`.glsl`) or shader graph (`.shader`) the text
        /// draws with, such as `"shaders/outline.glsl"`. Its hooks see the font sample as `textureColor`.
        /// Empty (default) uses the scene's defaultUIShader, or the engine built-in. Changing it reloads
        /// the component, and a shader that fails to build draws as the built-in one. It is the `shader`
        /// field of UIComponent; see Custom Shaders.
        void setShader(const std::string& path);
        /// Project-relative path of the `ui` shader file (`.glsl`) or shader graph (`.shader`) the text
        /// draws with, such as `"shaders/outline.glsl"`. Its hooks see the font sample as `textureColor`.
        /// Empty (default) uses the scene's defaultUIShader, or the engine built-in. Changing it reloads
        /// the component, and a shader that fails to build draws as the built-in one. It is the `shader`
        /// field of UIComponent; see Custom Shaders.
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

#endif //TEXT_H
