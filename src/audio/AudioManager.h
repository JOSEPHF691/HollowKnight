#pragma once
#include <SDL_mixer.h>

class AudioManager {
public:
    AudioManager() = default;
    ~AudioManager();

    bool init();
    Mix_Chunk* loadSound(const char* subpath);
    void playSound(Mix_Chunk* chunk);

private:
    bool mInitialized = false;
};
