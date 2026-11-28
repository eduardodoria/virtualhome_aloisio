// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef PANEL_H
#define PANEL_H

#include "Image.h"
#include "Text.h"
#include "Container.h"

namespace doriax{
    /// A draggable, resizable floating window panel. `Panel` extends Image with a header bar that can
    /// display a title, and an optional container area below it. Users can drag the header to move the
    /// panel, drag the edges to resize it, and click to bring it to the front of other panels.
    /// https://docs.doriax.org/reference/classes/panel/
    class DORIAX_API Panel: public Image{
    private:
        void ensureHeader();
        bool hasHeaderImage() const;
        bool hasHeaderContainer() const;
        bool hasHeaderText() const;

    public:
        Panel(Scene* scene);
        Panel(Scene* scene, Entity entity);
        virtual ~Panel();

        /// Returns `true` if a header bar has been created (i.e. `setTitle()` has been called or a header
        /// texture has been set).
        bool hasHeader() const;

        Image getHeaderImageObject() const;
        Container getHeaderContainerObject() const;
        Text getHeaderTextObject() const;

        /// The window title shown in the header bar. Setting a non-empty title automatically creates child
        /// Text and Container entities for the header.
        void setTitle(const std::string& text);
        /// The window title shown in the header bar. Setting a non-empty title automatically creates child
        /// Text and Container entities for the header.
        std::string getTitle() const;

        void setTitleAnchorPreset(AnchorPreset titleAnchorPreset);
        AnchorPreset getTitleAnchorPreset() const;

        void setTitleColor(Vector4 color);
        void setTitleColor(const float red, const float green, const float blue, const float alpha);
        Vector4 getTitleColor() const;

        void setTitleFont(const std::string& font);
        std::string getTitleFont() const;

        void setTitleFontSize(unsigned int fontSize);
        unsigned int getTitleFontSize() const;

        void setHeaderColor(Vector4 color);
        void setHeaderColor(const float red, const float green, const float blue, const float alpha);
        Vector4 getHeaderColor() const;

        void setHeaderPatchMargin(int margin);
        void setHeaderTexture(const std::string& path);

        void setHeaderMargin(int left, int top, int right, int bottom);

        void setHeaderMarginLeft(int left);
        int getHeaderMarginLeft() const;

        void setHeaderMarginTop(int top);
        int getHeaderMarginTop() const;

        void setHeaderMarginRight(int right);
        int getHeaderMarginRight() const;

        void setHeaderMarginBottom(int bottom);
        int getHeaderMarginBottom() const;

        void setMinSize(int minWidth, int minHeight);
        /// Minimum dimensions when canResize is `true`.
        void setMinWidth(int minWidth);
        /// Minimum dimensions when canResize is `true`.
        void setMinHeight(int minHeight);

        /// Minimum dimensions when canResize is `true`.
        int getMinWidth() const;
        /// Minimum dimensions when canResize is `true`.
        int getMinHeight() const;

        /// The width in pixels of the invisible hit area at the panel edges that triggers resize drag.
        /// Default is `6`.
        void setResizeMargin(int resizeMargin);
        /// The width in pixels of the invisible hit area at the panel edges that triggers resize drag.
        /// Default is `6`.
        int getResizeMargin() const;

        void setWindowProperties(const bool canMove, const bool canResize, const bool canBringToFront);

        void setCanMove(const bool canMove);
        bool isCanMove() const;

        void setCanResize(const bool canResize);
        bool isCanResize() const;

        void setCanBringToFront(const bool canBringToFront);
        bool isCanBringToFront() const;
    };
}

#endif //PANEL_H