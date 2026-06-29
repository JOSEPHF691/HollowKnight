#pragma once
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include <vector>

// ============================================================
// Window / Timing
// ============================================================
namespace WindowConfig {
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;
    constexpr int FPS = 60;
    constexpr int FRAME_DELAY = 1000 / FPS;
}

// ============================================================
// Map
// ============================================================
namespace MapConfig {
    constexpr int TILE_SIZE = 32;
    constexpr int COLS = 60;
    constexpr int ROWS = 35;
    constexpr int WIDTH = COLS * TILE_SIZE;   // 1920
    constexpr int HEIGHT = ROWS * TILE_SIZE;   // 1120
}

// ============================================================
// Tile types
// ============================================================
enum class TileType : char {
    EMPTY    = '.',
    SOLID    = '#',
    PLATFORM = '=',
    LADDER   = '|',
    WALL_CLIMB = 'W'
};

// ============================================================
// Directions
// ============================================================
enum class Facing { LEFT, RIGHT };
enum class LookDir { HORIZONTAL, UP, DOWN };

// ============================================================
// Player
// ============================================================
namespace PlayerConfig {
    constexpr float WIDTH = 28.0f;
    constexpr float HEIGHT = 38.0f;
    constexpr float WALK_SPEED = 3.5f;
    constexpr float RUN_SPEED = 6.0f;
    constexpr float JUMP_VELOCITY = -37.5f;
    constexpr float WALL_SLIDE_SPEED = 1.5f;
    constexpr float WALL_JUMP_H = 14.0f;
    constexpr float WALL_JUMP_V = -21.0f;
    constexpr float CLIMB_SPEED = 2.5f;
    constexpr float GRAVITY = 0.28f;
    constexpr float MAX_FALL_SPEED = 9.0f;
    constexpr int WALL_CLING_COOLDOWN = 12;
    constexpr int COYOTE_TIME = 6;
    constexpr int JUMP_BUFFER = 6;

    constexpr int MAX_HP = 5;
    constexpr int MAX_SOUL = 99;
    constexpr int SOUL_PER_HIT = 11;
    constexpr int SOUL_COST_SKILL = 33;
    constexpr int SOUL_PASSIVE_INTERVAL = 120;
    constexpr int INVINCIBILITY_FRAMES = 90;
    constexpr int ATTACK_DURATION = 15;
    constexpr int ATTACK_COOLDOWN = 10;
    constexpr int NAIL_DAMAGE = 1;
    constexpr float ATTACK_RANGE = 36.0f;
    constexpr int ATTACK_HITBOX_W = 40;
    constexpr int ATTACK_HITBOX_H = 38;
    constexpr float KNOCKBACK_H = 6.0f;
    constexpr float KNOCKBACK_V = -6.0f;

    // Skill projectile
    constexpr float SKILL_SPEED = 7.0f;
    constexpr int SKILL_DAMAGE = 2;
    constexpr int SKILL_LIFETIME = 90;
    constexpr int SKILL_SIZE = 16;
}

// ============================================================
// Enemy — Melee
// ============================================================
namespace EnemyMeleeConfig {
    constexpr float WIDTH = 30.0f;
    constexpr float HEIGHT = 36.0f;
    constexpr int HP = 3;
    constexpr float SPEED_PATROL = 1.5f;
    constexpr float SPEED_CHASE = 2.5f;
    constexpr float DETECT_RANGE = 200.0f;
    constexpr int DAMAGE = 1;
    constexpr int ATTACK_COOLDOWN = 45;
}

// ============================================================
// Enemy — Ranged
// ============================================================
namespace EnemyRangedConfig {
    constexpr float WIDTH = 30.0f;
    constexpr float HEIGHT = 36.0f;
    constexpr int HP = 2;
    constexpr float SPEED_PATROL = 1.0f;
    constexpr float DETECT_RANGE = 320.0f;
    constexpr int DAMAGE = 1;
    constexpr int SHOOT_COOLDOWN = 120;
    constexpr float PROJECTILE_SPEED = 3.5f;
    constexpr int PROJECTILE_SIZE = 12;
}

// Shared enemy constants
namespace EnemyConfig {
    constexpr int HURT_COOLDOWN = 25;
    constexpr float KNOCKBACK_V = -3.0f;
}

// ============================================================
// Projectile
// ============================================================
enum class ProjectileOwner { PLAYER, ENEMY };

struct Projectile {
    float x = 0, y = 0;
    float vx = 0, vy = 0;
    int size = 0;
    int damage = 0;
    int lifetime = 0;
    ProjectileOwner owner = ProjectileOwner::PLAYER;
};

// ============================================================
// Animation enums
// ============================================================
enum class PlayerAnim {
    IDLE, WALK, JUMP, FALL, WALL_SLIDE, CLIMB,
    ATTACK_H, ATTACK_U, ATTACK_D, CAST, HURT, DOUBLE_JUMP, LAND, WALL_JUMP
};

enum class EnemyAnim {
    IDLE, WALK, HURT
};

// ============================================================
// Colors (RGBA)
// ============================================================
namespace ColorConfig {
    constexpr SDL_Color SKY{ 20, 20, 40, 255 };
    constexpr SDL_Color GROUND{ 60, 50, 40, 255 };
    constexpr SDL_Color WALL{ 80, 70, 60, 255 };
    constexpr SDL_Color PLATFORM{ 100, 80, 50, 255 };
    constexpr SDL_Color LADDER{ 60, 140, 60, 255 };
    constexpr SDL_Color PLAYER{ 220, 220, 230, 255 };
    constexpr SDL_Color PLAYER_INV{ 150, 150, 170, 255 };
    constexpr SDL_Color NAIL{ 255, 255, 255, 255 };
    constexpr SDL_Color SKILL{ 100, 180, 255, 255 };
    constexpr SDL_Color ENEMY_MELEE{ 200, 60, 50, 255 };
    constexpr SDL_Color ENEMY_MELEE_HURT{ 255, 150, 150, 255 };
    constexpr SDL_Color ENEMY_RANGED{ 220, 140, 40, 255 };
    constexpr SDL_Color ENEMY_RANGED_HURT{ 255, 200, 150, 255 };
    constexpr SDL_Color ENEMY_PROJECTILE{ 255, 100, 60, 255 };
    constexpr SDL_Color HP_FULL{ 255, 255, 255, 255 };
    constexpr SDL_Color HP_EMPTY{ 60, 60, 60, 255 };
    constexpr SDL_Color SOUL_BG{ 40, 40, 50, 255 };
    constexpr SDL_Color SOUL_FILL{ 80, 160, 255, 255 };
    constexpr SDL_Color WHITE{ 255, 255, 255, 255 };
}
