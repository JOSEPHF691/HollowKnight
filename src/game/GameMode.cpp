#include "game/GameMode.h"
#include "world/EnemySpawner.h"
#include <cstdio>

// ---- GameMode ----
GameMode::GameMode(Engine& engine, AudioManager& audio)
    : mEngine(engine), mAudio(audio), mCombat(mAudio) {
    sprites = nullptr;
    running = false;
}

GameMode::~GameMode() {
    if (sndAttack)     Mix_FreeChunk(sndAttack);
    if (sndHurt)       Mix_FreeChunk(sndHurt);
    if (sndEnemyDeath) Mix_FreeChunk(sndEnemyDeath);
    delete sprites;
}

bool GameMode::init() {
    sprites = new SpriteManager(mEngine.renderer());

    mAudio.init();
    initAudio();

    camera.x = 0;
    camera.y = (float)(MapConfig::HEIGHT - WindowConfig::HEIGHT);

    enemies = spawnEnemies();
    running = true;
    return true;
}

void GameMode::initAudio() {
    sndAttack     = mAudio.loadSound("Audios/Others/enemy_damage.wav");
    sndHurt       = mAudio.loadSound("Audios/Others/enemy_damage.wav");
    sndEnemyDeath = mAudio.loadSound("Audios/Others/enemy_death_sword.wav");
}

void GameMode::handleEvents() {
    mInput.update();
    if (mInput.quitRequested()) running = false;
}

void GameMode::update() {
    player.handleInput(mInput);
    player.update(map, playerProjectiles);

    SDL_FRect pc = player.getRect();
    camera.update(pc.x + pc.w / 2, pc.y + pc.h / 2);

    for (auto& en : enemies) {
        if (!en.alive) continue;
        en.update(map, player.getX(), player.getY(), enemyProjectiles);
    }

    mProjSys.update(playerProjectiles, map);
    mProjSys.update(enemyProjectiles, map);
    mCombat.resolve(enemies, playerProjectiles, enemyProjectiles, player,
                    sndAttack, sndHurt, sndEnemyDeath);

    if (player.getY() > MapConfig::HEIGHT + 50) {
        player.takeDamage(1);
        player.respawn();
    }
    if (player.getHP() <= 0) {
        player.respawn();
    }
}

void GameMode::render() {
    SDL_Renderer* renderer = mEngine.renderer();
    SDL_SetRenderDrawColor(renderer, ColorConfig::SKY.r, ColorConfig::SKY.g, ColorConfig::SKY.b, ColorConfig::SKY.a);
    SDL_RenderClear(renderer);

    SDL_Rect view = camera.getViewRect();

    map.render(renderer, view, sprites);

    for (auto& en : enemies) {
        en.render(renderer, view, sprites);
    }

    mProjSys.render(renderer, view, playerProjectiles, sprites);
    mProjSys.render(renderer, view, enemyProjectiles, sprites);

    player.render(renderer, view, sprites);

    mUI.render(renderer, player);
    SDL_RenderPresent(renderer);
}

// ---- MAIN LOOP ----
void GameMode::run() {
    while (running) {
        Uint32 fs = SDL_GetTicks();
        handleEvents();
        update();
        render();
        Uint32 ft = SDL_GetTicks() - fs;
        if (ft < (Uint32)WindowConfig::FRAME_DELAY) SDL_Delay(WindowConfig::FRAME_DELAY - ft);
    }
}
