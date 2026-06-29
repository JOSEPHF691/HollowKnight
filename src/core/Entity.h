#pragma once
#include "core/Config.h"

class Entity {
public:
    virtual ~Entity() = default;

    virtual SDL_FRect getRect() const = 0;
    virtual Facing getFacing() const = 0;
    virtual bool isAlive() const = 0;
    virtual int getEntityId() const = 0;
    virtual void takeDamage(int damage) = 0;

    float x = 0, y = 0;
    float vx = 0, vy = 0;
    float width = 0, height = 0;
    bool onGround = false;
    bool onWall = false;
    int wallSide = 0;
    int invincibilityTimer = 0;
};
