#include "render/Camera.h"
#include <algorithm>

void Camera::update(float playerCenterX, float playerCenterY) {
    targetX = playerCenterX - WindowConfig::WIDTH / 2.0f;
    targetY = playerCenterY - WindowConfig::HEIGHT / 2.0f;

    if (targetX < 0) targetX = 0;
    if (targetY < 0) targetY = 0;
    if (targetX > MapConfig::WIDTH  - WindowConfig::WIDTH)  targetX = (float)(MapConfig::WIDTH  - WindowConfig::WIDTH);
    if (targetY > MapConfig::HEIGHT - WindowConfig::HEIGHT) targetY = (float)(MapConfig::HEIGHT - WindowConfig::HEIGHT);

    float lerpSpeed = 0.12f;
    x += (targetX - x) * lerpSpeed;
    y += (targetY - y) * lerpSpeed;
}

SDL_Rect Camera::getViewRect() const {
    return { (int)x, (int)y, WindowConfig::WIDTH, WindowConfig::HEIGHT };
}
