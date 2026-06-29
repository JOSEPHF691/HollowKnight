#pragma once
#include "core/Config.h"
#include "core/Entity.h"
#include "core/InputManager.h"
#include "core/AnimationComponent.h"
#include "render/SpriteManager.h"
#include <vector>

class Map;

class Player : public Entity {
public:
    Player();

    void handleInput(const InputManager& input);
    void update(const Map& map, std::vector<Projectile>& projectiles);
    void render(SDL_Renderer* renderer, const SDL_Rect& camera, const SpriteManager* sprites) const;
    void takeDamage(int damage) override;
    void gainSoul(int amount);
    void respawn();

    SDL_FRect getRect() const override { return { x, y, PlayerConfig::WIDTH, PlayerConfig::HEIGHT }; }
    SDL_FRect getNailHitbox() const;
    bool isAttacking() const { return attackTimer > 0; }
    bool isInvincible() const { return invincibilityTimer > 0; }
    int getHP() const { return hp; }
    int getMaxHP() const { return PlayerConfig::MAX_HP; }
    int getSoul() const { return soul; }
    int getMaxSoul() const { return PlayerConfig::MAX_SOUL; }
    float getX() const { return x; }
    float getY() const { return y; }
    Facing getFacing() const override { return facing; }
    LookDir getLookDir() const { return lookDir; }
    bool isAlive() const override { return hp > 0; }
    int getEntityId() const override { return 0; }

    void resetHitsThisAttack();
    bool hasHitEnemy(int enemyId) const;
    void markEnemyHit(int enemyId);

private:
    Facing facing = Facing::RIGHT;
    LookDir lookDir = LookDir::HORIZONTAL;

    int hp = PlayerConfig::MAX_HP;
    int soul = 0;

    int attackTimer = 0;
    int attackCooldown = 0;
    Facing attackFacing = Facing::RIGHT;
    LookDir attackLookDir = LookDir::HORIZONTAL;
    std::vector<int> hitEnemyIds;

    bool onLadder = false;
    bool nearLadder = false;
    bool jumpHeld = false;
    bool wallClingAllowed = true;
    int wallClingCooldown = 0;
    bool skillRequested = false;
    bool doubleJumped = false;
    bool inputLeft = false;
    bool inputRight = false;
    int soulPassiveTimer = 0;
    int coyoteTimer = 0;
    int jumpBufferTimer = 0;

    // Animation state
    AnimationComponent<PlayerAnim, 14> mAnim;
    int landTimer = 0;
    int wallJumpTimer = 0;

    void handleTileCollisions(const Map& map);
    void startAttack();
    void startSkill(std::vector<Projectile>& projectiles);
    void updateAnimation();
};
