#include "engine/Engine.h"
#include <SDL_image.h>
#include <cstdio>

Engine::Engine() = default;

Engine::~Engine() {
    if (mRenderer) SDL_DestroyRenderer(mRenderer);
    if (mWindow)   SDL_DestroyWindow(mWindow);
    SDL_Quit();
}

bool Engine::init() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL init failed: %s\n", SDL_GetError());
        return false;
    }
    IMG_Init(IMG_INIT_PNG);

    mWindow = SDL_CreateWindow("Hollow Knight - Mini",
                               SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               WindowConfig::WIDTH, WindowConfig::HEIGHT,
                               SDL_WINDOW_SHOWN);
    if (!mWindow) {
        printf("Window creation failed: %s\n", SDL_GetError());
        return false;
    }

    mRenderer = SDL_CreateRenderer(mWindow, -1,
                                   SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!mRenderer) {
        printf("Renderer creation failed: %s\n", SDL_GetError());
        return false;
    }

    return true;
}
