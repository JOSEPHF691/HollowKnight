#include "Player.h"
#include "world/Map.h"
#include "systems/PhysicsSystem.h"

static const AnimSet<PlayerAnim, 14> kPlayerAnimSet = {{
    // frameCounts
    9, 8, 9, 3, 3, 3, 5, 5, 5, 4, 4, 4, 3, 3
}, {
    // frameDurations
    10, 8, 8, 10, 1, 10, 3, 4, 4, 6, 8, 8, 6, 6
}, {
    // loops
    true, true, false, true, true, true, false, false, false, false, false, false, false, false
}};

Player::Player() {
    x = 80.0f;
    y = (MapConfig::ROWS - 5) * MapConfig::TILE_SIZE - PlayerConfig::HEIGHT;
    vx = 0;
    vy = 0;
    width = PlayerConfig::WIDTH;
    height = PlayerConfig::HEIGHT;
    hp = PlayerConfig::MAX_HP;
    soul = 0;
    invincibilityTimer = 60;
    mAnim.init(kPlayerAnimSet);
}

void Player::respawn() {
    x = 80.0f;
    y = (MapConfig::ROWS - 5) * MapConfig::TILE_SIZE - PlayerConfig::HEIGHT;
    vx = 0; vy = 0;
    hp = PlayerConfig::MAX_HP;
    soul = 0;
    invincibilityTimer = 60;
    attackTimer = 0;
    attackCooldown = 0;
    attackFacing = Facing::RIGHT;
    attackLookDir = LookDir::HORIZONTAL;
    facing = Facing::RIGHT;
    lookDir = LookDir::HORIZONTAL;
    wallSide = 0;
    onGround = false;
    onWall = false;
    onLadder = false;
    skillRequested = false;
    doubleJumped = false;
    hitEnemyIds.clear();
    mAnim.reset();
    mAnim.currentAnim = PlayerAnim::IDLE;
    wallJumpTimer = 0;
    landTimer = 0;
}

void Player::handleInput(const InputManager& input) {
    lookDir = input.getLookDir();

    inputLeft  = input.isHeld(GameAction::MOVE_LEFT);
    inputRight = input.isHeld(GameAction::MOVE_RIGHT);
    bool up    = input.isHeld(GameAction::LOOK_UP);
    bool down  = input.isHeld(GameAction::LOOK_DOWN);
    bool jumpPressed  = input.isPressed(GameAction::JUMP);
    bool attackPressed = input.isPressed(GameAction::ATTACK);
    bool skillPressed  = input.isPressed(GameAction::SKILL);

    if (nearLadder && jumpPressed && !jumpHeld) {
        jumpHeld = true;
        if (onLadder) {
            onLadder = false;
        } else {
            onLadder = true;
            vx = 0; vy = 0;
        }
    }
    if (!jumpPressed) jumpHeld = false;

    if (onLadder) {
        vx = 0; vy = 0;
        if (up)   vy = -PlayerConfig::CLIMB_SPEED;
        if (down) vy =  PlayerConfig::CLIMB_SPEED;
        return;
    }

    vx = 0;
    if (inputLeft)  { vx = -PlayerConfig::WALK_SPEED; facing = Facing::LEFT; }
    if (inputRight) { vx =  PlayerConfig::WALK_SPEED; facing = Facing::RIGHT; }

    if (jumpPressed && !jumpHeld) {
        jumpHeld = true;
        if (onGround || coyoteTimer > 0) {
            vy = PlayerConfig::JUMP_VELOCITY;
            onGround = false;
            coyoteTimer = 0;
            doubleJumped = false;
        } else if (onWall) {
            vy = PlayerConfig::WALL_JUMP_V;
            vx = (wallSide > 0) ? -PlayerConfig::WALL_JUMP_H : PlayerConfig::WALL_JUMP_H;
            facing = (wallSide > 0) ? Facing::LEFT : Facing::RIGHT;
            onWall = false;
            wallClingCooldown = PlayerConfig::WALL_CLING_COOLDOWN;
            wallJumpTimer = 12;
        } else if (!doubleJumped) {
            vy = PlayerConfig::JUMP_VELOCITY;
            doubleJumped = true;
        } else {
            jumpBufferTimer = PlayerConfig::JUMP_BUFFER;
        }
    }
    if (!jumpPressed) jumpHeld = false;
    if (!jumpPressed && vy < -4.0f) vy = -4.0f;

    if (attackPressed && attackCooldown <= 0 && attackTimer <= 0) startAttack();
    if (skillPressed) skillRequested = true;
}

void Player::update(const Map& map, std::vector<Projectile>& projectiles) {
    if (invincibilityTimer > 0) --invincibilityTimer;
    if (attackTimer > 0)       --attackTimer;
    if (attackCooldown > 0)    --attackCooldown;
    if (wallClingCooldown > 0) --wallClingCooldown;

    if (attackTimer == 0 && !hitEnemyIds.empty()) hitEnemyIds.clear();

    if (skillRequested) {
        skillRequested = false;
        if (soul >= PlayerConfig::SOUL_COST_SKILL) startSkill(projectiles);
    }

    if (soul < PlayerConfig::MAX_SOUL) {
        ++soulPassiveTimer;
        if (soulPassiveTimer >= PlayerConfig::SOUL_PASSIVE_INTERVAL) {
            soulPassiveTimer = 0;
            ++soul;
        }
    } else {
        soulPassiveTimer = 0;
    }

    if (onGround) {
        coyoteTimer = PlayerConfig::COYOTE_TIME;
        if (jumpBufferTimer > 0) {
            vy = PlayerConfig::JUMP_VELOCITY;
            onGround = false;
            jumpBufferTimer = 0;
            coyoteTimer = 0;
        }
    } else {
        if (coyoteTimer > 0) --coyoteTimer;
    }
    if (jumpBufferTimer > 0) --jumpBufferTimer;

    if (!onLadder) PhysicsSystem::applyGravity(*this);
    handleTileCollisions(map);
    updateAnimation();
}

void Player::handleTileCollisions(const Map& map) {
    bool wasAirborne = !onGround;

    PhysicsSystem::moveAndCollide(map, *this);

    if (wasAirborne && onGround) {
        landTimer = 18;
        doubleJumped = false;
    }

    // Wall cling detection (Player-specific)
    onWall = false;
    wallSide = 0;
    if (!onGround && wallClingCooldown <= 0) {
        SDL_FRect rect = getRect();
        float cy = rect.y + rect.h / 2;
        bool nearLeft  = map.isClimbableWall(rect.x - 2, cy);
        bool nearRight = map.isClimbableWall(rect.x + rect.w + 2, cy);
        if (nearLeft) {
            onWall = true;
            wallSide = -1;
        } else if (nearRight) {
            onWall = true;
            wallSide = 1;
        }
        if (onWall && vy > PlayerConfig::WALL_SLIDE_SPEED)
            vy = PlayerConfig::WALL_SLIDE_SPEED;
    }

    // Ladder detection (Player-specific)
    nearLadder = map.overlapsLadder(getRect());
    if (onLadder && !nearLadder) onLadder = false;
}

// ---- ATTACK ----
void Player::startAttack() {
    attackTimer = PlayerConfig::ATTACK_DURATION;
    attackCooldown = PlayerConfig::ATTACK_DURATION + PlayerConfig::ATTACK_COOLDOWN;
    attackFacing = facing;
    attackLookDir = lookDir;
    hitEnemyIds.clear();
}

SDL_FRect Player::getNailHitbox() const {
    SDL_FRect body = getRect();
    float cx = body.x + body.w / 2, cy = body.y + body.h / 2;
    switch (attackLookDir) {
        case LookDir::UP:
            return { cx - PlayerConfig::ATTACK_HITBOX_W / 2.0f, body.y - PlayerConfig::ATTACK_RANGE,
                     (float)PlayerConfig::ATTACK_HITBOX_W, PlayerConfig::ATTACK_RANGE };
        case LookDir::DOWN:
            return { cx - PlayerConfig::ATTACK_HITBOX_W / 2.0f, body.y + body.h,
                     (float)PlayerConfig::ATTACK_HITBOX_W, PlayerConfig::ATTACK_RANGE };
        default:
            if (attackFacing == Facing::RIGHT)
                return { body.x + body.w, body.y, PlayerConfig::ATTACK_RANGE, (float)PlayerConfig::ATTACK_HITBOX_H };
            else
                return { body.x - PlayerConfig::ATTACK_RANGE, body.y, PlayerConfig::ATTACK_RANGE, (float)PlayerConfig::ATTACK_HITBOX_H };
    }
}

void Player::startSkill(std::vector<Projectile>& projectiles) {
    if (soul < PlayerConfig::SOUL_COST_SKILL) return;
    soul -= PlayerConfig::SOUL_COST_SKILL;

    SDL_FRect body = getRect();
    Projectile p;
    p.size = PlayerConfig::SKILL_SIZE; p.damage = PlayerConfig::SKILL_DAMAGE;
    p.lifetime = PlayerConfig::SKILL_LIFETIME; p.owner = ProjectileOwner::PLAYER;

    float cx = body.x + body.w / 2 - PlayerConfig::SKILL_SIZE / 2;
    float cy = body.y + body.h / 2 - PlayerConfig::SKILL_SIZE / 2;

    switch (lookDir) {
        case LookDir::UP:
            p.x = cx; p.y = body.y - PlayerConfig::SKILL_SIZE;
            p.vx = 0; p.vy = -PlayerConfig::SKILL_SPEED; break;
        case LookDir::DOWN:
            p.x = cx; p.y = body.y + body.h;
            p.vx = 0; p.vy = PlayerConfig::SKILL_SPEED; break;
        default:
            p.y = cy;
            if (facing == Facing::RIGHT) {
                p.x = body.x + body.w; p.vx = PlayerConfig::SKILL_SPEED; p.vy = 0;
            } else {
                p.x = body.x - PlayerConfig::SKILL_SIZE; p.vx = -PlayerConfig::SKILL_SPEED; p.vy = 0;
            }
            break;
    }
    projectiles.push_back(p);
}

// ---- DAMAGE ----
void Player::takeDamage(int damage) {
    if (invincibilityTimer > 0 || damage <= 0) return;
    hp -= damage;
    if (hp < 0) hp = 0;
    invincibilityTimer = PlayerConfig::INVINCIBILITY_FRAMES;
    vy = PlayerConfig::KNOCKBACK_V;
    vx = (facing == Facing::RIGHT) ? -PlayerConfig::KNOCKBACK_H : PlayerConfig::KNOCKBACK_H;
    onGround = false; onWall = false;
}

void Player::gainSoul(int amount) {
    soul += amount;
    if (soul > PlayerConfig::MAX_SOUL) soul = PlayerConfig::MAX_SOUL;
}

void Player::resetHitsThisAttack() { hitEnemyIds.clear(); }
bool Player::hasHitEnemy(int enemyId) const {
    for (int id : hitEnemyIds) if (id == enemyId) return true;
    return false;
}
void Player::markEnemyHit(int enemyId) { hitEnemyIds.push_back(enemyId); }

// ---- ANIMATION ----
void Player::updateAnimation() {
    PlayerAnim target = PlayerAnim::IDLE;

    if (landTimer > 0) {
        target = PlayerAnim::LAND;
        --landTimer;
    } else if (invincibilityTimer > PlayerConfig::INVINCIBILITY_FRAMES - 15) {
        target = PlayerAnim::HURT;
    } else if (attackTimer > 0) {
        switch (attackLookDir) {
            case LookDir::UP:   target = PlayerAnim::ATTACK_U; break;
            case LookDir::DOWN: target = PlayerAnim::ATTACK_D; break;
            default:            target = PlayerAnim::ATTACK_H; break;
        }
    } else if (onLadder) {
        target = PlayerAnim::CLIMB;
    } else if (onWall) {
        target = PlayerAnim::WALL_SLIDE;
    } else if (wallJumpTimer > 0) {
        target = PlayerAnim::WALL_JUMP;
        --wallJumpTimer;
    } else if (!onGround && vy <= 1.5f) {
        target = doubleJumped ? PlayerAnim::DOUBLE_JUMP : PlayerAnim::JUMP;
    } else if (!onGround) {
        target = PlayerAnim::FALL;
    } else if (onGround && vx != 0) {
        target = PlayerAnim::WALK;
    } else if (onGround) {
        target = PlayerAnim::IDLE;
    }

    mAnim.setAnim(target);
    mAnim.tick();

    // HURT → IDLE transition when invincibility nearly done
    if (mAnim.currentAnim == PlayerAnim::HURT && mAnim.animFrame >= 3) {
        if (invincibilityTimer <= PlayerConfig::INVINCIBILITY_FRAMES - 20) {
            mAnim.currentAnim = PlayerAnim::IDLE;
            mAnim.animFrame = 0;
        }
    }
}

// ---- RENDER ----
void Player::render(SDL_Renderer* renderer, const SDL_Rect& camera,
                    const SpriteManager* sprites) const {
    if (!sprites) return;

    bool blinkOff = (invincibilityTimer > 0 && (invincibilityTimer / 4) % 2 == 0);
    if (blinkOff) return;

    SDL_Texture* tex = sprites->getPlayerTex(mAnim.currentAnim, mAnim.animFrame, facing == Facing::RIGHT);
    if (!tex) return;

    constexpr float SPR_W = 36, SPR_H = 72;
    SDL_FRect dst = {
        x - camera.x - (SPR_W - PlayerConfig::WIDTH) / 2,
        y - camera.y - (SPR_H - PlayerConfig::HEIGHT),
        SPR_W, SPR_H
    };

    if (invincibilityTimer > 0) {
        SDL_SetTextureColorMod(tex, 255, 200, 200);
    } else {
        SDL_SetTextureColorMod(tex, 255, 255, 255);
    }

    SDL_RenderCopyF(renderer, tex, nullptr, &dst);

    if (attackTimer > 0 && sprites) {
        int slashIdx = (attackTimer > PlayerConfig::ATTACK_DURATION / 2) ? 1 : 0;
        SDL_Texture* slashTex = nullptr;

        switch (attackLookDir) {
            case LookDir::UP:    slashTex = sprites->getSlashTex(LookDir::UP, slashIdx); break;
            case LookDir::DOWN:  slashTex = sprites->getSlashTex(LookDir::DOWN, slashIdx); break;
            default:             slashTex = sprites->getSlashTex(LookDir::HORIZONTAL, slashIdx); break;
        }

        if (slashTex) {
            int sw, sh;
            SDL_QueryTexture(slashTex, nullptr, nullptr, &sw, &sh);
            SDL_FRect nailHb = getNailHitbox();
            SDL_FRect sDst = {
                nailHb.x - camera.x + (nailHb.w - sw) / 2.0f,
                nailHb.y - camera.y + (nailHb.h - sh) / 2.0f,
                (float)sw, (float)sh
            };
            SDL_RendererFlip flip = SDL_FLIP_NONE;
            if (attackLookDir == LookDir::HORIZONTAL && attackFacing == Facing::RIGHT)
                flip = SDL_FLIP_HORIZONTAL;
            SDL_SetTextureBlendMode(slashTex, SDL_BLENDMODE_ADD);
            SDL_SetTextureAlphaMod(slashTex, 220);
            SDL_RenderCopyExF(renderer, slashTex, nullptr, &sDst, 0, nullptr, flip);
            SDL_SetTextureAlphaMod(slashTex, 255);
        }
    }
}
