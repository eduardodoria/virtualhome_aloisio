// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

#include "texture/Texture.h"
#include "render/ObjectRender.h"
#include "buffer/InterleavedBuffer.h"
#include "buffer/IndexBuffer.h"
#include "shader/ShaderParameters.h"
#include "shader/ShaderTextures.h"
#include "math/AABB.h"
#include <string>

namespace doriax{

    /// https://docs.doriax.org/reference/classes/uicomponent/
    struct DORIAX_API UIComponent{
        // Render part
        bool loaded = false;
        bool loadCalled = false;

        InterleavedBuffer buffer;
        IndexBuffer indices;

        unsigned int minBufferCount = 0;
        unsigned int minIndicesCount = 0;

        ObjectRender render;
        std::shared_ptr<ShaderRender> shaderRender;
        uint32_t shaderProperties = 0;
        // .glsl file with the shader hooks, the scene default when empty
        /// The project-relative path of the `ui` shader file or shader graph the element draws with; empty
        /// uses the scene's defaultUIShader, else the engine built-in. Set `needReload` after changing it.
        /// `shaderUniforms` and `shaderTextures` hold the values and textures of its parameters by name.
        /// Image, Text and Polygon set all three through `setShader`, `setShaderUniform` and
        /// `setShaderTexture`. `shaderRender` is the compiled shader the element draws with.
        std::string shader;
        uint16_t customShaderId = 0;
        int slotVSParams = -1;
        int slotFSParams = -1;
        // values of the shader's declared parameters, by name
        ShaderUniformValues shaderUniforms;
        ShaderTextureValues shaderTextures;
        bool needUpdateShaderUniforms = false;
        ShaderParameterBlock paramsVS;
        ShaderParameterBlock paramsFS;

        PrimitiveType primitiveType = PrimitiveType::TRIANGLES;
        unsigned int vertexCount = 0;

        AABB aabb = AABB::ZERO;
        AABB worldAABB; // initially NULL

        Texture texture;
        /// The tint multiplied with the widget's texture, as linear RGBA — not sRGB.
        Vector4 color = Vector4(1.0, 1.0, 1.0, 1.0); //linear color

        FunctionSubscribe<void()> onGetFocus;
        FunctionSubscribe<void()> onLostFocus;
        FunctionSubscribe<void(float, float)> onPointerEnter;
        FunctionSubscribe<void(float, float)> onPointerLeave;
        FunctionSubscribe<void(float, float)> onPointerMove;
        FunctionSubscribe<void(float, float)> onPointerDown;
        FunctionSubscribe<void(float, float)> onPointerUp;
        FunctionSubscribe<void(float, float)> onClick;
        FunctionSubscribe<void(float, float)> onDoubleClick;
        FunctionSubscribe<void(float, float)> onDragStart;
        FunctionSubscribe<void(float, float)> onDrag;
        FunctionSubscribe<void(float, float)> onDragEnd;

        bool automaticFlipY = true;
        bool flipY = false;

        bool pointerMoved = false;
        bool focused = false;

        bool needReload = false;

        bool needUpdateAABB = false;
        bool needUpdateBuffer = false;
        bool needUpdateTexture = false;
    };

}

#endif //UI_COMPONENT_H