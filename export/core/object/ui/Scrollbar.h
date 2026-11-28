// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef SCROLLBAR_H
#define SCROLLBAR_H

#include "Image.h"
#include "Text.h"
#include "Container.h"

namespace doriax{
    /// A UI scrollbar widget. The scrollbar consists of a track (the background Image) and a draggable
    /// bar handle (a child Image). Both can have independent textures and tint colours. The current
    /// scroll position is reported through the `onChange` callback.
    /// https://docs.doriax.org/reference/classes/scrollbar/
    class DORIAX_API Scrollbar: public Image{
    private:
        void ensureBar();

    public:
        Scrollbar(Scene* scene);
        Scrollbar(Scene* scene, Entity entity);
        virtual ~Scrollbar();

        bool hasBar() const;
        /// Returns the child Image handle entity for the draggable bar.
        Image getBarObject() const;

        /// Orientation of the scrollbar.
        void setType(ScrollbarType type);
        /// Orientation of the scrollbar.
        ScrollbarType getType() const;

        /// The relative size of the draggable handle as a fraction of the track length, in `[0, 1]`. Larger
        /// values represent a proportionally large viewport relative to the content (e.g. `0.5` means the
        /// viewport covers half the content).
        void setBarSize(float size);
        /// The relative size of the draggable handle as a fraction of the track length, in `[0, 1]`. Larger
        /// values represent a proportionally large viewport relative to the content (e.g. `0.5` means the
        /// viewport covers half the content).
        float getBarSize() const;

        /// Snap increment in `[0, 1]`. When non-zero, the scroll position snaps to multiples of this value.
        /// `0` means continuous scrolling.
        void setStep(float step);
        /// Snap increment in `[0, 1]`. When non-zero, the scroll position snaps to multiples of this value.
        /// `0` means continuous scrolling.
        float getStep() const;

        /// Sets the texture for the bar handle.
        void setBarTexture(const std::string& path);
        /// Sets the texture for the bar handle.
        void setBarTexture(Framebuffer* framebuffer);

        /// Tint colour applied to the bar handle texture.
        void setBarColor(Vector4 color);
        /// Tint colour applied to the bar handle texture.
        void setBarColor(const float red, const float green, const float blue, const float alpha);
        /// Tint colour applied to the bar handle texture.
        void setBarColor(const float red, const float green, const float blue);
        void setBarAlpha(const float alpha);
        Vector4 getBarColor() const;
        float getBarAlpha() const;

        /// 9-patch insets for the bar handle image.
        void setBarPatchMargin(int margin);
        /// 9-patch insets for the bar handle image.
        void setBarPatchMargin(int marginLeft, int marginRight, int marginTop, int marginBottom);

        /// Pixel offset between the track edges and the bar handle.
        void setBarMargin(int margin);
        /// Pixel offset between the track edges and the bar handle.
        void setBarMargin(int marginLeft, int marginRight, int marginTop, int marginBottom);
    };
}

#endif //SCROLLBAR_H