#pragma once
#include "core/Config.h"

class Map;
class Entity;

class PhysicsSystem {
public:
    // Apply gravity to entity.vy, capping at MAX_FALL_SPEED
    static void applyGravity(Entity& e);

    // Full collision step: resolve X movement, Y movement, and one-way platforms.
    // Sets entity.onGround.  Caller should handle wall-cling / ladder / AI after.
    // prevBottom = entity rect bottom BEFORE vertical movement (for platform check).
    static void moveAndCollide(const Map& map, Entity& e);
};
