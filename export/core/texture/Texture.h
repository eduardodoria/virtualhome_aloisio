// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef TEXTURE_H
#define TEXTURE_H

#include "render/TextureRender.h"
#include "texture/Framebuffer.h"
#include "texture/TextureData.h"
#include "pool/TexturePool.h"
#include "pool/TextureDataPool.h"
#include <string>
#include <memory>

namespace doriax{

    /// Represents a GPU texture resource. `Texture` supports 2D textures, cube maps, and framebuffer
    /// textures, covering the full range from loading a simple PNG file to driving a render-to-texture
    /// pipeline.
    /// https://docs.doriax.org/reference/classes/texture/
    class DORIAX_API Texture{
        private:
            static bool hasTexturePixels(const std::shared_ptr<std::array<TextureData,6>>& data, size_t numFaces);
            static std::string buildCubeTextureId(const std::string paths[6]);

            std::string buildPathTextureId() const;

            std::shared_ptr<TextureRender> render = NULL;
            Framebuffer* framebuffer;
            unsigned long lastFramebufferVersion = 0;

            TextureType type;
            std::string id;

            std::string paths[6];
            std::shared_ptr<std::array<TextureData,6>> data = NULL;

            size_t numFaces;

            bool loadFromPath;
            bool releaseDataAfterLoad;
            bool needLoad;

            //render properties
            TextureFilter minFilter;
            TextureFilter magFilter;
            TextureWrap wrapU;
            TextureWrap wrapV;

            // rasterization scale for SVG sources (1.0 = natural size); ignored for rasters
            float svgScale;

            // see TextureData::fixAlphaBorder, only for files
            TextureAlphaBorder alphaBorder;
            // what AUTO means here, set by the system that draws the texture
            bool alphaBorderAuto;

            void reloadAlphaBorder(bool wasFixed);

        public:
            Texture();
            Texture(const std::string& path);
            Texture(const std::string& id, TextureData data);
            Texture(Framebuffer* framebuffer);

            /// Sets the file path for a 2D texture. The file is not loaded immediately; loading is deferred to
            /// the first time the texture is needed for rendering.
            void setPath(const std::string& path);
            /// Creates a texture from in-memory pixel data (TextureData). The `id` is an arbitrary string used
            /// as a cache key; using the same id for identical pixel data avoids uploading duplicates.
            void setData(const std::string& id, TextureData data);
            /// Manually assigns a cache key without providing pixel data. Useful for referencing a texture that
            /// is already in the pool from another code path.
            void setId(const std::string& id);
            /// Convenience overload that treats `path` as a directory containing six face images in the
            /// conventional naming format (`front`, `back`, `left`, `right`, `up`, `down`). Exact naming
            /// depends on the engine's convention.
            void setCubeMap(const std::string& path);
            void setCubePath(size_t index, const std::string& path);

            /// Loads a cube map from six individual image files. Typically used for skyboxes or environment
            /// reflections.
            void setCubePaths(const std::string& front, const std::string& back,
                            const std::string& left, const std::string& right,
                            const std::string& up, const std::string& down);

            /// Creates a cube-map texture from six in-memory TextureData faces. The `id` is used as a pool
            /// cache key.
            void setCubeDatas(const std::string& id, TextureData front, TextureData back, TextureData left, TextureData right, TextureData up, TextureData down);
            /// Points the texture at a render target so it can be sampled like any other texture. Also clears
            /// releaseDataAfterLoad, unlike the `Texture(Framebuffer*)` constructor, which leaves it set.
            void setFramebuffer(Framebuffer* framebuffer);

            Texture(const Texture& rhs);
            Texture& operator=(const Texture& rhs);

            bool operator == ( const Texture& rhs ) const;
            bool operator != ( const Texture& rhs ) const;

            virtual ~Texture();

            /// Forces an immediate CPU-side load of the texture data from disk. This is normally not required
            /// because loading is deferred, but you can call it to pre-warm assets during a loading screen.
            TextureLoadResult load();
            // Re-arm a file-backed texture after an asynchronous or synchronous
            // load failure. The next load() call starts a fresh attempt.
            void retryLoad();
            /// Releases the GPU resource and removes the texture from the pool. After calling this, the texture
            /// object is empty.
            void destroy();
            void invalidateRender();

            TextureRender* getRender(TextureRender* fallBackTexture = NULL);
            /// Returns the file path associated with this texture. For cube maps, `index` selects the face (0 =
            /// front, 1 = back, 2 = left, 3 = right, 4 = up, 5 = down).
            std::string getPath(size_t index = 0) const;
            TextureData& getData(size_t index = 0) const;
            // True when the backing data array exists, so getData() can be dereferenced.
            // A present-but-unloaded or load-failed texture (empty file, missing path)
            // keeps a null data pointer even though it is not empty().
            bool hasData() const;
            /// Returns the internal cache key used to identify this texture in the pool. For an SVG source with
            /// a non-default svgScale, the id encodes the scale (`"icon.svg?svgScale=4"`) because each scale is
            /// a separate pool entry; use getPath when you need the plain file path.
            std::string getId() const;
            // the TexturePool key: the id plus a non-default sampler state
            std::string getRenderId() const;

            size_t getNumFaces() const;
            TextureType getType() const;
            /// Returns `true` if this texture is a cube map (six faces).
            bool isCubeMap() const;

            /// Returns the pixel dimensions of the loaded texture. Returns `0` if the texture has not been
            /// loaded yet.
            unsigned int getWidth() const;
            /// Returns the pixel dimensions of the loaded texture. Returns `0` if the texture has not been
            /// loaded yet.
            unsigned int getHeight() const;
            /// Returns `true` if the texture image contains pixels with alpha below `1.0`. Used internally by
            /// the engine to determine whether the owning mesh should be rendered in the transparent pass.
            bool isTransparent() const;

            /// Frees the CPU-side pixel data as soon as the texture reaches the GPU. `true` by default, but
            /// textures built from a TextureData keep their pixels: the `Texture(id, data)` constructor,
            /// setData and setCubeDatas all clear the flag, as does setFramebuffer. Setting it back on hands
            /// those pixels to the texture, so don't free them yourself. See releaseData to free the pixels on
            /// demand.
            void setReleaseDataAfterLoad(bool releaseDataAfterLoad);
            /// Frees the CPU-side pixel data as soon as the texture reaches the GPU. `true` by default, but
            /// textures built from a TextureData keep their pixels: the `Texture(id, data)` constructor,
            /// setData and setCubeDatas all clear the flag, as does setFramebuffer. Setting it back on hands
            /// those pixels to the texture, so don't free them yourself. See releaseData to free the pixels on
            /// demand.
            bool isReleaseDataAfterLoad() const;

            /// Frees the CPU-side pixel data after it has been uploaded to the GPU. Reduces memory usage on
            /// platforms with limited RAM. The texture remains valid for rendering.
            void releaseData();

            /// Returns `true` if no path, data, or framebuffer has been assigned to this texture.
            bool empty() const;
            Framebuffer* getFramebuffer() const;
            /// Returns `true` if this texture was created from a Framebuffer (render-to-texture).
            bool isFramebuffer() const;
            /// Returns `true` when the render target has been resized or recreated since the texture last bound
            /// it, so the caller knows to rebind.
            bool isFramebufferOutdated() const;

            /// `minFilter` applies when the texture is rendered smaller than its native resolution
            /// (minification). `magFilter` applies when it is rendered larger (magnification). Only `NEAREST`
            /// and `LINEAR` are valid values for `magFilter`.
            void setMinFilter(TextureFilter filter);
            /// `minFilter` applies when the texture is rendered smaller than its native resolution
            /// (minification). `magFilter` applies when it is rendered larger (magnification). Only `NEAREST`
            /// and `LINEAR` are valid values for `magFilter`.
            TextureFilter getMinFilter() const;

            /// `minFilter` applies when the texture is rendered smaller than its native resolution
            /// (minification). `magFilter` applies when it is rendered larger (magnification). Only `NEAREST`
            /// and `LINEAR` are valid values for `magFilter`.
            void setMagFilter(TextureFilter filter);
            /// `minFilter` applies when the texture is rendered smaller than its native resolution
            /// (minification). `magFilter` applies when it is rendered larger (magnification). Only `NEAREST`
            /// and `LINEAR` are valid values for `magFilter`.
            TextureFilter getMagFilter() const;

            /// Wrapping mode along the horizontal (U) and vertical (V) texture coordinates.
            void setWrapU(TextureWrap wrapU);
            /// Wrapping mode along the horizontal (U) and vertical (V) texture coordinates.
            TextureWrap getWrapU() const;

            /// Wrapping mode along the horizontal (U) and vertical (V) texture coordinates.
            void setWrapV(TextureWrap wrapV);
            /// Wrapping mode along the horizontal (U) and vertical (V) texture coordinates.
            TextureWrap getWrapV() const;

            /// Rasterization scale for `.svg` path sources (`2.0` = twice the intrinsic resolution). Has no
            /// effect on raster images or framebuffer textures. Invalid values (zero or negative) snap back to
            /// `1.0`.
            void setSvgScale(float scale);
            /// Rasterization scale for `.svg` path sources (`2.0` = twice the intrinsic resolution). Has no
            /// effect on raster images or framebuffer textures. Invalid values (zero or negative) snap back to
            /// `1.0`.
            float getSvgScale() const;

            /// Linear filtering also reads the color of fully transparent pixels next to visible ones, which
            /// image editors often save as black, and shows it as a grey or dark outline around the image. With
            /// the fix, those pixels take the color of their visible neighbors when the file loads, up to 4
            /// pixels out. Alpha and visible pixels do not change.
            void setAlphaBorder(TextureAlphaBorder alphaBorder);
            /// Linear filtering also reads the color of fully transparent pixels next to visible ones, which
            /// image editors often save as black, and shows it as a grey or dark outline around the image. With
            /// the fix, those pixels take the color of their visible neighbors when the file loads, up to 4
            /// pixels out. Alpha and visible pixels do not change.
            TextureAlphaBorder getAlphaBorder() const;

            void setAlphaBorderAuto(bool fix);
            bool isAlphaBorderFixed() const;
    };
}

#endif //TEXTURE_H
