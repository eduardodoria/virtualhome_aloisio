// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef MATERIAL_H
#define MATERIAL_H

#include "math/Vector3.h"
#include "texture/Texture.h"
#include "shader/ShaderUniforms.h"
#include "shader/ShaderTextures.h"
#include <string>
#include <utility>
#include <vector>

namespace doriax{

    // AUTO preserves Doriax's historical texture-alpha detection for materials
    // created in the editor. The other values map directly to glTF alphaMode.
    // The editor's generic enum property path stores enum values as int, matching
    // the engine's other editable enums.
    enum class MaterialAlphaMode {
        AUTO,
        ALPHA_OPAQUE,
        MASK,
        BLEND
    };

    /// A PBR (Physically Based Rendering) material definition that drives how a mesh surface looks
    /// under lighting. `Material` is a plain data struct — it holds colour factors, metallic/roughness
    /// values, up to five texture slots that correspond to the standard glTF 2.0 PBR workflow, and the
    /// shader the surface draws with.
    /// https://docs.doriax.org/reference/classes/material/
    struct DORIAX_API Material{
        // --- start shader part
        /// The base linear-space RGBA colour multiplied with `baseColorTexture`. When no texture is
        /// assigned, this is the solid colour of the surface. How the combined alpha is interpreted depends
        /// on alphaMode.
        Vector4 baseColorFactor = Vector4(1.0f, 1.0f, 1.0f, 1.0f);  // linear color
        /// Controls the PBR metallic-roughness workflow:
        float metallicFactor = 1.0f;
        /// Controls the PBR metallic-roughness workflow:
        float roughnessFactor = 1.0f;
        /// `alphaMode` controls how the combined alpha from `baseColorFactor.a` and the base-colour texture
        /// is rendered:
        float alphaCutoff = 0.5f;
        uint8_t _pad_28[4];
        /// An additive linear-space RGB glow colour. The surface emits light of this colour independent of
        /// external lighting. Multiplied with `emissiveTexture` when present. Keep all channels at `0` (the
        /// default) to disable emission. Values above 1 make the surface brighter than white, which HDR
        /// keeps and bloom picks up; the editor's colour picker takes them, and glTF models bring them from
        /// `KHR_materials_emissive_strength`.
        Vector3 emissiveFactor = Vector3(0.0f, 0.0f, 0.0f);  // linear color
        /// Light let through a thin surface when a light is behind it, `0`–`1` (values are clamped). Each
        /// light adds its intensity times the base colour, this factor, how directly the light shines
        /// through, and the same shadow term as direct lighting, so a leaf glows only where the sun
        /// actually reaches its back. `0` (the default) disables it; keep it there on opaque geometry.
        /// Unlit materials ignore it.
        float foliageTransmission = 0.0f; // thin-leaf backlighting, 0 disables
        // --- end shader part

        /// A Texture that modulates the `baseColorFactor`. The texture's RGBA channels are multiplied
        /// component-wise with `baseColorFactor`. Supports 2D textures loaded from file or created from
        /// pixel data.
        Texture baseColorTexture;
        /// A Texture whose RGB channels are multiplied with `emissiveFactor` to produce surface emission.
        /// Useful for glowing screens, neon signs, or lava surfaces.
        Texture emissiveTexture;
        /// A Texture encoding metallic information in the blue channel and roughness in the green channel
        /// (following the glTF 2.0 specification). The red channel is unused.
        Texture metallicRoughnessTexture;
        /// A Texture used for baked ambient-occlusion. The red channel is sampled to darken areas that
        /// receive less indirect light (crevices, seams). Scale is fixed at `1.0`.
        Texture occlusionTexture;
        /// A tangent-space normal map Texture. Perturbs the surface normal per-pixel to simulate fine
        /// geometric detail without additional polygons.
        Texture normalTexture;

        /// `alphaMode` controls how the combined alpha from `baseColorFactor.a` and the base-colour texture
        /// is rendered:
        MaterialAlphaMode alphaMode = MaterialAlphaMode::AUTO;

        // glTF texCoord index (UV set) each texture samples: 0 = primary (a_texcoord1),
        // 1 = secondary (a_texcoord2). Only two sets are supported; higher indices are
        // clamped to 1 on load. Not part of the shader UBO prefix; uploaded separately.
        int baseColorTexCoord = 0;
        int metallicRoughnessTexCoord = 0;
        int occlusionTexCoord = 0;
        int emissiveTexCoord = 0;
        int normalTexCoord = 0;

        // material name or file
        /// An optional human-readable identifier for the material, usually set automatically when loading a
        /// Model from a GLTF file. Can be used to look up or display material information at runtime.
        std::string name = "";

        // .glsl file with the shader hooks, from the project or the engine
        /// `shader` is the project-relative path of the shader file (`.glsl`) or shader graph (`.shader`)
        /// the submesh draws with. Empty uses the scene's defaultMeshShader, else the engine built-in.
        /// `shaderUniforms` holds the values of the shader's `#pragma param` parameters by name, and
        /// `shaderTextures` its texture parameters, which `setShaderTexture` and `getShaderTexture` set and
        /// read. Each submesh has its own material, so each can draw with its own shader and values.
        std::string shader;
        // its parameter values, by name
        /// `shader` is the project-relative path of the shader file (`.glsl`) or shader graph (`.shader`)
        /// the submesh draws with. Empty uses the scene's defaultMeshShader, else the engine built-in.
        /// `shaderUniforms` holds the values of the shader's `#pragma param` parameters by name, and
        /// `shaderTextures` its texture parameters, which `setShaderTexture` and `getShaderTexture` set and
        /// read. Each submesh has its own material, so each can draw with its own shader and values.
        ShaderUniformValues shaderUniforms;
        // and textures
        /// `shader` is the project-relative path of the shader file (`.glsl`) or shader graph (`.shader`)
        /// the submesh draws with. Empty uses the scene's defaultMeshShader, else the engine built-in.
        /// `shaderUniforms` holds the values of the shader's `#pragma param` parameters by name, and
        /// `shaderTextures` its texture parameters, which `setShaderTexture` and `getShaderTexture` set and
        /// read. Each submesh has its own material, so each can draw with its own shader and values.
        ShaderTextureValues shaderTextures;

        Texture getShaderTexture(const std::string& name) const {
            return ShaderTextures::get(shaderTextures, name);
        }

        void setShaderTexture(const std::string& name, const Texture& texture) {
            ShaderTextures::set(shaderTextures, name, texture);
        }

        bool operator == (const Material& other) const {
            return baseColorFactor == other.baseColorFactor &&
                   metallicFactor == other.metallicFactor &&
                   roughnessFactor == other.roughnessFactor &&
                   alphaCutoff == other.alphaCutoff &&
                   emissiveFactor == other.emissiveFactor &&
                   foliageTransmission == other.foliageTransmission &&
                   baseColorTexture == other.baseColorTexture &&
                   emissiveTexture == other.emissiveTexture &&
                   metallicRoughnessTexture == other.metallicRoughnessTexture &&
                   occlusionTexture == other.occlusionTexture &&
                   normalTexture == other.normalTexture &&
                   alphaMode == other.alphaMode &&
                   baseColorTexCoord == other.baseColorTexCoord &&
                   metallicRoughnessTexCoord == other.metallicRoughnessTexCoord &&
                   occlusionTexCoord == other.occlusionTexCoord &&
                   emissiveTexCoord == other.emissiveTexCoord &&
                   normalTexCoord == other.normalTexCoord &&
                   name == other.name &&
                   shader == other.shader &&
                   shaderUniforms == other.shaderUniforms &&
                   ShaderTextures::equals(shaderTextures, other.shaderTextures);
        }

        bool operator != (const Material& other) const {
            return !(*this == other);
        }
    };

}

#endif //MATERIAL_H
