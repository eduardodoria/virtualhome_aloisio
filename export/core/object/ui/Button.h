// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef BUTTON_H
#define BUTTON_H

#include "Image.h"
#include "Text.h"

namespace doriax{
    /// An interactive UI button widget. `Button` extends Image with four visual states — normal,
    /// hovered, pressed, and disabled — each of which can have a distinct texture or tint colour. An
    /// optional text label can be embedded inside the button.
    /// https://docs.doriax.org/reference/classes/button/
    class DORIAX_API Button: public Image{
    private:
        void ensureLabel();

    public:
        Button(Scene* scene);
        Button(Scene* scene, Entity entity);
        virtual ~Button();

        /// Returns `true` if a label child entity has been created for this button.
        bool hasLabel() const;
        /// Returns a handle to the child Text entity. Useful for advanced label manipulation such as
        /// alignment or size.
        Text getLabelObject() const;

        /// The text displayed inside the button. Setting a non-empty label automatically creates a child
        /// Text entity. Font and colour apply to that label text. The button's 9-patch margins do not clip
        /// the label, but a parent that clips the button still clips it.
        void setLabel(const std::string& text);
        /// The text displayed inside the button. Setting a non-empty label automatically creates a child
        /// Text entity. Font and colour apply to that label text. The button's 9-patch margins do not clip
        /// the label, but a parent that clips the button still clips it.
        std::string getLabel() const;

        void setLabelColor(Vector4 color);
        void setLabelColor(const float red, const float green, const float blue, const float alpha);
        Vector4 getLabelColor() const;

        void setLabelFont(const std::string& font);
        std::string getLabelFont() const;

        void setLabelFontSize(unsigned int fontSize);
        unsigned int getLabelFontSize() const;

        void setTextureNormal(const std::string& path);
        void setTextureHovered(const std::string& path);
        void setTexturePressed(const std::string& path);
        void setTextureDisabled(const std::string& path);

        void setColorNormal(Vector4 color);
        void setColorNormal(const float red, const float green, const float blue, const float alpha);
        void setColorNormal(const float red, const float green, const float blue);
        Vector4 getColorNormal() const;

        void setColorHovered(Vector4 color);
        void setColorHovered(const float red, const float green, const float blue, const float alpha);
        void setColorHovered(const float red, const float green, const float blue);
        Vector4 getColorHovered() const;

        void setColorPressed(Vector4 color);
        void setColorPressed(const float red, const float green, const float blue, const float alpha);
        void setColorPressed(const float red, const float green, const float blue);
        Vector4 getColorPressed() const;

        void setColorDisabled(Vector4 color);
        void setColorDisabled(const float red, const float green, const float blue, const float alpha);
        void setColorDisabled(const float red, const float green, const float blue);
        Vector4 getColorDisabled() const;

        void setScaleHovered(float scaleHovered);
        float getScaleHovered() const;

        void setScalePressed(float scalePressed);
        float getScalePressed() const;

        void setTransitionTime(float transitionTime);
        float getTransitionTime() const;

        /// When `true`, the button ignores pointer events and displays with `colorDisabled` /
        /// `textureDisabled`. Use to grey out unavailable actions.
        void setDisabled(bool disabled);
        /// When `true`, the button ignores pointer events and displays with `colorDisabled` /
        /// `textureDisabled`. Use to grey out unavailable actions.
        bool getDisabled() const;

        /// When `false`, keys and gamepads leave this button alone: the arrow keys, the d-pad, and the left
        /// stick skip it, and Enter, Space, or the A button never press it, so it can only be clicked. Turn
        /// it off on a button the focus shouldn't reach, like a HUD button in the same scene as a menu.
        /// Hidden and disabled buttons are always skipped.
        void setFocusable(bool focusable);
        /// When `false`, keys and gamepads leave this button alone: the arrow keys, the d-pad, and the left
        /// stick skip it, and Enter, Space, or the A button never press it, so it can only be clicked. Turn
        /// it off on a button the focus shouldn't reach, like a HUD button in the same scene as a menu.
        /// Hidden and disabled buttons are always skipped.
        bool isFocusable() const;

        /// Moves the keyboard and gamepad focus to this button and shows it, so Enter, Space, or the A
        /// button presses it. Call it when a menu opens to start on its main button: keys and gamepads stay
        /// with gameplay until a button has the focus. A button with focusable turned off takes the focus
        /// but doesn't show it or react to those keys.
        void setFocus();
        /// Returns `true` while this button has the focus, even when the mouse has hidden it. A click also
        /// gives a button the focus, but keys and gamepads only use it once a script has called setFocus.
        bool isFocused() const;
    };
}

#endif //BUTTON_H