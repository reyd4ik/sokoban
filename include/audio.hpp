#pragma once

enum class SoundEffect {
    STEP,
    PUSH,
    GOAL,
    WIN
};

void InitAudioSystem();
void CloseAudioSystem();
void UpdateMusicPlayback();

void PlaySfx(SoundEffect sfx);
void StopWinSfx();

void SetMusicPlaying(bool play);

void SetSfxVolume(float volume);
float GetSfxVolume();
void ChangeSfxVolume(float delta);

void SetMusicVolumeLevel(float volume);
float GetMusicVolumeLevel();
void ChangeMusicVolume(float delta);