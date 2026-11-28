// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef TEXTEDIT_H
#define TEXTEDIT_H

#include "Image.h"
#include "Text.h"
#include "Polygon.h"

namespace doriax{
    /// An interactive single-line text input field. `TextEdit` composes an Image background, a Text
    /// display layer, and polygon overlays for the cursor and text selection highlight. It handles
    /// keyboard input, clipboard operations, cursor navigation, and optional password masking.
    /// https://docs.doriax.org/reference/classes/textedit/
    class DORIAX_API TextEdit: public Image{
    private:
        void ensureText();
        bool hasCursor() const;
        bool hasSelection() const;

    public:
        TextEdit(Scene* scene);
        TextEdit(Scene* scene, Entity entity);
        virtual ~TextEdit();

        bool hasText() const;
        /// Returns the child Text entity used for rendering the input content.
        Text getTextObject() const;
        Polygon getCursorObject() const;
        Polygon getSelectionObject() const;

        /// When `true`, the field ignores keyboard and pointer events.
        void setDisabled(bool disabled);
        /// When `true`, the field ignores keyboard and pointer events.
        bool getDisabled() const;

        /// The current content of the input field.
        void setText(const std::string& text);
        /// The current content of the input field.
        std::string getText() const;

        /// RGBA tint colour applied to the input text glyphs.
        void setTextColor(Vector4 color);
        /// RGBA tint colour applied to the input text glyphs.
        void setTextColor(const float red, const float green, const float blue, const float alpha);
        /// RGBA tint colour applied to the input text glyphs.
        void setTextColor(const float red, const float green, const float blue);
        /// RGBA tint colour applied to the input text glyphs.
        Vector4 getTextColor() const;

        /// Path to the TTF/OTF font file used by the inner Text. Falls back to the built-in fonts for
        /// codepoints it does not cover, see Text.font.
        void setTextFont(const std::string& font);
        /// Path to the TTF/OTF font file used by the inner Text. Falls back to the built-in fonts for
        /// codepoints it does not cover, see Text.font.
        std::string getTextFont() const;

        /// Glyph size in pixels.
        void setFontSize(unsigned int fontSize);
        /// Glyph size in pixels.
        unsigned int getFontSize() const;

        /// Maximum allowed number of characters. `0` means no limit.
        void setMaxTextSize(unsigned int maxTextSize);
        /// Maximum allowed number of characters. `0` means no limit.
        unsigned int getMaxTextSize() const;

        /// Ghost text displayed when the field is empty. Typically a prompt like `"Type here…"`.
        void setPlaceholder(const std::string& placeholder);
        /// Ghost text displayed when the field is empty. Typically a prompt like `"Type here…"`.
        std::string getPlaceholder() const;

        void setPlaceholderColor(Vector4 color);
        void setPlaceholderColor(const float red, const float green, const float blue, const float alpha);
        void setPlaceholderColor(const float red, const float green, const float blue);
        Vector4 getPlaceholderColor() const;

        /// When `password` is `true`, each character is displayed as `passwordChar` (default `'*'`). The
        /// actual text is still accessible via `getText()`.
        void setPassword(bool password);
        /// When `password` is `true`, each character is displayed as `passwordChar` (default `'*'`). The
        /// actual text is still accessible via `getText()`.
        bool getPassword() const;

        void setPasswordChar(char passwordChar);
        char getPasswordChar() const;

        /// Current insertion-point position in the string, not on screen (0 = before the first character,
        /// `getNumChars()` = after the last).
        void setCursorIndex(int cursorIndex);
        /// Current insertion-point position in the string, not on screen (0 = before the first character,
        /// `getNumChars()` = after the last).
        int getCursorIndex() const;

        /// Programmatically set or query the text selection. `anchor` is the fixed end of the selection;
        /// `focus` is the cursor end that moves with keyboard navigation. Pass equal values to collapse the
        /// selection to a cursor.
        void setSelection(int anchor, int focus);
        int getSelectionAnchor() const;
        int getSelectionFocus() const;

        /// Visual properties of the cursor caret. `cursorBlink` is the on/off period in seconds.
        void setCursorBlink(float cursorBlink);
        /// Visual properties of the cursor caret. `cursorBlink` is the on/off period in seconds.
        float getCursorBlink() const;

        /// Visual properties of the cursor caret. `cursorBlink` is the on/off period in seconds.
        void setCursorWidth(float cursorWidth);
        /// Visual properties of the cursor caret. `cursorBlink` is the on/off period in seconds.
        float getCursorWidth() const;

        /// Visual properties of the cursor caret. `cursorBlink` is the on/off period in seconds.
        void setCursorColor(Vector4 color);
        /// Visual properties of the cursor caret. `cursorBlink` is the on/off period in seconds.
        void setCursorColor(const float red, const float green, const float blue, const float alpha);
        /// Visual properties of the cursor caret. `cursorBlink` is the on/off period in seconds.
        void setCursorColor(const float red, const float green, const float blue);
        /// Visual properties of the cursor caret. `cursorBlink` is the on/off period in seconds.
        Vector4 getCursorColor() const;

        /// Background colour of the text selection highlight polygon, in sRGB. The default is a translucent
        /// blue.
        void setSelectionColor(Vector4 color);
        /// Background colour of the text selection highlight polygon, in sRGB. The default is a translucent
        /// blue.
        void setSelectionColor(const float red, const float green, const float blue, const float alpha);
        /// Background colour of the text selection highlight polygon, in sRGB. The default is a translucent
        /// blue.
        void setSelectionColor(const float red, const float green, const float blue);
        /// Background colour of the text selection highlight polygon, in sRGB. The default is a translucent
        /// blue.
        Vector4 getSelectionColor() const;
    };
}

#endif //TEXTEDIT_H
