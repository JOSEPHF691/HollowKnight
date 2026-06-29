#pragma once
#include "core/Config.h"
#include "core/Entity.h"
#include "core/AnimationComponent.h"
#include "render/SpriteManager.h"
#include <vector>

class Map;

enum class EnemyType { MELEE, RANGED };

struct Enemy : public Entity {
    int hp = 1;
    int maxHp = 1;
    EnemyType type = EnemyType::MELEE;
    Facing facing = Facing::LEFT;

    float patrolLeft = 0, patrolRight = 0;

    int hurtTimer = 0;
    int attackCooldown = 0;
    int shootTimer = 0;

    bool alive = true;
    int id = 0;

    // Animation
    AnimationComponent<EnemyAnim, 3> mAnim;

    SDL_FRect getRect() const override { return { x, y, EnemyMeleeConfig::WIDTH, EnemyMeleeConfig::HEIGHT }; }
    Facing getFacing() const override { return facing; }
    bool isAlive() const override { return alive; }
    int getEntityId() const override { return id; }

    void initMelee(float sx, float sy, float pL, float pR, int eid);
    void initRanged(float sx, float sy, float pL, float pR, int eid);
    void update(const Map& map, float px, float py, std::vector<Projectile>& projectiles);
    void render(SDL_Renderer* r, const SDL_Rect& cam, const SpriteManager* sprites) const;
    void takeDamage(int dmg) override;

private:
    void updateAnim();
};
