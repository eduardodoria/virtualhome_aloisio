// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef UILAYOUT_H
#define UILAYOUT_H

#include "Object.h"

namespace doriax{
    /// Base class for all UI elements. `UILayout` extends Object with a pixel-based sizing and anchor
    /// system that lets widgets automatically resize and reposition relative to their parent container
    /// or the screen edges.
    /// https://docs.doriax.org/reference/classes/uilayout/
    class DORIAX_API UILayout: public Object{

    public:
        UILayout(Scene* scene);
        UILayout(Scene* scene, Entity entity);
        virtual ~UILayout();

        void setSize(unsigned int width, unsigned int height);
        /// Pixel dimensions of the UI element. Only used when the anchor configuration does not stretch the
        /// element.
        void setWidth(unsigned int width);
        /// Pixel dimensions of the UI element. Only used when the anchor configuration does not stretch the
        /// element.
        void setHeight(unsigned int height);

        /// Pixel dimensions of the UI element. Only used when the anchor configuration does not stretch the
        /// element.
        unsigned int getWidth() const;
        /// Pixel dimensions of the UI element. Only used when the anchor configuration does not stretch the
        /// element.
        unsigned int getHeight() const;

        void setAnchorPoints(float left, float top, float right, float bottom);
        void setAnchorPointLeft(float left);
        void setAnchorPointTop(float top);
        void setAnchorPointRight(float right);
        void setAnchorPointBottom(float bottom);

        float getAnchorPointLeft() const;
        float getAnchorPointTop() const;
        float getAnchorPointRight() const;
        float getAnchorPointBottom() const;

        void setAnchorOffsets(int left, int top, int right, int bottom);
        void setAnchorOffsetLeft(int left);
        void setAnchorOffsetTop(int top);
        void setAnchorOffsetRight(int right);
        void setAnchorOffsetBottom(int bottom);

        int getAnchorOffsetLeft() const;
        int getAnchorOffsetTop() const;
        int getAnchorOffsetRight() const;
        int getAnchorOffsetBottom() const;

        void setPositionXOffset(float xOffset);
        float getPositionXOffset() const;
        void setPositionYOffset(float yOffset);
        float getPositionYOffset() const;
        /// An additional pixel offset applied to the final computed position. Useful for fine-tuning
        /// placement without modifying the anchor configuration.
        void setPositionOffset(Vector2 positionOffset);
        /// An additional pixel offset applied to the final computed position. Useful for fine-tuning
        /// placement without modifying the anchor configuration.
        Vector2 getPositionOffset() const;

        /// The point the element scales and rotates around, as a share of its size: `(0, 0)` is the top-
        /// left corner (the default), `(0.5, 0.5)` the center and `(1, 1)` the bottom-right corner. It does
        /// not move the element: the position stays the top-left corner of the unscaled element, so anchors
        /// and layouts are unaffected. `getWorldPosition()` returns where the top-left corner is after
        /// scaling and rotation.
        void setPivot(Vector2 pivot);
        /// The point the element scales and rotates around, as a share of its size: `(0, 0)` is the top-
        /// left corner (the default), `(0.5, 0.5)` the center and `(1, 1)` the bottom-right corner. It does
        /// not move the element: the position stays the top-left corner of the unscaled element, so anchors
        /// and layouts are unaffected. `getWorldPosition()` returns where the top-left corner is after
        /// scaling and rotation.
        void setPivot(float x, float y);
        /// The point the element scales and rotates around, as a share of its size: `(0, 0)` is the top-
        /// left corner (the default), `(0.5, 0.5)` the center and `(1, 1)` the bottom-right corner. It does
        /// not move the element: the position stays the top-left corner of the unscaled element, so anchors
        /// and layouts are unaffected. `getWorldPosition()` returns where the top-left corner is after
        /// scaling and rotation.
        Vector2 getPivot() const;

        /// Applies a AnchorPreset that sets `anchorPoints` automatically.
        void setAnchorPreset(AnchorPreset anchorPreset);
        /// Applies a AnchorPreset that sets `anchorPoints` automatically.
        AnchorPreset getAnchorPreset() const;

        /// When `false`, the element is positioned using the standard 3D transform from Object rather than
        /// the anchor system.
        void setUsingAnchors(bool usingAnchors);
        /// When `false`, the element is positioned using the standard 3D transform from Object rather than
        /// the anchor system.
        bool isUsingAnchors() const;

        /// When `true`, this element is not clipped to the parent's scissor rectangle. Use for tooltips or
        /// overlays that must extend beyond a scrollable container.
        void setIgnoreScissor(bool ignoreScissor);
        /// When `true`, this element is not clipped to the parent's scissor rectangle. Use for tooltips or
        /// overlays that must extend beyond a scrollable container.
        bool isIgnoreScissor() const;
    };
}

#endif //UILAYOUT_H