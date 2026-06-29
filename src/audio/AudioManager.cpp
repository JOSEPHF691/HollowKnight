#include "audio/AudioManager.h"
#include "engine/ResourcePath.h"
#include <cstdio>

AudioManager::~AudioManager() {
    if (mInitialized) {
        Mix_CloseAudio();
        Mix_Quit();
    }
}

bool AudioManager::init() {
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 1024) < 0) {
        printf("Mix_OpenAudio failed: %s\n", Mix_GetError());
        return false;
    }
    Mix_AllocateChannels(8);
    mInitialized = true;
    return true;
}

Mix_Chunk* AudioManager::loadSound(const char* subpath) {
    char path[512];
    buildResourcePath(path, sizeof(path), subpath);
    Mix_Chunk* ch = Mix_LoadWAV(path);
    if (!ch) printf("Failed to load sound: %s\n", path);
    return ch;
}

void AudioManager::playSound(Mix_Chunk* chunk) {
    if (chunk) Mix_PlayChannel(-1, chunk, 0);
}
