#include "systems/ProjectileSystem.h"
#include "world/Map.h"
#include "render/SpriteManager.h"
#include <algorithm>

void ProjectileSystem::update(std::vector<Projectile>& projs, const Map& map) {
    for (auto& p : projs) {
        if (p.lifetime <= 0) continue;
        p.x += p.vx;
        p.y += p.vy;
        --p.lifetime;

        SDL_FRect pr = { p.x, p.y, (float)p.size, (float)p.size };
        SDL_FRect dummy;
        if (map.collideSolid(pr, dummy)) p.lifetime = 0;
        if (p.x < -p.size || p.x > MapConfig::WIDTH + p.size ||
            p.y < -p.size || p.y > MapConfig::HEIGHT + p.size)
            p.lifetime = 0;
    }
    projs.erase(std::remove_if(projs.begin(), projs.end(),
        [](const Projectile& p) { return p.lifetime <= 0; }), projs.end());
}

void ProjectileSystem::render(SDL_Renderer* renderer, const SDL_Rect& camera,
                               const std::vector<Projectile>& projs,
                               const SpriteManager* sprites) const {
    for (const auto& p : projs) {
        if (p.lifetime <= 0) continue;
        if (p.owner == ProjectileOwner::PLAYER) {
            SDL_FRect dst = { p.x - camera.x - 6, p.y - camera.y - 6, 20, 20 };
            SDL_RenderCopyF(renderer, sprites->getProjectileTex(ProjectileOwner::PLAYER), nullptr, &dst);
        } else {
            SDL_FRect dst = { p.x - camera.x - 4, p.y - camera.y - 4, 16, 16 };
            SDL_RenderCopyF(renderer, sprites->getProjectileTex(ProjectileOwner::ENEMY), nullptr, &dst);
        }
    }
}
