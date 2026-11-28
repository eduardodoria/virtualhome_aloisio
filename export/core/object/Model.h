// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef MODEL_H
#define MODEL_H

#include "Mesh.h"
#include "Bone.h"
#include "action/Animation.h"

namespace tinygltf {class Model;}

namespace doriax{
    /// Loads and displays 3D model files in a scene. `Model` extends Mesh and adds support for loading
    /// OBJ and GLTF files (including binary GLB), and FBX files through the glTF conversion the editor
    /// makes of them, including skeletal animation (via `Animation` / `Bone`), blend-shape morph
    /// targets, and PBR materials.
    /// https://docs.doriax.org/reference/classes/model/
    class DORIAX_API Model: public Mesh{
    public:
        Model(Scene* scene);
        Model(Scene* scene, Entity entity);
        virtual ~Model();

        /// Loads a 3D model file from disk. Doriax automatically detects the format based on file
        /// extension:
        bool loadModel(const std::string& filename);

        /// Format-specific loaders. Use these when you want to be explicit about the format, or when the
        /// file extension is non-standard. `loadGLTF()` accepts both text `.gltf` and binary `.glb` files.
        bool loadOBJ(const std::string& filename);
        /// Format-specific loaders. Use these when you want to be explicit about the format, or when the
        /// file extension is non-standard. `loadGLTF()` accepts both text `.gltf` and binary `.glb` files.
        bool loadGLTF(const std::string& filename);

        /// Retrieve a skeletal or morph-target animation embedded in the loaded model. `getAnimation()`
        /// accesses by zero-based index; `findAnimation()` searches the animation entity name. GLTF import
        /// initializes that entity name from the clip name exported by the DCC tool, and an unnamed
        /// imported clip receives a generated name such as `"Animation 0"`. Both methods return an
        /// Animation object that can be started, stopped, and configured for looping.
        Animation getAnimation(int index);
        /// Retrieve a skeletal or morph-target animation embedded in the loaded model. `getAnimation()`
        /// accesses by zero-based index; `findAnimation()` searches the animation entity name. GLTF import
        /// initializes that entity name from the clip name exported by the DCC tool, and an unnamed
        /// imported clip receives a generated name such as `"Animation 0"`. Both methods return an
        /// Animation object that can be started, stopped, and configured for looping.
        Animation findAnimation(const std::string& name);

        // Crossfade to an animation: fades out any currently running animations of
        // this model and fades the target in. Overloads without a fade time use the
        // target animation's authored defaultFadeTime.
        /// Switch the model's active clip with a smooth crossfade instead of an instant pose snap.
        /// `playAnimation()` fades out every other running clip on this model and fades the requested one
        /// in over `fadeTime` seconds; `stopAnimations()` fades all running clips out.
        void playAnimation(int index);
        /// Switch the model's active clip with a smooth crossfade instead of an instant pose snap.
        /// `playAnimation()` fades out every other running clip on this model and fades the requested one
        /// in over `fadeTime` seconds; `stopAnimations()` fades all running clips out.
        void playAnimation(int index, float fadeTime);
        /// Switch the model's active clip with a smooth crossfade instead of an instant pose snap.
        /// `playAnimation()` fades out every other running clip on this model and fades the requested one
        /// in over `fadeTime` seconds; `stopAnimations()` fades all running clips out.
        void playAnimation(const std::string& name);
        /// Switch the model's active clip with a smooth crossfade instead of an instant pose snap.
        /// `playAnimation()` fades out every other running clip on this model and fades the requested one
        /// in over `fadeTime` seconds; `stopAnimations()` fades all running clips out.
        void playAnimation(const std::string& name, float fadeTime);

        /// Switch the model's active clip with a smooth crossfade instead of an instant pose snap.
        /// `playAnimation()` fades out every other running clip on this model and fades the requested one
        /// in over `fadeTime` seconds; `stopAnimations()` fades all running clips out.
        void stopAnimations(float fadeTime);

        /// Returns a Bone handle by joint name or by glTF node index (`id`). That integer is the node's
        /// index in the glTF file, which can differ from its ordinal in a skin's joint list. A `Bone`
        /// inherits Object so you can read and write its local transform to override the skeleton. For
        /// example, you can aim a character's head bone toward a target while the rest of the body plays a
        /// walk cycle.
        Bone getBone(const std::string& name);
        /// Returns a Bone handle by joint name or by glTF node index (`id`). That integer is the node's
        /// index in the glTF file, which can differ from its ordinal in a skin's joint list. A `Bone`
        /// inherits Object so you can read and write its local transform to override the skeleton. For
        /// example, you can aim a character's head bone toward a target while the rest of the body plays a
        /// walk cycle.
        Bone getBone(int id);

        /// Read or write the weight of a blend-shape morph target. Weights range from `0.0` (no influence)
        /// to `1.0` (full influence). Multiple morphs can be active simultaneously. Access by exported name
        /// or by zero-based index.
        float getMorphWeight(const std::string& name);
        /// Read or write the weight of a blend-shape morph target. Weights range from `0.0` (no influence)
        /// to `1.0` (full influence). Multiple morphs can be active simultaneously. Access by exported name
        /// or by zero-based index.
        float getMorphWeight(int id);
        /// Read or write the weight of a blend-shape morph target. Weights range from `0.0` (no influence)
        /// to `1.0` (full influence). Multiple morphs can be active simultaneously. Access by exported name
        /// or by zero-based index.
        void setMorphWeight(const std::string& name, float value);
        /// Read or write the weight of a blend-shape morph target. Weights range from `0.0` (no influence)
        /// to `1.0` (full influence). Multiple morphs can be active simultaneously. Access by exported name
        /// or by zero-based index.
        void setMorphWeight(int id, float value);

        /// Resets every imported node (or, on the legacy skeleton path, every bone) back to the bind pose
        /// defined in the model file, clearing any programmatic or animation-driven overrides. Useful when
        /// switching between animations or when stopping all playback. A mesh part that was moved away from
        /// its file node keeps its transform, since the file's pose is relative to another parent.
        void resetToBindPose();
    };
}

#endif //MODEL_H