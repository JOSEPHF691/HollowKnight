#pragma once
#include "core/Config.h"
#include <vector>

class Map;
class SpriteManager;

class ProjectileSystem {
public:
    void update(std::vector<Projectile>& projs, const Map& map);
    void render(SDL_Renderer* renderer, const SDL_Rect& camera,
                const std::vector<Projectile>& projs, const SpriteManager* sprites) const;
};
