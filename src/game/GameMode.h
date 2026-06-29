#pragma once
#include "core/Config.h"
#include "core/InputManager.h"
#include "engine/Engine.h"
#include "audio/AudioManager.h"
#include "render/Camera.h"
#include "render/UIRenderer.h"
#include "systems/CombatSystem.h"
#include "systems/ProjectileSystem.h"
#include "world/Map.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "render/SpriteManager.h"
#include <SDL_mixer.h>
#include <vector>

class GameMode {
public:
    GameMode(Engine& engine, AudioManager& audio);
    ~GameMode();

    bool init();
    void run();

private:
    Engine& mEngine;
    AudioManager& mAudio;
    InputManager mInput;
    CombatSystem mCombat;
    ProjectileSystem mProjSys;
    UIRenderer mUI;
    SpriteManager* sprites = nullptr;
    bool running = false;

    Map map;
    Player player;
    Camera camera;

    std::vector<Enemy> enemies;
    std::vector<Projectile> playerProjectiles;
    std::vector<Projectile> enemyProjectiles;

    Mix_Chunk* sndAttack = nullptr;
    Mix_Chunk* sndHurt = nullptr;
    Mix_Chunk* sndEnemyDeath = nullptr;

    void handleEvents();
    void update();
    void render();
    void initAudio();
};
