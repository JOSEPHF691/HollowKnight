#pragma once
#include <SDL.h>

class Player;

class UIRenderer {
public:
    void render(SDL_Renderer* renderer, const Player& player);
};
