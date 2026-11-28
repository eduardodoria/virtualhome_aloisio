// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef TILEMAP_H
#define TILEMAP_H

#include "Mesh.h"

namespace doriax{

    /// Renders a 2D tile grid as batched geometry. `Tilemap` works with two concepts:
    /// https://docs.doriax.org/reference/classes/tilemap/
    class DORIAX_API Tilemap: public Mesh{

    public:
        Tilemap(Scene* scene);
        Tilemap(Scene* scene, Entity entity);
        virtual ~Tilemap();

        /// Explicitly builds or rebuilds the tilemap's geometry and GPU buffers. Configure the texture,
        /// rects, and tiles first, then call this method if C++ code needs the geometry immediately. It is
        /// not bound to Lua; the mesh system builds and rebuilds tilemaps automatically during rendering.
        /// Adding, removing, or clearing rects and tiles, and setting `textureScaleFactor` or
        /// `reserveTiles`, marks the tilemap to be rebuilt on the next frame. A texture of another size
        /// also rebuilds it, because rects can be in pixels.
        bool createTilemap();

        /// Look up the integer ID of a rect or tile by name. Returns `-1` if not found.
        int findRectByString(const std::string& name);
        /// Look up the integer ID of a rect or tile by name. Returns `-1` if not found.
        int findTileByString(const std::string& name);

        /// Insets each tile's UV rectangle by this many texels on every side, `0.0` by default. A small
        /// value such as `0.5` keeps bilinear filtering from bleeding neighbouring tiles of the atlas into
        /// the edges of a tile. It is only exact while the texture keeps its size: the `RESIZE` texture
        /// strategy blurs the bleed further into the tiles.
        void setTextureScaleFactor(float textureScaleFactor);
        /// Insets each tile's UV rectangle by this many texels on every side, `0.0` by default. A small
        /// value such as `0.5` keeps bilinear filtering from bleeding neighbouring tiles of the atlas into
        /// the edges of a tile. It is only exact while the texture keeps its size: the `RESIZE` texture
        /// strategy blurs the bleed further into the tiles.
        float getTextureScaleFactor() const;

        /// Several overloads are available:
        void addRect(int id, const std::string& name, const std::string& texture, TextureFilter texFilter, Rect rect);
        /// Several overloads are available:
        void addRect(int id, const std::string& name, const std::string& texture, Rect rect);
        /// Several overloads are available:
        void addRect(int id, const std::string& name, Rect rect);
        /// Several overloads are available:
        void addRect(const std::string& name, float x, float y, float width, float height);
        /// Several overloads are available:
        void addRect(float x, float y, float width, float height);
        /// Several overloads are available:
        void addRect(Rect rect);
        /// Removes an atlas-frame definition. Tiles that used the removed rect stop drawing. Rects with
        /// higher IDs move down by one, and the tiles that used them follow, so they keep their image.
        void removeRect(int id);
        /// Removes an atlas-frame definition. Tiles that used the removed rect stop drawing. Rects with
        /// higher IDs move down by one, and the tiles that used them follow, so they keep their image.
        void removeRect(const std::string& name);
        /// Removes all rect definitions. Tiles keep their rect IDs, so they stop drawing until rects with
        /// those IDs are added again.
        void clearRects();

        /// Returns a reference to the TileRectData struct for the given rect. Editing the struct in place
        /// does not rebuild the tilemap. To change a frame at runtime, call addRect again with the same ID.
        TileRectData& getRect(int id);
        /// Returns a reference to the TileRectData struct for the given rect. Editing the struct in place
        /// does not rebuild the tilemap. To change a frame at runtime, call addRect again with the same ID.
        TileRectData& getRect(const std::string& name);

        /// Several overloads are available:
        void addTile(int id, const std::string& name, int rectId, Vector2 position, float width, float height);
        /// Several overloads are available:
        void addTile(const std::string& name, int rectId, Vector2 position, float width, float height);
        /// Several overloads are available:
        void addTile(int rectId, Vector2 position, float width, float height);
        /// Several overloads are available:
        void addTile(const std::string& name, const std::string& rectString, Vector2 position, float width, float height);
        /// Several overloads are available:
        void addTile(const std::string& rectString, Vector2 position, float width, float height);
        /// Removes a specific tile instance.
        void removeTile(int id);
        /// Removes a specific tile instance.
        void removeTile(const std::string& name);
        /// Removes all tile instances. The rect definitions are preserved.
        void clearTiles();

        /// Returns a reference to the TileData struct for the given tile. Editing the struct in place does
        /// not rebuild the tilemap. To move, resize, or remap a tile at runtime, call addTile again with
        /// the same ID.
        TileData& getTile(int id);
        /// Returns a reference to the TileData struct for the given tile. Editing the struct in place does
        /// not rebuild the tilemap. To move, resize, or remap a tile at runtime, call addTile again with
        /// the same ID.
        TileData& getTile(const std::string& name);

        /// Pre-allocates GPU buffer space for this many tiles. If you know the maximum tile count in
        /// advance, set this before the tilemap is first built to avoid mid-game reallocations. Changing it
        /// later rebuilds the tilemap.
        void setReserveTiles(unsigned int reserveTiles);
        /// Pre-allocates GPU buffer space for this many tiles. If you know the maximum tile count in
        /// advance, set this before the tilemap is first built to avoid mid-game reallocations. Changing it
        /// later rebuilds the tilemap.
        unsigned int getReserveTiles() const;

        /// Returns the overall pixel dimensions of the tilemap bounding box (the extent covered by all
        /// placed tiles).
        unsigned int getWidth();
        /// Returns the overall pixel dimensions of the tilemap bounding box (the extent covered by all
        /// placed tiles).
        unsigned int getHeight();

        /// Removes all tiles and all rect definitions in one call.
        void clearAll();

    };

}

#endif //TERRAIN_H