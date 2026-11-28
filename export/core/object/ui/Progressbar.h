// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef PROGRESSBAR_H
#define PROGRESSBAR_H

#include "Image.h"

namespace doriax{
    /// A UI widget that displays a value in the `[0, 1]` range as a filled bar. The bar can grow
    /// horizontally (left to right) or vertically (bottom to top). Both the background and the fill
    /// area support 9-patch textures and independent tint colours.
    /// https://docs.doriax.org/reference/classes/progressbar/
    class DORIAX_API Progressbar: public Image{
    private:
        void ensureFill();

    public:
        Progressbar(Scene* scene);
        Progressbar(Scene* scene, Entity entity);
        virtual ~Progressbar();

        bool hasFill() const;
        /// Returns the child Image entity that renders the fill area. Use this to set fill properties
        /// directly if you need more control than the convenience setters provide.
        Image getFillObject() const;

        /// Direction of growth.
        void setType(ProgressbarType type);
        /// Direction of growth.
        ProgressbarType getType() const;

        /// Current fill amount. `0.0` = empty, `1.0` = full. Clamped to `[0, 1]`.
        void setValue(float value);
        /// Current fill amount. `0.0` = empty, `1.0` = full. Clamped to `[0, 1]`.
        float getValue() const;

        /// Sets the texture for the fill portion of the bar.
        void setFillTexture(const std::string& path);
        /// Sets the texture for the fill portion of the bar.
        void setFillTexture(Framebuffer* framebuffer);

        /// Tint colour applied to the fill texture.
        void setFillColor(Vector4 color);
        /// Tint colour applied to the fill texture.
        void setFillColor(const float red, const float green, const float blue, const float alpha);
        /// Tint colour applied to the fill texture.
        void setFillColor(const float red, const float green, const float blue);
        void setFillAlpha(const float alpha);
        Vector4 getFillColor() const;
        float getFillAlpha() const;

        /// 9-patch insets for the fill image.
        void setFillPatchMargin(int margin);
        /// 9-patch insets for the fill image.
        void setFillPatchMargin(int marginLeft, int marginRight, int marginTop, int marginBottom);

        /// Pixel offset between the background edges and the fill image.
        void setFillMargin(int margin);
        /// Pixel offset between the background edges and the fill image.
        void setFillMargin(int marginLeft, int marginRight, int marginTop, int marginBottom);
    };
}

#endif //PROGRESSBAR_H
