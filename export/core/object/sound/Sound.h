// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef Sound_h
#define Sound_h

#include "EntityHandle.h"
#include "Object.h"
#include "component/SoundComponent.h"

namespace doriax {

    /// Plays audio clips in a scene, supporting both 2D and 3D positional audio. `Sound` wraps the
    /// SoLoud audio engine, giving you precise control over playback state, volume, pitch, panning,
    /// looping, 3D attenuation and Doppler effect.
    /// https://docs.doriax.org/reference/classes/sound/
    class DORIAX_API Sound: public EntityHandle{
    public:
        Sound(Scene* scene);
        Sound(Scene* scene, bool is3D);
        Sound(Scene* scene, Entity entity);
        virtual ~Sound();

        /// Loads an audio file from disk. Supported formats depend on the SoLoud build bundled with Doriax
        /// (WAV, OGG, FLAC, MP3, and others). Returns `1` once the file is loaded, and `0` while it is
        /// still loading with async loading, when it failed, or before the view is ready. Loading a
        /// different file replaces the current one.
        int loadSound(const std::string& filename);
        /// Unloads the audio data and frees the SoLoud voice slot. Call this when the sound is no longer
        /// needed to free memory immediately without destroying the entity.
        void destroySound();

        /// Returns the `Object` component of this sound entity. Use this to set the world-space position
        /// for 3D audio or to attach the sound to a parent entity.
        Object getObject() const;

        /// Control the playback state of the sound. `play()` starts or resumes from the current position,
        /// `pause()` freezes playback at the current position, and `stop()` resets the position to the
        /// beginning.
        void play();
        /// Control the playback state of the sound. `play()` starts or resumes from the current position,
        /// `pause()` freezes playback at the current position, and `stop()` resets the position to the
        /// beginning.
        void pause();
        /// Control the playback state of the sound. `play()` starts or resumes from the current position,
        /// `pause()` freezes playback at the current position, and `stop()` resets the position to the
        /// beginning.
        void stop();
        /// Jump to a specific position in seconds within the audio clip. Has no effect if no clip is
        /// loaded.
        void seek(double time);

        /// `getLength()` returns the total duration of the loaded clip in seconds. `getPlayingTime()`
        /// returns the current playback cursor position in seconds.
        double getLength();
        /// `getLength()` returns the total duration of the loaded clip in seconds. `getPlayingTime()`
        /// returns the current playback cursor position in seconds.
        double getPlayingTime();

        /// Query the current playback state.
        bool isPlaying();
        /// Query the current playback state.
        bool isPaused();
        /// Query the current playback state.
        bool isStopped();

        /// When `true`, the sound is rendered in 3D space relative to the active camera. The entity's world
        /// position is used as the source position. When `false`, the sound is a standard stereo/mono clip
        /// with no positional information.
        void setSound3D(bool sound3D);
        /// When `true`, the sound is rendered in 3D space relative to the active camera. The entity's world
        /// position is used as the source position. When `false`, the sound is a standard stereo/mono clip
        /// with no positional information.
        bool isSound3D() const;

        /// When enabled, SoLoud plays the sound in clocked mode. This keeps multiple streamed sounds
        /// synchronised to the engine's update tick, which is important when mixing music with synchronised
        /// sound effects. Has no effect on loaded WAV/OGG samples (`Wav`).
        void setClockedSound(bool enableClocked);
        /// When enabled, SoLoud plays the sound in clocked mode. This keeps multiple streamed sounds
        /// synchronised to the engine's update tick, which is important when mixing music with synchronised
        /// sound effects. Has no effect on loaded WAV/OGG samples (`Wav`).
        bool isClockedSound() const;

        /// Master volume for this source. A value of `1.0` is full-volume, `0.0` is silent. Values above
        /// `1.0` are allowed but may clip the audio output.
        void setVolume(double volume);
        /// Master volume for this source. A value of `1.0` is full-volume, `0.0` is silent. Values above
        /// `1.0` are allowed but may clip the audio output.
        double getVolume() const;

        /// Playback speed (pitch) multiplier. `1.0` is normal, `2.0` plays at double speed (one octave up),
        /// `0.5` plays at half speed (one octave down).
        void setSpeed(float speed);
        /// Playback speed (pitch) multiplier. `1.0` is normal, `2.0` plays at double speed (one octave up),
        /// `0.5` plays at half speed (one octave down).
        float getSpeed() const;

        /// Stereo pan. `-1.0` is fully left, `0.0` is centre, `1.0` is fully right. Panning has no effect
        /// when `sound3D` is `true`.
        void setPan(float pan);
        /// Stereo pan. `-1.0` is fully left, `0.0` is centre, `1.0` is fully right. Panning has no effect
        /// when `sound3D` is `true`.
        float getPan() const;

        /// When `true`, the clip restarts from loopingPoint after it finishes.
        void setLooping(bool looping);
        /// When `true`, the clip restarts from loopingPoint after it finishes.
        bool isLooping() const;

        /// Position in seconds at which the clip restarts when looping is `true`. Defaults to `0.0`
        /// (beginning of the clip).
        void setLoopingPoint(double loopingPoint);
        /// Position in seconds at which the clip restarts when looping is `true`. Defaults to `0.0`
        /// (beginning of the clip).
        double getLoopingPoint() const;

        /// If `true`, SoLoud will never steal this voice when all voice slots are occupied. Use for
        /// critical audio (e.g. player death sounds) that must always play.
        void setProtectVoice(bool protectVoice);
        /// If `true`, SoLoud will never steal this voice when all voice slots are occupied. Use for
        /// critical audio (e.g. player death sounds) that must always play.
        bool isProtectVoice() const;

        /// Controls what SoLoud does when this voice becomes inaudible (volume reaches zero or the source
        /// is out of range).
        void setInaudibleBehavior(bool mustTick, bool kill);

        void setMinMaxDistance(float minDistance, float maxDistance);

        /// Distance thresholds used by the attenuationModel when `sound3D` is `true`.
        void setMinDistance(float minDistance);
        /// Distance thresholds used by the attenuationModel when `sound3D` is `true`.
        float getMinDistance() const;

        /// Distance thresholds used by the attenuationModel when `sound3D` is `true`.
        void setMaxDistance(float maxDistance);
        /// Distance thresholds used by the attenuationModel when `sound3D` is `true`.
        float getMaxDistance() const;

        /// Select the distance-attenuation algorithm for this 3D source. See SoundAttenuation for the
        /// available values.
        void setAttenuationModel(SoundAttenuation attenuationModel);
        /// Select the distance-attenuation algorithm for this 3D source. See SoundAttenuation for the
        /// available values.
        SoundAttenuation getAttenuationModel() const;

        /// Scales how aggressively the attenuation model reduces volume with distance. Higher values mean
        /// faster roll-off. The exact meaning depends on the attenuationModel in use.
        void setAttenuationRolloffFactor(float attenuationRolloffFactor);
        /// Scales how aggressively the attenuation model reduces volume with distance. Higher values mean
        /// faster roll-off. The exact meaning depends on the attenuationModel in use.
        float getAttenuationRolloffFactor() const;

        /// Controls the intensity of the Doppler pitch shift for this 3D source. `0.0` disables Doppler;
        /// `1.0` is physically accurate; values above `1.0` exaggerate the effect. Requires `sound3D` to be
        /// `true`.
        void setDopplerFactor(float dopplerFactor);
        /// Controls the intensity of the Doppler pitch shift for this 3D source. `0.0` disables Doppler;
        /// `1.0` is physically accurate; values above `1.0` exaggerate the effect. Requires `sound3D` to be
        /// `true`.
        float getDopplerFactor() const;
    };

}

#endif /* Sound_h */
