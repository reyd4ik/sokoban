#include "audio.hpp"
#include <raylib.h>
#include <filesystem>
#include <algorithm>
#include <string>

namespace fs = std::filesystem;

static float sfxVolume = 0.7f;
static float musicVolume = 0.4f;
static bool musicShouldPlay = false;

static bool audioInitialized = false;
static bool hasStep = false;
static bool hasPush = false;
static bool hasGoal = false;
static bool hasWin = false;
static bool hasMusic = false;

static Sound stepSound{};
static Sound pushSound{};
static Sound goalSound{};
static Sound winSound{};
static Music bgMusic{};

static std::string GetAssetsDir() {
#ifdef ASSETS_DIR
    return ASSETS_DIR;
#else
    return "assets";
#endif
}

static std::string FindAudioFile(const std::string& baseName) {
    std::string dir = GetAssetsDir();
    const char* extensions[] = { ".wav", ".ogg", ".mp3" };
    for (const char* ext : extensions) {
        fs::path candidate = fs::path(dir) / (baseName + ext);
        if (fs::exists(candidate) && fs::is_regular_file(candidate)) {
            return candidate.string();
        }
    }
    return "";
}

static bool TryLoadSound(const std::string& baseName, Sound& outSound) {
    std::string path = FindAudioFile(baseName);
    if (path.empty()) {
        return false;
    }
    outSound = LoadSound(path.c_str());
    return outSound.frameCount > 0;
}

static void ApplyVolumes() {
    if (hasStep) SetSoundVolume(stepSound, sfxVolume);
    if (hasPush) SetSoundVolume(pushSound, sfxVolume);
    if (hasGoal) SetSoundVolume(goalSound, sfxVolume);
    if (hasWin) SetSoundVolume(winSound, sfxVolume);
    if (hasMusic) SetMusicVolume(bgMusic, musicVolume);
}

void InitAudioSystem() {
    InitAudioDevice();
    audioInitialized = IsAudioDeviceReady();
    if (!audioInitialized) {
        return;
    }

    hasStep = TryLoadSound("step", stepSound);
    hasPush = TryLoadSound("push", pushSound);
    hasGoal = TryLoadSound("goal", goalSound);
    hasWin = TryLoadSound("win", winSound);

    std::string musicPath = FindAudioFile("music");
    if (!musicPath.empty()) {
        bgMusic = LoadMusicStream(musicPath.c_str());
        hasMusic = (bgMusic.ctxData != nullptr);
        if (hasMusic) {
            bgMusic.looping = true;
        }
    }

    ApplyVolumes();
}

void CloseAudioSystem() {
    if (!audioInitialized) {
        return;
    }
    if (hasStep) UnloadSound(stepSound);
    if (hasPush) UnloadSound(pushSound);
    if (hasGoal) UnloadSound(goalSound);
    if (hasWin) UnloadSound(winSound);
    if (hasMusic) {
        StopMusicStream(bgMusic);
        UnloadMusicStream(bgMusic);
    }
    CloseAudioDevice();
    audioInitialized = false;
}

void SetMusicPlaying(bool play) {
    musicShouldPlay = play;
    if (!audioInitialized || !hasMusic) {
        return;
    }
    if (play) {
        if (!IsMusicStreamPlaying(bgMusic)) {
            PlayMusicStream(bgMusic);
        }
    } else {
        if (IsMusicStreamPlaying(bgMusic)) {
            StopMusicStream(bgMusic);
        }
    }
}

void UpdateMusicPlayback() {
    if (audioInitialized && hasMusic && musicShouldPlay) {
        UpdateMusicStream(bgMusic);
    }
}

void PlaySfx(SoundEffect sfx) {
    if (!audioInitialized || sfxVolume <= 0.001f) {
        return;
    }
    switch (sfx) {
        case SoundEffect::STEP:
            if (hasStep) PlaySound(stepSound);
            break;
        case SoundEffect::PUSH:
            if (hasPush) PlaySound(pushSound);
            break;
        case SoundEffect::GOAL:
            if (hasGoal) PlaySound(goalSound);
            break;
        case SoundEffect::WIN:
            if (hasWin) PlaySound(winSound);
            break;
    }
}

void StopWinSfx() {
    if (audioInitialized && hasWin && IsSoundPlaying(winSound)) {
        StopSound(winSound);
    }
}

void SetSfxVolume(float volume) {
    sfxVolume = std::clamp(volume, 0.0f, 1.0f);
    ApplyVolumes();
}

float GetSfxVolume() {
    return sfxVolume;
}

void ChangeSfxVolume(float delta) {
    SetSfxVolume(sfxVolume + delta);
}

void SetMusicVolumeLevel(float volume) {
    musicVolume = std::clamp(volume, 0.0f, 1.0f);
    ApplyVolumes();
}

float GetMusicVolumeLevel() {
    return musicVolume;
}

void ChangeMusicVolume(float delta) {
    SetMusicVolumeLevel(musicVolume + delta);
}