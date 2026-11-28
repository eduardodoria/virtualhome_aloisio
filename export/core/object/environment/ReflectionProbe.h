// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef REFLECTIONPROBE_H
#define REFLECTIONPROBE_H

#include "object/Object.h"
#include "component/ReflectionProbeComponent.h"

namespace doriax{

    /// A local reflection environment. Meshes inside the probe's box-shaped influence volume sample its
    /// cubemap (box-projected, so reflections stay anchored to the volume) instead of the global sky
    /// environment. Meshes need Receive IBL and Receive Lights enabled to pick probes up.
    /// https://docs.doriax.org/reference/classes/reflectionprobe/
    class DORIAX_API ReflectionProbe: public Object{

    private:
        // capture-affecting change: restart any in-flight six-face job so no
        // face is rendered with the old settings
        void invalidateCapture();

    public:
        ReflectionProbe(Scene* scene);
        ReflectionProbe(Scene* scene, Entity entity);
        virtual ~ReflectionProbe();

        /// Whether the probe is static or re-captures at runtime. Changing the mode restarts any in-flight
        /// capture.
        void setMode(ReflectionProbeMode mode);
        /// Whether the probe is static or re-captures at runtime. Changing the mode restarts any in-flight
        /// capture.
        ReflectionProbeMode getMode() const;

        /// When a `DYNAMIC` probe re-captures. Ignored by static probes.
        void setUpdateMode(ReflectionProbeUpdateMode updateMode);
        /// When a `DYNAMIC` probe re-captures. Ignored by static probes.
        ReflectionProbeUpdateMode getUpdateMode() const;

        /// The influence volume, in the entity's local space. The box is world-axis-aligned, centred on the
        /// entity plus `boxOffset`, and scaled by the entity's world scale. The cubemap is always captured
        /// at the entity origin, not the offset centre.
        void setBoxOffset(Vector3 boxOffset);
        /// The influence volume, in the entity's local space. The box is world-axis-aligned, centred on the
        /// entity plus `boxOffset`, and scaled by the entity's world scale. The cubemap is always captured
        /// at the entity origin, not the offset centre.
        void setBoxOffset(const float x, const float y, const float z);
        /// The influence volume, in the entity's local space. The box is world-axis-aligned, centred on the
        /// entity plus `boxOffset`, and scaled by the entity's world scale. The cubemap is always captured
        /// at the entity origin, not the offset centre.
        Vector3 getBoxOffset() const;

        /// The influence volume, in the entity's local space. The box is world-axis-aligned, centred on the
        /// entity plus `boxOffset`, and scaled by the entity's world scale. The cubemap is always captured
        /// at the entity origin, not the offset centre.
        void setBoxSize(Vector3 boxSize);
        /// The influence volume, in the entity's local space. The box is world-axis-aligned, centred on the
        /// entity plus `boxOffset`, and scaled by the entity's world scale. The cubemap is always captured
        /// at the entity origin, not the offset centre.
        void setBoxSize(const float x, const float y, const float z);
        /// The influence volume, in the entity's local space. The box is world-axis-aligned, centred on the
        /// entity plus `boxOffset`, and scaled by the entity's world scale. The cubemap is always captured
        /// at the entity origin, not the offset centre.
        Vector3 getBoxSize() const;

        /// Fade band inside the box edges where the probe blends into the sky IBL, hiding the seam at the
        /// volume boundary. Runtime blending is limited to the box's smallest half-extent.
        void setBlendDistance(float blendDistance);
        /// Fade band inside the box edges where the probe blends into the sky IBL, hiding the seam at the
        /// volume boundary. Runtime blending is limited to the box's smallest half-extent.
        float getBlendDistance() const;

        /// Multiplier on the probe's reflection contribution.
        void setIntensity(float intensity);
        /// Multiplier on the probe's reflection contribution.
        float getIntensity() const;

        /// When influence boxes overlap, the higher-priority probe wins; on a tie, the probe whose centre
        /// is nearest the mesh wins.
        void setPriority(int priority);
        /// When influence boxes overlap, the higher-priority probe wins; on a tie, the probe whose centre
        /// is nearest the mesh wins.
        int getPriority() const;

        /// Capture cubemap face size, clamped to 16–1024 at capture time. Changing it restarts any in-
        /// flight capture. The capture is prefiltered into 128-pixel faces like an authored cubemap, so
        /// sizes above 128 make reflections smoother, not sharper.
        void setResolution(unsigned int resolution);
        /// Capture cubemap face size, clamped to 16–1024 at capture time. Changing it restarts any in-
        /// flight capture. The capture is prefiltered into 128-pixel faces like an authored cubemap, so
        /// sizes above 128 make reflections smoother, not sharper.
        unsigned int getResolution() const;

        void setClipPlanes(float nearClip, float farClip);
        /// Clip planes of the capture cameras.
        void setNearClip(float nearClip);
        /// Clip planes of the capture cameras.
        float getNearClip() const;
        /// Clip planes of the capture cameras.
        void setFarClip(float farClip);
        /// Clip planes of the capture cameras.
        float getFarClip() const;

        /// Seconds between captures for `INTERVAL` update mode.
        void setUpdateInterval(float updateInterval);
        /// Seconds between captures for `INTERVAL` update mode.
        float getUpdateInterval() const;

        /// Whether the sky (and scene background colour) appears in runtime captures.
        void setIncludeSky(bool includeSky);
        /// Whether the sky (and scene background colour) appears in runtime captures.
        bool isIncludeSky() const;

        // Authored six-face cubemap for static probes (see ReflectionProbeMode)
        /// Assigns the authored cubemap used by `STATIC` probes — six face image paths, or a single cross-
        /// layout image. Authored cubemaps are GGX-prefiltered like the sky environment, so rough surfaces
        /// get correct blurry reflections.
        void setTextures(const std::string& texturePositiveX, const std::string& textureNegativeX,
                        const std::string& texturePositiveY, const std::string& textureNegativeY,
                        const std::string& texturePositiveZ, const std::string& textureNegativeZ);
        /// Assigns the authored cubemap used by `STATIC` probes — six face image paths, or a single cross-
        /// layout image. Authored cubemaps are GGX-prefiltered like the sky environment, so rough surfaces
        /// get correct blurry reflections.
        void setTexture(const std::string& texture);

        // Requests a new capture (or re-bake of the authored cubemap),
        // regardless of mode and update mode
        /// Requests a new capture (or re-bake of the authored cubemap), regardless of mode and update mode.
        /// This is what the editor's Refresh Probe button calls, and the way to update a `MANUAL` probe
        /// from gameplay code.
        void refresh();
    };
}

#endif //REFLECTIONPROBE_H
