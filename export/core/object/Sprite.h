// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef SPRITE_H
#define SPRITE_H

#include "buffer/InterleavedBuffer.h"
#include "buffer/IndexBuffer.h"
#include "action/SpriteAnimation.h"

#include "Mesh.h"
#include "Occluder2D.h"

namespace doriax{
    /// `Sprite` is the primary class for 2D images and sprite sheets. It renders a textured quad,
    /// supports texture atlas frames for manual sprite selection, and provides a simple frame animation
    /// player for looping sequences.
    /// https://docs.doriax.org/reference/classes/sprite/
    class DORIAX_API Sprite: public Mesh{

    private:
        SpriteAnimation* animation;

        void applyFrameRect(Rect frameRect);

    public:
        Sprite(Scene* scene);
        Sprite(Scene* scene, Entity entity);
        virtual ~Sprite();

        Sprite(const Sprite& rhs);
        Sprite& operator=(const Sprite& rhs);

        /// Builds the quad geometry and uploads it to the GPU. Optional in most cases — the mesh system
        /// rebuilds sprites automatically — but useful in C++ when you need the geometry immediately. Not
        /// bound to Lua.
        bool createSprite();

        /// Attaches an Occluder2D component to the sprite's entity if one does not already exist, then
        /// returns an `Occluder2D` handle for configuration. The default `AUTO_QUAD` shape uses the
        /// sprite's mesh bounds, so it is the quickest way to make a sprite cast shadows from Light2D.
        Occluder2D getOccluder2D();
        void removeOccluder2D();

        /// Sets both width and height in a single call. Equivalent to calling `setWidth` and `setHeight`
        /// separately.
        void setSize(unsigned int width, unsigned int height);
        /// Physical size of the rendered quad in world units. If both are zero, the sprite uses the texture
        /// dimensions automatically after `createSprite()`.
        void setWidth(unsigned int width);
        /// Physical size of the rendered quad in world units. If both are zero, the sprite uses the texture
        /// dimensions automatically after `createSprite()`.
        void setHeight(unsigned int height);

        /// Physical size of the rendered quad in world units. If both are zero, the sprite uses the texture
        /// dimensions automatically after `createSprite()`.
        unsigned int getWidth() const;
        /// Physical size of the rendered quad in world units. If both are zero, the sprite uses the texture
        /// dimensions automatically after `createSprite()`.
        unsigned int getHeight() const;

        /// Flips the texture vertically. Useful when loading textures from APIs that use a top-left origin
        /// (e.g. some framebuffer captures).
        void setFlipY(bool flipY);
        /// Flips the texture vertically. Useful when loading textures from APIs that use a top-left origin
        /// (e.g. some framebuffer captures).
        bool isFlipY() const;

        /// Insets the UV rectangle by this many texels on every side, `0.0` by default. A small value such
        /// as `0.5` pulls the sampled area away from the edges of a packed atlas cell, hiding the
        /// neighbouring pixels that bilinear filtering would otherwise bleed in.
        void setTextureScaleFactor(float textureScaleFactor);
        /// Insets the UV rectangle by this many texels on every side, `0.0` by default. A small value such
        /// as `0.5` pulls the sampled area away from the edges of a packed atlas cell, hiding the
        /// neighbouring pixels that bilinear filtering would otherwise bleed in.
        float getTextureScaleFactor() const;

        /// Restricts rendering to a sub-region of the texture using UV coordinates. Divide pixel x/width by
        /// the texture width and pixel y/height by the texture height. This setter applies immediately and
        /// cancels any pending frame selection waiting for texture dimensions. `getTextureRect()` returns
        /// the currently applied UV rectangle.
        void setTextureRect(float x, float y, float width, float height);
        /// Restricts rendering to a sub-region of the texture using UV coordinates. Divide pixel x/width by
        /// the texture width and pixel y/height by the texture height. This setter applies immediately and
        /// cancels any pending frame selection waiting for texture dimensions. `getTextureRect()` returns
        /// the currently applied UV rectangle.
        void setTextureRect(Rect textureRect);
        /// Defines the sub-rectangle of the texture to display in UV coordinates, where `Rect(0, 0, 1, 1)`
        /// covers the full texture. Use addFrame and setFrame for pixel-based atlas regions.
        Rect getTextureRect() const;

        /// Sets the pivot (origin) point used for position placement and rotation. See PivotPreset.
        void setPivotPreset(PivotPreset pivotPreset);
        /// Sets the pivot (origin) point used for position placement and rotation. See PivotPreset.
        PivotPreset getPivotPreset() const;

        /// Registers a named frame in the sprite sheet. Frames are used by setFrame and startAnimation.
        void addFrame(int id, const std::string& name, Rect rect);
        /// Registers a named frame in the sprite sheet. Frames are used by setFrame and startAnimation.
        void addFrame(const std::string& name, float x, float y, float width, float height);
        /// Registers a named frame in the sprite sheet. Frames are used by setFrame and startAnimation.
        void addFrame(float x, float y, float width, float height);
        /// Registers a named frame in the sprite sheet. Frames are used by setFrame and startAnimation.
        void addFrame(Rect rect);
        /// Removes a registered frame by ID or name.
        void removeFrame(int id);
        /// Removes a registered frame by ID or name.
        void removeFrame(const std::string& name);

        /// Selects the registered frame with the given ID or name. You can call this while configuring a
        /// new sprite, before its geometry has been built.
        void setFrame(int id);
        /// Selects the registered frame with the given ID or name. You can call this while configuring a
        /// new sprite, before its geometry has been built.
        void setFrame(const std::string& name);

        /// Plays a frame animation. Time values are in milliseconds.
        void startAnimation(std::vector<int> frames, std::vector<int> framesTime, bool loop);
        /// Plays a frame animation. Time values are in milliseconds.
        void startAnimation(int startFrame, int endFrame, int interval, bool loop);
        /// Plays a frame animation. Time values are in milliseconds.
        void startAnimation(const std::string& name, int interval, bool loop);
        /// Freezes the animation at the current frame. Call resumeAnimation to continue.
        void pauseAnimation();
        /// Continues a paused animation from where it was paused.
        void resumeAnimation();
        /// Stops the animation. The sprite keeps the frame it shows, and the next startAnimation or
        /// resumeAnimation plays from the first frame.
        void stopAnimation();

    };
}

#endif //SPRITE_H
