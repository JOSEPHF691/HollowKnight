#include "systems/PhysicsSystem.h"
#include "world/Map.h"
#include "core/Entity.h"

void PhysicsSystem::applyGravity(Entity& e) {
    if (!e.onGround) {
        e.vy += PlayerConfig::GRAVITY;
        if (e.vy > PlayerConfig::MAX_FALL_SPEED) e.vy = PlayerConfig::MAX_FALL_SPEED;
    }
}

void PhysicsSystem::moveAndCollide(const Map& map, Entity& e) {
    SDL_FRect rect = e.getRect();

    // ---- Horizontal ----
    rect.x += e.vx;
    SDL_FRect overlap;
    if (map.collideSolid(rect, overlap) && overlap.x > 0.001f) {
        if (e.vx > 0) rect.x -= overlap.x;
        else          rect.x += overlap.x;
        e.vx = 0;
    }

    // ---- Vertical ----
    float prevBottom = rect.y + rect.h;
    rect.y += e.vy;
    SDL_FRect vOverlap;
    if (map.collideSolid(rect, vOverlap) && vOverlap.y > 0.001f) {
        if (e.vy > 0) { rect.y -= vOverlap.y; e.vy = 0; e.onGround = true; e.onWall = false; }
        else          { rect.y += vOverlap.y; e.vy = 0; }
    } else if (e.vy >= 0) {
        float feetY = rect.y + rect.h;
        if (map.isSolid(rect.x + 2, feetY) || map.isSolid(rect.x + rect.w - 2, feetY) ||
            map.isPlatform(rect.x + 2, feetY) || map.isPlatform(rect.x + rect.w - 2, feetY))
            e.onGround = true;
        else
            e.onGround = false;
    } else {
        e.onGround = false;
    }

    // ---- One-way platforms ----
    if (!e.onGround && e.vy >= 0) {
        SDL_FRect pOverlap;
        if (map.collidePlatform(rect, prevBottom, pOverlap)) {
            rect.y -= pOverlap.y; e.vy = 0; e.onGround = true; e.onWall = false;
        }
    }

    e.x = rect.x; e.y = rect.y;
}
