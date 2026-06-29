#include "Enemy.h"
#include "world/Map.h"
#include "systems/PhysicsSystem.h"

static const AnimSet<EnemyAnim, 3> kEnemyAnimSet = {{
    4, 4, 2   // frameCounts: IDLE, WALK, HURT
}, {
    15, 8, 8  // frameDurations
}, {
    true, true, false  // loops
}};

void Enemy::initMelee(float sx, float sy, float pL, float pR, int eid) {
    x = sx; y = sy; patrolLeft = pL; patrolRight = pR; id = eid;
    width = EnemyMeleeConfig::WIDTH; height = EnemyMeleeConfig::HEIGHT;
    type = EnemyType::MELEE; hp = EnemyMeleeConfig::HP; maxHp = EnemyMeleeConfig::HP;
    alive = true; facing = Facing::LEFT;
    vx = -EnemyMeleeConfig::SPEED_PATROL; vy = 0;
    hurtTimer = 0; attackCooldown = 0; shootTimer = 0;
    mAnim.init(kEnemyAnimSet);
    mAnim.currentAnim = EnemyAnim::WALK;
}

void Enemy::initRanged(float sx, float sy, float pL, float pR, int eid) {
    x = sx; y = sy; patrolLeft = pL; patrolRight = pR; id = eid;
    width = EnemyMeleeConfig::WIDTH; height = EnemyMeleeConfig::HEIGHT;
    type = EnemyType::RANGED; hp = EnemyRangedConfig::HP; maxHp = EnemyRangedConfig::HP;
    alive = true; facing = Facing::LEFT;
    vx = -EnemyRangedConfig::SPEED_PATROL; vy = 0;
    hurtTimer = 0; attackCooldown = 0; shootTimer = EnemyRangedConfig::SHOOT_COOLDOWN;
    mAnim.init(kEnemyAnimSet);
    mAnim.currentAnim = EnemyAnim::WALK;
}

void Enemy::takeDamage(int dmg) {
    if (!alive || hurtTimer > 0) return;
    hp -= dmg;
    hurtTimer = EnemyConfig::HURT_COOLDOWN;
    if (hp <= 0) { hp = 0; alive = false; }
    vy = EnemyConfig::KNOCKBACK_V;
}

void Enemy::updateAnim() {
    EnemyAnim target;
    if (hurtTimer > EnemyConfig::HURT_COOLDOWN - 12) target = EnemyAnim::HURT;
    else if (vx != 0) target = EnemyAnim::WALK;
    else target = EnemyAnim::IDLE;

    mAnim.setAnim(target);
    mAnim.tick();

    if (mAnim.currentAnim == EnemyAnim::HURT && hurtTimer <= EnemyConfig::HURT_COOLDOWN - 15) {
        mAnim.currentAnim = EnemyAnim::IDLE;
        mAnim.animFrame = 0;
    }
}

void Enemy::update(const Map& map, float playerX, float playerY,
                   std::vector<Projectile>& projectiles) {
    if (!alive) return;

    if (hurtTimer > 0) --hurtTimer;
    if (attackCooldown > 0) --attackCooldown;
    if (shootTimer > 0) --shootTimer;

    float detectRange = (type == EnemyType::MELEE) ? EnemyMeleeConfig::DETECT_RANGE : EnemyRangedConfig::DETECT_RANGE;
    float dist = SDL_fabsf(x - playerX);
    bool playerNear = dist < detectRange;
    bool playerAbove = playerY < y - 50;

    if (type == EnemyType::MELEE) {
        if (playerNear && !playerAbove) {
            float spd = EnemyMeleeConfig::SPEED_CHASE;
            if (playerX < x) { vx = -spd; facing = Facing::LEFT; }
            else             { vx =  spd; facing = Facing::RIGHT; }
        } else {
            float spd = EnemyMeleeConfig::SPEED_PATROL;
            if (facing == Facing::LEFT) {
                vx = -spd;
                if (x <= patrolLeft) { facing = Facing::RIGHT; vx = spd; }
            } else {
                vx = spd;
                if (x >= patrolRight) { facing = Facing::LEFT; vx = -spd; }
            }
        }
    } else {
        if (playerNear) {
            vx = 0;
            facing = (playerX < x) ? Facing::LEFT : Facing::RIGHT;
            if (shootTimer <= 0) {
                shootTimer = EnemyRangedConfig::SHOOT_COOLDOWN;
                Projectile p;
                p.size = EnemyRangedConfig::PROJECTILE_SIZE; p.damage = EnemyRangedConfig::DAMAGE;
                p.lifetime = 120; p.owner = ProjectileOwner::ENEMY;
                p.x = x + EnemyMeleeConfig::WIDTH / 2 - EnemyRangedConfig::PROJECTILE_SIZE / 2;
                p.y = y + EnemyMeleeConfig::HEIGHT / 2 - EnemyRangedConfig::PROJECTILE_SIZE / 2;
                p.vx = (facing == Facing::RIGHT) ? EnemyRangedConfig::PROJECTILE_SPEED : -EnemyRangedConfig::PROJECTILE_SPEED;
                p.vy = 0;
                projectiles.push_back(p);
            }
        } else {
            float spd = EnemyRangedConfig::SPEED_PATROL;
            if (facing == Facing::LEFT) {
                vx = -spd;
                if (x <= patrolLeft) { facing = Facing::RIGHT; vx = spd; }
            } else {
                vx = spd;
                if (x >= patrolRight) { facing = Facing::LEFT; vx = -spd; }
            }
        }
    }

    // Physics
    PhysicsSystem::applyGravity(*this);
    float oldVx = vx;
    PhysicsSystem::moveAndCollide(map, *this);

    // Enemy-specific: flip direction on horizontal collision
    if (oldVx != 0 && vx == 0) {
        float spd = (type == EnemyType::MELEE) ? EnemyMeleeConfig::SPEED_PATROL : EnemyRangedConfig::SPEED_PATROL;
        facing = (facing == Facing::LEFT) ? Facing::RIGHT : Facing::LEFT;
        vx = (facing == Facing::LEFT) ? -spd : spd;
    }
    updateAnim();
}

void Enemy::render(SDL_Renderer* renderer, const SDL_Rect& cam,
                   const SpriteManager* sprites) const {
    if (!alive || !sprites) return;

    bool melee = (type == EnemyType::MELEE);
    SDL_Texture* tex = sprites->getEnemyTex(melee, mAnim.currentAnim, mAnim.animFrame, facing == Facing::RIGHT);
    if (!tex) return;

    constexpr float SPR_W = 40, SPR_H = 48;
    SDL_FRect dst = {
        x - cam.x - (SPR_W - EnemyMeleeConfig::WIDTH) / 2,
        y - cam.y - (SPR_H - EnemyMeleeConfig::HEIGHT) + 2,
        SPR_W, SPR_H
    };

    if (hurtTimer > 0) {
        SDL_SetTextureColorMod(tex, 255, 200, 200);
    } else {
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    }

    SDL_RenderCopyF(renderer, tex, nullptr, &dst);

    if (hurtTimer > 0 || hp < maxHp) {
        float bw = EnemyMeleeConfig::WIDTH, bh = 4;
        float bx = x - cam.x, by = y - cam.y - 8;
        SDL_FRect bg = { bx, by, bw, bh };
        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderFillRectF(renderer, &bg);
        float ratio = (float)hp / maxHp;
        SDL_SetRenderDrawColor(renderer, 220, 40, 40, 255);
        SDL_FRect fg = { bx, by, bw * ratio, bh };
        SDL_RenderFillRectF(renderer, &fg);
    }
}
