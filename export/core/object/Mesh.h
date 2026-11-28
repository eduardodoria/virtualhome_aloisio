// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef MESH_H
#define MESH_H

#include "Object.h"
#include "buffer/InterleavedBuffer.h"
#include "buffer/IndexBuffer.h"

namespace doriax{

    struct ModelComponent;

    /// `Mesh` is the base class for all renderable 3D objects. It exposes the material system (color,
    /// texture, PBR material, shader file), shadow casting and receiving, transparency control, face
    /// culling, automatic detail levels, and GPU instancing (including distance fade and per-view
    /// instance culling) for drawing thousands of objects in a single draw call.
    /// https://docs.doriax.org/reference/classes/mesh/
    class DORIAX_API Mesh: public Object{
    private:
        ModelComponent* findPartsModel() const;
        AABB getPartsAABB(const ModelComponent& model, AABB MeshComponent::*bounds) const;
        void updateSpriteBatch();

    protected:
        // A model with its geometry on node children uses their meshes: the setters change all of
        // them, the getters read the first, and a submesh index counts across them as when merged
        std::vector<MeshComponent*> findMeshes() const;
        std::vector<MeshComponent*> getMeshes();
        const MeshComponent& getMesh() const;
        MeshComponent* findSubmesh(unsigned int& submesh) const;
        const Submesh& getSubmesh(unsigned int submesh) const;

    public:
        Mesh(Scene* scene);
        Mesh(Scene* scene, Entity entity);
        virtual ~Mesh();

        /// Uploads geometry and material resources to the GPU. Must be called after building or modifying
        /// geometry programmatically. Subclasses like `Sprite` call this internally when needed.
        bool load();

        /// Assigns the diffuse/base-color texture. Accepts a file path, raw `TextureData`, or a framebuffer
        /// render target.
        void setTexture(const std::string& path);
        /// Assigns the diffuse/base-color texture. Accepts a file path, raw `TextureData`, or a framebuffer
        /// render target.
        void setTexture(const std::string& id, TextureData data);
        /// Assigns the diffuse/base-color texture. Accepts a file path, raw `TextureData`, or a framebuffer
        /// render target.
        void setTexture(Framebuffer* framebuffer);
        
        /// Tint color multiplied with the material texture. `(1,1,1,1)` means no tint.
        void setColor(Vector4 color);
        /// Tint color multiplied with the material texture. `(1,1,1,1)` means no tint.
        void setColor(const float red, const float green, const float blue, const float alpha);
        /// Tint color multiplied with the material texture. `(1,1,1,1)` means no tint.
        void setColor(const float red, const float green, const float blue);
        /// Shorthand for the alpha channel of color. Values below 1.0 require transparent to be enabled for
        /// correct rendering order.
        void setAlpha(const float alpha);
        /// Tint color multiplied with the material texture. `(1,1,1,1)` means no tint.
        Vector4 getColor() const;
        /// Shorthand for the alpha channel of color. Values below 1.0 require transparent to be enabled for
        /// correct rendering order.
        float getAlpha() const;

        /// PBR material descriptor. Contains base color, metallic/roughness factors, normal map, emissive
        /// settings, and the shader with its parameter values.
        void setMaterial(const Material& material);
        /// PBR material descriptor. Contains base color, metallic/roughness factors, normal map, emissive
        /// settings, and the shader with its parameter values.
        Material getMaterial() const;

        /// PBR material descriptor. Contains base color, metallic/roughness factors, normal map, emissive
        /// settings, and the shader with its parameter values.
        void setMaterial(unsigned int submesh, const Material& material);
        /// PBR material descriptor. Contains base color, metallic/roughness factors, normal map, emissive
        /// settings, and the shader with its parameter values.
        Material getMaterial(unsigned int submesh) const;

        /// GPU draw mode. Overloads are available per submesh.
        void setPrimitiveType(PrimitiveType primitiveType);
        /// GPU draw mode. Overloads are available per submesh.
        PrimitiveType getPrimitiveType() const;

        /// GPU draw mode. Overloads are available per submesh.
        void setPrimitiveType(unsigned int submesh, PrimitiveType primitiveType);
        /// GPU draw mode. Overloads are available per submesh.
        PrimitiveType getPrimitiveType(unsigned int submesh) const;

        /// Enables or disables back-face culling. Disable for double-sided geometry (e.g. leaves, cards):
        /// back faces are then lit with their normal flipped toward the viewer, as glTF double-sided
        /// materials are.
        void setFaceCulling(bool faceCulling);
        /// Enables or disables back-face culling. Disable for double-sided geometry (e.g. leaves, cards):
        /// back faces are then lit with their normal flipped toward the viewer, as glTF double-sided
        /// materials are.
        bool isFaceCulling() const;

        /// Enables or disables back-face culling. Disable for double-sided geometry (e.g. leaves, cards):
        /// back faces are then lit with their normal flipped toward the viewer, as glTF double-sided
        /// materials are.
        void setFaceCulling(unsigned int submesh, bool faceCulling);
        /// Enables or disables back-face culling. Disable for double-sided geometry (e.g. leaves, cards):
        /// back faces are then lit with their normal flipped toward the viewer, as glTF double-sided
        /// materials are.
        bool isFaceCulling(unsigned int submesh) const;

        void setCastShadowsWithTexture(bool castShadowsWithTexture);
        bool isCastShadowsWithTexture() const;

        void setCastShadowsWithTexture(unsigned int submesh, bool castShadowsWithTexture);
        bool isCastShadowsWithTexture(unsigned int submesh) const;

        void setCullingMode(CullingMode cullingMode);
        CullingMode getCullingMode() const;

        void setWindingOrder(WindingOrder windingOrder);
        WindingOrder getWindingOrder() const;

        /// Useful for frustum culling, click picking, and physics proxy fitting.
        AABB getAABB() const;
        /// Useful for frustum culling, click picking, and physics proxy fitting.
        AABB getVerticesAABB() const;
        /// Useful for frustum culling, click picking, and physics proxy fitting.
        AABB getWorldAABB() const;

        /// Returns the number of submeshes. Each submesh can have its own material, primitive type, and
        /// culling settings.
        unsigned int getNumSubmeshes() const;

        void setReceiveLights(bool receiveLights);
        bool isReceiveLights() const;

        /// When `true`, the mesh samples image-based lighting: diffuse irradiance plus specular reflections
        /// on top of punctual lights. The source is the scene's Sky environment, a Reflection Probe whose
        /// volume covers the mesh, or both. Sky lighting needs a Sky entity with a cubemap texture; probes
        /// need none. Also requires Receive Lights enabled and surface normals.
        void setReceiveIBL(bool receiveIBL);
        /// When `true`, the mesh samples image-based lighting: diffuse irradiance plus specular reflections
        /// on top of punctual lights. The source is the scene's Sky environment, a Reflection Probe whose
        /// volume covers the mesh, or both. Sky lighting needs a Sky entity with a cubemap texture; probes
        /// need none. Also requires Receive Lights enabled and surface normals.
        bool isReceiveIBL() const;

        /// Shadow participation flags. Enabling both adds depth-map cost; disable on distant or small
        /// objects for performance.
        void setCastShadows(bool castShadows);
        /// Shadow participation flags. Enabling both adds depth-map cost; disable on distant or small
        /// objects for performance.
        bool isCastShadows() const;

        /// Shadow participation flags. Enabling both adds depth-map cost; disable on distant or small
        /// objects for performance.
        void setReceiveShadows(bool receiveShadows);
        /// Shadow participation flags. Enabling both adds depth-map cost; disable on distant or small
        /// objects for performance.
        bool isReceiveShadows() const;

        /// Mesh detail levels. `lodEnabled` (default `true`) lets this mesh follow the scene's detail
        /// levels; turn it off to keep it at full detail, for example a hero asset whose silhouette must
        /// never change. Toggling it reloads the mesh. `lodBias` (default `1`) scales how far detail is
        /// kept: above 1 keeps the source longer, below 1 drops to a coarser level sooner.
        void setLodEnabled(bool lodEnabled);
        /// Mesh detail levels. `lodEnabled` (default `true`) lets this mesh follow the scene's detail
        /// levels; turn it off to keep it at full detail, for example a hero asset whose silhouette must
        /// never change. Toggling it reloads the mesh. `lodBias` (default `1`) scales how far detail is
        /// kept: above 1 keeps the source longer, below 1 drops to a coarser level sooner.
        bool isLodEnabled() const;

        /// Mesh detail levels. `lodEnabled` (default `true`) lets this mesh follow the scene's detail
        /// levels; turn it off to keep it at full detail, for example a hero asset whose silhouette must
        /// never change. Toggling it reloads the mesh. `lodBias` (default `1`) scales how far detail is
        /// kept: above 1 keeps the source longer, below 1 drops to a coarser level sooner.
        void setLodBias(float lodBias);
        /// Mesh detail levels. `lodEnabled` (default `true`) lets this mesh follow the scene's detail
        /// levels; turn it off to keep it at full detail, for example a hero asset whose silhouette must
        /// never change. Toggling it reloads the mesh. `lodBias` (default `1`) scales how far detail is
        /// kept: above 1 keeps the source longer, below 1 drops to a coarser level sooner.
        float getLodBias() const;

        /// Whether the mesh is drawn into ReflectionProbe captures. Turn it off when an object surrounds or
        /// sits on a probe and would otherwise show up inside its own reflection. Normal rendering is
        /// unaffected — this only controls the capture pass.
        void setRenderInReflectionProbes(bool renderInReflectionProbes);
        /// Whether the mesh is drawn into ReflectionProbe captures. Turn it off when an object surrounds or
        /// sits on a probe and would otherwise show up inside its own reflection. Normal rendering is
        /// unaffected — this only controls the capture pass.
        bool isRenderInReflectionProbes() const;

        void setShadowsBillboard(bool shadowsBillboard);
        bool isShadowsBillboard() const;

        /// `transparent` marks the mesh for the transparent render pass (sorted back-to-front).
        /// `autoTransparency` detects blending from the material (`BLEND`, or `AUTO` when the texture or
        /// factor is translucent) and enables the transparent pass automatically. A blended submesh keeps
        /// depth testing but disables depth writes in the colour pass so overlapping translucent surfaces
        /// composite correctly.
        void setTransparent(bool transparent);
        /// `transparent` marks the mesh for the transparent render pass (sorted back-to-front).
        /// `autoTransparency` detects blending from the material (`BLEND`, or `AUTO` when the texture or
        /// factor is translucent) and enables the transparent pass automatically. A blended submesh keeps
        /// depth testing but disables depth writes in the colour pass so overlapping translucent surfaces
        /// composite correctly.
        bool isTransparent() const;

        /// `transparent` marks the mesh for the transparent render pass (sorted back-to-front).
        /// `autoTransparency` detects blending from the material (`BLEND`, or `AUTO` when the texture or
        /// factor is translucent) and enables the transparent pass automatically. A blended submesh keeps
        /// depth testing but disables depth writes in the colour pass so overlapping translucent surfaces
        /// composite correctly.
        void setAutoTransparency(bool autoTransparency);
        /// `transparent` marks the mesh for the transparent render pass (sorted back-to-front).
        /// `autoTransparency` detects blending from the material (`BLEND`, or `AUTO` when the texture or
        /// factor is translucent) and enables the transparent pass automatically. A blended submesh keeps
        /// depth testing but disables depth writes in the colour pass so overlapping translucent surfaces
        /// composite correctly.
        bool isAutoTransparency() const;

        // shader file of the materials
        /// The shader file (`.glsl`) or shader graph (`.shader`) the mesh draws with, as a project-relative
        /// path such as `"shaders/wave.glsl"`, or one of the engine's such as `"shaders/wind.glsl"`. It
        /// must be a `mesh` shader. The path is stored on the material of each submesh, so submeshes can
        /// draw with different shaders. Its hooks also run in the depth, shadow and G-buffer passes, so
        /// shadows, GTAO and reflections follow what it draws; see Mesh hooks.
        void setShader(const std::string& path);
        /// The shader file (`.glsl`) or shader graph (`.shader`) the mesh draws with, as a project-relative
        /// path such as `"shaders/wave.glsl"`, or one of the engine's such as `"shaders/wind.glsl"`. It
        /// must be a `mesh` shader. The path is stored on the material of each submesh, so submeshes can
        /// draw with different shaders. Its hooks also run in the depth, shadow and G-buffer passes, so
        /// shadows, GTAO and reflections follow what it draws; see Mesh hooks.
        void setShader(unsigned int submesh, const std::string& path);
        /// The shader file (`.glsl`) or shader graph (`.shader`) the mesh draws with, as a project-relative
        /// path such as `"shaders/wave.glsl"`, or one of the engine's such as `"shaders/wind.glsl"`. It
        /// must be a `mesh` shader. The path is stored on the material of each submesh, so submeshes can
        /// draw with different shaders. Its hooks also run in the depth, shadow and G-buffer passes, so
        /// shadows, GTAO and reflections follow what it draws; see Mesh hooks.
        std::string getShader() const;
        /// The shader file (`.glsl`) or shader graph (`.shader`) the mesh draws with, as a project-relative
        /// path such as `"shaders/wave.glsl"`, or one of the engine's such as `"shaders/wind.glsl"`. It
        /// must be a `mesh` shader. The path is stored on the material of each submesh, so submeshes can
        /// draw with different shaders. Its hooks also run in the depth, shadow and G-buffer passes, so
        /// shadows, GTAO and reflections follow what it draws; see Mesh hooks.
        std::string getShader(unsigned int submesh) const;

        // longest vertex offset, widens the bounds; 0 = no limit
        /// The longest distance, in world units, the shader's vertex offset moves a vertex. Longer offsets
        /// are clamped to it, and culling widens the mesh bounds and each instance's sphere by it, so moved
        /// geometry is not culled at the screen edge or out of a shadow cascade. `0` (default) clamps
        /// nothing and keeps the bounds of the mesh data. It belongs to the mesh, not to a material, so one
        /// value covers every submesh.
        void setVertexOffsetMax(float vertexOffsetMax);
        /// The longest distance, in world units, the shader's vertex offset moves a vertex. Longer offsets
        /// are clamped to it, and culling widens the mesh bounds and each instance's sphere by it, so moved
        /// geometry is not culled at the screen edge or out of a shadow cascade. `0` (default) clamps
        /// nothing and keeps the bounds of the mesh data. It belongs to the mesh, not to a material, so one
        /// value covers every submesh.
        float getVertexOffsetMax() const;

        /// Values of the parameters the mesh's shader declares with `#pragma param`, by name (see Declaring
        /// parameters). They are stored on the materials: without a submesh a value goes to every submesh,
        /// and with one, as a `Vector4`, only to that submesh, so two submeshes can give the same shader
        /// different values. A narrower value leaves the remaining components at zero, and an `int`
        /// parameter takes the truncated value. Setting a value only rewrites the uploaded block, so it can
        /// be called every frame. Names the shader does not declare are kept but unused, and a parameter
        /// with no value reads the scene's value while the material inherits the scene default shader, else
        /// its declared default.
        void setShaderUniform(const std::string& name, const Vector4& value);
        /// Values of the parameters the mesh's shader declares with `#pragma param`, by name (see Declaring
        /// parameters). They are stored on the materials: without a submesh a value goes to every submesh,
        /// and with one, as a `Vector4`, only to that submesh, so two submeshes can give the same shader
        /// different values. A narrower value leaves the remaining components at zero, and an `int`
        /// parameter takes the truncated value. Setting a value only rewrites the uploaded block, so it can
        /// be called every frame. Names the shader does not declare are kept but unused, and a parameter
        /// with no value reads the scene's value while the material inherits the scene default shader, else
        /// its declared default.
        void setShaderUniform(const std::string& name, const Vector3& value);
        /// Values of the parameters the mesh's shader declares with `#pragma param`, by name (see Declaring
        /// parameters). They are stored on the materials: without a submesh a value goes to every submesh,
        /// and with one, as a `Vector4`, only to that submesh, so two submeshes can give the same shader
        /// different values. A narrower value leaves the remaining components at zero, and an `int`
        /// parameter takes the truncated value. Setting a value only rewrites the uploaded block, so it can
        /// be called every frame. Names the shader does not declare are kept but unused, and a parameter
        /// with no value reads the scene's value while the material inherits the scene default shader, else
        /// its declared default.
        void setShaderUniform(const std::string& name, const Vector2& value);
        /// Values of the parameters the mesh's shader declares with `#pragma param`, by name (see Declaring
        /// parameters). They are stored on the materials: without a submesh a value goes to every submesh,
        /// and with one, as a `Vector4`, only to that submesh, so two submeshes can give the same shader
        /// different values. A narrower value leaves the remaining components at zero, and an `int`
        /// parameter takes the truncated value. Setting a value only rewrites the uploaded block, so it can
        /// be called every frame. Names the shader does not declare are kept but unused, and a parameter
        /// with no value reads the scene's value while the material inherits the scene default shader, else
        /// its declared default.
        void setShaderUniform(const std::string& name, float value);
        /// Values of the parameters the mesh's shader declares with `#pragma param`, by name (see Declaring
        /// parameters). They are stored on the materials: without a submesh a value goes to every submesh,
        /// and with one, as a `Vector4`, only to that submesh, so two submeshes can give the same shader
        /// different values. A narrower value leaves the remaining components at zero, and an `int`
        /// parameter takes the truncated value. Setting a value only rewrites the uploaded block, so it can
        /// be called every frame. Names the shader does not declare are kept but unused, and a parameter
        /// with no value reads the scene's value while the material inherits the scene default shader, else
        /// its declared default.
        void setShaderUniform(unsigned int submesh, const std::string& name, const Vector4& value);
        Vector4 getShaderUniform(const std::string& name) const;
        Vector4 getShaderUniform(unsigned int submesh, const std::string& name) const;
        bool removeShaderUniform(const std::string& name);

        /// Sets a texture parameter the shader declares with `#pragma param texture2D` or `textureCube`
        /// (see Textures), on the material of every submesh or of one. The Texture can be a file, pixel
        /// data or a camera's render target, and an empty one draws the declared default. The texture is
        /// bound again without rebuilding the shader. `getShaderTexture` returns the texture set on the
        /// material of `submesh`, the first without one, empty when none.
        void setShaderTexture(const std::string& name, const Texture& texture);
        /// Sets a texture parameter the shader declares with `#pragma param texture2D` or `textureCube`
        /// (see Textures), on the material of every submesh or of one. The Texture can be a file, pixel
        /// data or a camera's render target, and an empty one draws the declared default. The texture is
        /// bound again without rebuilding the shader. `getShaderTexture` returns the texture set on the
        /// material of `submesh`, the first without one, empty when none.
        void setShaderTexture(unsigned int submesh, const std::string& name, const Texture& texture);
        Texture getShaderTexture(const std::string& name) const;
        Texture getShaderTexture(unsigned int submesh, const std::string& name) const;

        /// The engine creates and drives the reflection camera internally and feeds its render target to
        /// the mesh's base texture — no camera setup is required. Set `receiveLights` to `false` for a
        /// reflection shown without surface shading. See Rendering Pipeline — Mirrors.
        void setAsMirror();
        /// The engine creates and drives the reflection camera internally and feeds its render target to
        /// the mesh's base texture — no camera setup is required. Set `receiveLights` to `false` for a
        /// reflection shown without surface shading. See Rendering Pipeline — Mirrors.
        void setAsMirror(Vector3 normal);
        /// The engine creates and drives the reflection camera internally and feeds its render target to
        /// the mesh's base texture — no camera setup is required. Set `receiveLights` to `false` for a
        /// reflection shown without surface shading. See Rendering Pipeline — Mirrors.
        void removeMirror();
        /// The engine creates and drives the reflection camera internally and feeds its render target to
        /// the mesh's base texture — no camera setup is required. Set `receiveLights` to `false` for a
        /// reflection shown without surface shading. See Rendering Pipeline — Mirrors.
        bool isMirror() const;

        /// Enables GPU instancing for this mesh. After calling this, use addInstance / updateInstance to
        /// populate the instance list, then updateInstances to flush changes to the GPU.
        void createInstancedMesh();
        void removeInstancedMesh();
        bool hasInstancedMesh() const;

        /// Turns every instance to face the camera, the per-instance counterpart of Object.billboard. Both
        /// default to `false`, and `instancedCylindricalBillboard` only matters while `instancedBillboard`
        /// is on. The setters create the instanced mesh if it does not exist yet.
        void setInstancedBillboard(bool billboard, bool cylindrical);

        /// Turns every instance to face the camera, the per-instance counterpart of Object.billboard. Both
        /// default to `false`, and `instancedCylindricalBillboard` only matters while `instancedBillboard`
        /// is on. The setters create the instanced mesh if it does not exist yet.
        void setInstancedBillboard(bool billboard);
        /// Turns every instance to face the camera, the per-instance counterpart of Object.billboard. Both
        /// default to `false`, and `instancedCylindricalBillboard` only matters while `instancedBillboard`
        /// is on. The setters create the instanced mesh if it does not exist yet.
        bool isInstancedBillboard() const;

        /// Turns every instance to face the camera, the per-instance counterpart of Object.billboard. Both
        /// default to `false`, and `instancedCylindricalBillboard` only matters while `instancedBillboard`
        /// is on. The setters create the instanced mesh if it does not exist yet.
        void setInstancedCylindricalBillboard(bool cylindricalBillboard);
        /// Turns every instance to face the camera, the per-instance counterpart of Object.billboard. Both
        /// default to `false`, and `instancedCylindricalBillboard` only matters while `instancedBillboard`
        /// is on. The setters create the instanced mesh if it does not exist yet.
        bool isInstancedCylindricalBillboard() const;

        /// Slots in the GPU instance buffer, `100` by default. Drawing clamps to it, but addInstance grows
        /// the cap as the list outgrows it — reloading the mesh each time — so the clamp only bites when
        /// the instance list is filled without going through `addInstance`. Set the capacity up front when
        /// the count is already known, to skip those reloads. Unlike the billboard setters, this one logs
        /// an error if the mesh is not instanced yet — call createInstancedMesh first.
        void setMaxInstances(unsigned int maxInstances);
        /// Slots in the GPU instance buffer, `100` by default. Drawing clamps to it, but addInstance grows
        /// the cap as the list outgrows it — reloading the mesh each time — so the clamp only bites when
        /// the instance list is filled without going through `addInstance`. Set the capacity up front when
        /// the count is already known, to skip those reloads. Unlike the billboard setters, this one logs
        /// an error if the mesh is not instanced yet — call createInstancedMesh first.
        unsigned int getMaxInstances() const;

        // instances shrink to nothing between fadeStart and fadeEnd (model-space distances)
        /// Instanced-mesh distance fade. When `distanceFade` is on, instances shrink toward their base
        /// between `fadeStart` and `fadeEnd`, both model-space distances from the camera. Toggling the flag
        /// reloads the mesh (shader variant `Ifd`); the two distances are uniforms and can change without a
        /// reload. `Fade End` must be greater than `Fade Start`. Logs an error if the mesh is not instanced
        /// yet.
        void setDistanceFade(bool distanceFade);
        /// Instanced-mesh distance fade. When `distanceFade` is on, instances shrink toward their base
        /// between `fadeStart` and `fadeEnd`, both model-space distances from the camera. Toggling the flag
        /// reloads the mesh (shader variant `Ifd`); the two distances are uniforms and can change without a
        /// reload. `Fade End` must be greater than `Fade Start`. Logs an error if the mesh is not instanced
        /// yet.
        bool isDistanceFade() const;

        void setFadeRange(float fadeStart, float fadeEnd);
        /// Instanced-mesh distance fade. When `distanceFade` is on, instances shrink toward their base
        /// between `fadeStart` and `fadeEnd`, both model-space distances from the camera. Toggling the flag
        /// reloads the mesh (shader variant `Ifd`); the two distances are uniforms and can change without a
        /// reload. `Fade End` must be greater than `Fade Start`. Logs an error if the mesh is not instanced
        /// yet.
        void setFadeStart(float fadeStart);
        /// Instanced-mesh distance fade. When `distanceFade` is on, instances shrink toward their base
        /// between `fadeStart` and `fadeEnd`, both model-space distances from the camera. Toggling the flag
        /// reloads the mesh (shader variant `Ifd`); the two distances are uniforms and can change without a
        /// reload. `Fade End` must be greater than `Fade Start`. Logs an error if the mesh is not instanced
        /// yet.
        float getFadeStart() const;
        /// Instanced-mesh distance fade. When `distanceFade` is on, instances shrink toward their base
        /// between `fadeStart` and `fadeEnd`, both model-space distances from the camera. Toggling the flag
        /// reloads the mesh (shader variant `Ifd`); the two distances are uniforms and can change without a
        /// reload. `Fade End` must be greater than `Fade Start`. Logs an error if the mesh is not instanced
        /// yet.
        void setFadeEnd(float fadeEnd);
        /// Instanced-mesh distance fade. When `distanceFade` is on, instances shrink toward their base
        /// between `fadeStart` and `fadeEnd`, both model-space distances from the camera. Toggling the flag
        /// reloads the mesh (shader variant `Ifd`); the two distances are uniforms and can change without a
        /// reload. `Fade End` must be greater than `Fade Start`. Logs an error if the mesh is not instanced
        /// yet.
        float getFadeEnd() const;

        /// When `true` (default), instances outside the main camera or a shadow atlas slot are left out of
        /// that view. Turn it off when a shader moves instances away from the bounds the CPU computed; the
        /// whole entity then skips frustum culling too. Logs an error if the mesh is not instanced yet. See
        /// Culling granularity.
        void setCullInstances(bool cullInstances);
        /// When `true` (default), instances outside the main camera or a shadow atlas slot are left out of
        /// that view. Turn it off when a shader moves instances away from the bounds the CPU computed; the
        /// whole entity then skips frustum culling too. Logs an error if the mesh is not instanced yet. See
        /// Culling granularity.
        bool isCullInstances() const;
        /// World-space distance from the main camera past which instances are dropped from the culled views
        /// (main camera and shadow slots). `0` (default) means unlimited; negative or non-finite values are
        /// ignored. A hard cut, unlike distanceFade: instances keep their size until they vanish, and it
        /// applies with custom shaders and SSR too, so hide it with fog. Requires cullInstances. Logs an
        /// error if the mesh is not instanced yet.
        void setCullDistance(float distance);
        /// World-space distance from the main camera past which instances are dropped from the culled views
        /// (main camera and shadow slots). `0` (default) means unlimited; negative or non-finite values are
        /// ignored. A hard cut, unlike distanceFade: instances keep their size until they vanish, and it
        /// applies with custom shaders and SSR too, so hide it with fog. Requires cullInstances. Logs an
        /// error if the mesh is not instanced yet.
        float getCullDistance() const;

        /// Appends a new instance with the specified transform, creating the instanced mesh if the entity
        /// does not have one yet. Growing past maxInstances doubles the capacity and reloads the mesh.
        void addInstance(InstanceData instance);
        /// Appends a new instance with the specified transform, creating the instanced mesh if the entity
        /// does not have one yet. Growing past maxInstances doubles the capacity and reloads the mesh.
        void addInstance(Vector3 position);
        /// Appends a new instance with the specified transform, creating the instanced mesh if the entity
        /// does not have one yet. Growing past maxInstances doubles the capacity and reloads the mesh.
        void addInstance(float x, float y, float z);
        /// Appends a new instance with the specified transform, creating the instanced mesh if the entity
        /// does not have one yet. Growing past maxInstances doubles the capacity and reloads the mesh.
        void addInstance(Vector3 position, Quaternion rotation, Vector3 scale);
        /// Appends a new instance with the specified transform, creating the instanced mesh if the entity
        /// does not have one yet. Growing past maxInstances doubles the capacity and reloads the mesh.
        void addInstance(Vector3 position, Quaternion rotation, Vector3 scale, Vector4 color);
        /// Appends a new instance with the specified transform, creating the instanced mesh if the entity
        /// does not have one yet. Growing past maxInstances doubles the capacity and reloads the mesh.
        void addInstance(Vector3 position, Quaternion rotation, Vector3 scale, Vector4 color, Rect textureRect);

        InstanceData& getInstance(size_t index);

        /// Replaces the data for an existing instance at `index`. Call updateInstances afterwards to sync
        /// changes to the GPU.
        void updateInstance(size_t index, InstanceData instance);
        /// Replaces the data for an existing instance at `index`. Call updateInstances afterwards to sync
        /// changes to the GPU.
        void updateInstance(size_t index, Vector3 position);
        /// Replaces the data for an existing instance at `index`. Call updateInstances afterwards to sync
        /// changes to the GPU.
        void updateInstance(size_t index, float x, float y, float z);
        /// Replaces the data for an existing instance at `index`. Call updateInstances afterwards to sync
        /// changes to the GPU.
        void updateInstance(size_t index, Vector3 position, Quaternion rotation, Vector3 scale);
        /// Replaces the data for an existing instance at `index`. Call updateInstances afterwards to sync
        /// changes to the GPU.
        void updateInstance(size_t index, Vector3 position, Quaternion rotation, Vector3 scale, Vector4 color);
        /// Replaces the data for an existing instance at `index`. Call updateInstances afterwards to sync
        /// changes to the GPU.
        void updateInstance(size_t index, Vector3 position, Quaternion rotation, Vector3 scale, Vector4 color, Rect textureRect);

        void removeInstance(size_t index);

        bool isInstanceVisible(size_t index);
        void setInstanceVisible(size_t index, bool visible) const;

        // read by shader files as context.instance
        /// A `Vector4` of the instance at `index` that shader files read as `context.instance`, for a
        /// color, a growth stage or a random seed per instance (see Per-instance values). It is the
        /// `custom` field of InstanceData, `(0,0,0,0)` by default. The setter marks the instances for
        /// upload, so no updateInstances call is needed. It logs an error if the mesh is not instanced, and
        /// the getter then returns zero.
        Vector4 getInstanceCustom(size_t index);
        /// A `Vector4` of the instance at `index` that shader files read as `context.instance`, for a
        /// color, a growth stage or a random seed per instance (see Per-instance values). It is the
        /// `custom` field of InstanceData, `(0,0,0,0)` by default. The setter marks the instances for
        /// upload, so no updateInstances call is needed. It logs an error if the mesh is not instanced, and
        /// the getter then returns zero.
        void setInstanceCustom(size_t index, Vector4 custom) const;

        /// Uploads all pending instance data changes to the GPU vertex buffer. Must be called after any
        /// addInstance or updateInstance calls.
        void updateInstances();
        size_t getNumInstances();

        /// Removes all instances from the instance list. The mesh geometry is preserved; call
        /// updateInstances afterwards.
        void clearInstances();
    };
}

#endif //MESH_H
