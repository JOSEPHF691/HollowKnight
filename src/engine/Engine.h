#pragma once
#include "core/Config.h"

class Engine {
public:
    Engine();
    ~Engine();

    bool init();

    SDL_Renderer* renderer() const { return mRenderer; }
    SDL_Window*   window()   const { return mWindow; }

private:
    SDL_Window*   mWindow = nullptr;
    SDL_Renderer* mRenderer = nullptr;
};
