#pragma once
#include "core/Config.h"

struct Camera {
    float x = 0, y = 0;
    float targetX = 0, targetY = 0;

    void update(float playerCenterX, float playerCenterY);
    SDL_Rect getViewRect() const;
};
