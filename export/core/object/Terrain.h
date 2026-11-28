// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef TERRAIN_H
#define TERRAIN_H

#include "Mesh.h"
#include "component/TerrainComponent.h"

namespace doriax{

    /// Generates and renders a heightmap-based terrain mesh using a chunked LOD (Level of Detail)
    /// approach. The terrain is built from a greyscale heightmap texture where brighter pixels
    /// correspond to higher elevation. Up to three blend maps control how up to nine detail layers are
    /// mixed over the base texture, three layers per blend map. A layer blends its colour alone, or
    /// carries its own PBR surface — see TerrainSurfaceLayer.
    /// https://docs.doriax.org/reference/classes/terrain/
    class DORIAX_API Terrain: public Mesh{

    public:
        Terrain(Scene* scene);
        Terrain(Scene* scene, Entity entity);
        virtual ~Terrain();

        /// Explicitly builds the terrain geometry and GPU buffers after its source properties have been
        /// configured. This method is C++ only and is normally optional because the mesh system builds and
        /// rebuilds terrain automatically.
        bool createTerrain();

        /// Sets the greyscale heightmap image. Each pixel's brightness maps linearly to height: black = 0,
        /// white = `maxHeight`. 8-bit and 16-bit images are both read (the editor's sculpting tools write
        /// 16-bit to avoid terracing). The image is stretched once over the terrain and sampled clamp-to-
        /// edge, so its outer texels define the terrain border.
        void setHeightMap(const std::string& path);
        /// Sets the greyscale heightmap image. Each pixel's brightness maps linearly to height: black = 0,
        /// white = `maxHeight`. 8-bit and 16-bit images are both read (the editor's sculpting tools write
        /// 16-bit to avoid terracing). The image is stretched once over the terrain and sampled clamp-to-
        /// edge, so its outer texels define the terrain border.
        void setHeightMap(Framebuffer* framebuffer);

        /// Sets a blend map. Each blend map weights three detail layers through its RGB channels: blend map
        /// 0 weights layers 0–2, blend map 1 layers 3–5, and blend map 2 layers 6–8. The one-argument form
        /// is blend map 0. Whatever weight the layers leave unclaimed goes to the base texture, so areas
        /// with no blend-map colour show the base alone.
        void setBlendMap(const std::string& path);
        /// Sets a blend map. Each blend map weights three detail layers through its RGB channels: blend map
        /// 0 weights layers 0–2, blend map 1 layers 3–5, and blend map 2 layers 6–8. The one-argument form
        /// is blend map 0. Whatever weight the layers leave unclaimed goes to the base texture, so areas
        /// with no blend-map colour show the base alone.
        void setBlendMap(Framebuffer* framebuffer);

        /// Sets a blend map. Each blend map weights three detail layers through its RGB channels: blend map
        /// 0 weights layers 0–2, blend map 1 layers 3–5, and blend map 2 layers 6–8. The one-argument form
        /// is blend map 0. Whatever weight the layers leave unclaimed goes to the base texture, so areas
        /// with no blend-map colour show the base alone.
        void setBlendMap(unsigned int index, const std::string& path);

        // Only the layer color: a PBR layer keeps the rest of its surface
        /// Sets the colour of one detail layer, 0 to 8, and nothing else — a layer that carries a PBR
        /// surface keeps its other maps and factors. The vector of layers grows as needed, so assigning
        /// layer 4 also creates the empty layers below it; an unassigned layer renders as white.
        void setTextureLayer(unsigned int index, const std::string& path);

        void setTextureDetailRed(const std::string& path);
        void setTextureDetailGreen(const std::string& path);
        void setTextureDetailBlue(const std::string& path);

        /// Replaces or reads one whole layer, maps and factors together. `getSurfaceLayer` returns a copy,
        /// so editing it changes nothing until it is passed back to `setSurfaceLayer` — read, change,
        /// write.
        void setSurfaceLayer(unsigned int index, const TerrainSurfaceLayer& layer);
        /// Replaces or reads one whole layer, maps and factors together. `getSurfaceLayer` returns a copy,
        /// so editing it changes nothing until it is passed back to `setSurfaceLayer` — read, change,
        /// write.
        TerrainSurfaceLayer getSurfaceLayer(unsigned int index) const;
        // Copies what a terrain layer can render, and turns the layer into a PBR one
        /// Fills a layer from a Material and turns on its PBR surface: base colour and factor, normal,
        /// metallic/roughness (assigned to both the roughness and metallic slots), occlusion, and the
        /// roughness and metallic factors.
        void setLayerFromMaterial(unsigned int index, const Material& material);
        /// Removes a layer. Blend map channels are positional, so every later layer moves down one channel
        /// — onto the paint the removed layer left behind. Only removing the last layer is lossless, which
        /// is all the Terrain Editor offers.
        void removeSurfaceLayer(unsigned int index);
        /// How many layers the terrain currently holds, painted or empty.
        unsigned int getNumLayers() const;

        /// World-space width and depth of the terrain in units. The terrain is always square.
        void setSize(float size);
        /// World-space width and depth of the terrain in units. The terrain is always square.
        float getSize() const;

        /// The maximum elevation in world units corresponding to a fully white (255) heightmap pixel.
        void setMaxHeight(float maxHeight);
        /// The maximum elevation in world units corresponding to a fully white (255) heightmap pixel.
        float getMaxHeight() const;

        // quality setting: scales the draw distances of every foliage layer (1 = as authored)
        /// Multiplies the draw distance and min distance of every foliage layer, for a quality setting:
        /// `0.5` draws foliage half as far, `1` as authored. Negative values clamp to `0`, which hides the
        /// foliage. It applies on the next frame, is not saved with the scene, and the editor's foliage
        /// preview ignores it.
        void setFoliageDistanceScale(float scale);
        /// Multiplies the draw distance and min distance of every foliage layer, for a quality setting:
        /// `0.5` draws foliage half as far, `1` as authored. Negative values clamp to `0`, which hides the
        /// foliage. It applies on the next frame, is not saved with the scene, and the editor's foliage
        /// preview ignores it.
        float getFoliageDistanceScale() const;

        /// Number of grid segments per side of a single LOD node (not the heightmap size). Every node in
        /// the quadtree is drawn with this grid, so raising it densifies the geometry everywhere.
        void setResolution(int resolution);
        /// Number of grid segments per side of a single LOD node (not the heightmap size). Every node in
        /// the quadtree is drawn with this grid, so raising it densifies the geometry everywhere.
        int getResolution() const;

        /// How many times the base and detail textures tile across the full terrain. Higher values produce
        /// smaller, more repetitive texture patterns; lower values stretch the texture.
        void setTextureBaseTiles(int textureBaseTiles);
        /// How many times the base and detail textures tile across the full terrain. Higher values produce
        /// smaller, more repetitive texture patterns; lower values stretch the texture.
        int getTextureBaseTiles() const;

        /// How many times the base and detail textures tile across the full terrain. Higher values produce
        /// smaller, more repetitive texture patterns; lower values stretch the texture.
        void setTextureDetailTiles(int textureDetailTiles);
        /// How many times the base and detail textures tile across the full terrain. Higher values produce
        /// smaller, more repetitive texture patterns; lower values stretch the texture.
        int getTextureDetailTiles() const;

        /// The number of root quadtree nodes per side of the terrain. The coarsest node covers `size /
        /// rootGridSize` world units, so larger values start the quadtree with smaller nodes. At most 4,
        /// and capped by the terrain node budget together with `levels`: a larger value leaves the terrain
        /// unbuilt and logs an error.
        void setRootGridSize(int rootGridSize);
        /// The number of root quadtree nodes per side of the terrain. The coarsest node covers `size /
        /// rootGridSize` world units, so larger values start the quadtree with smaller nodes. At most 4,
        /// and capped by the terrain node budget together with `levels`: a larger value leaves the terrain
        /// unbuilt and logs an error.
        int getRootGridSize() const;

        /// Depth of the LOD quadtree. Each level halves the node size, so the leaf node covers `size /
        /// (rootGridSize * 2^(levels-1))` world units — more levels means finer geometry near the camera,
        /// not a longer view distance.
        void setLevels(int levels);
        /// Depth of the LOD quadtree. Each level halves the node size, so the leaf node covers `size /
        /// (rootGridSize * 2^(levels-1))` world units — more levels means finer geometry near the camera,
        /// not a longer view distance.
        int getLevels() const;
    };

}

#endif //TERRAIN_H