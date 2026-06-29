#pragma once
#include "core/Config.h"
#include <SDL_mixer.h>
#include <vector>

class Player;
class Enemy;
class AudioManager;
struct Projectile;

class CombatSystem {
public:
    CombatSystem(AudioManager& audio) : mAudio(audio) {}

    void resolve(std::vector<Enemy>& enemies,
                 std::vector<Projectile>& playerProjs,
                 std::vector<Projectile>& enemyProjs,
                 Player& player,
                 Mix_Chunk* sndAttack, Mix_Chunk* sndHurt, Mix_Chunk* sndEnemyDeath);

private:
    AudioManager& mAudio;

    static bool rectsOverlap(const SDL_FRect& a, const SDL_FRect& b);

    void playerNailVsEnemies(std::vector<Enemy>& enemies, Player& player,
                             Mix_Chunk* sndAttack, Mix_Chunk* sndEnemyDeath);
    void playerProjVsEnemies(std::vector<Enemy>& enemies,
                             std::vector<Projectile>& projs);
    void enemyProjVsPlayer(std::vector<Projectile>& projs, Player& player,
                           Mix_Chunk* sndHurt);
    void meleeContactVsPlayer(std::vector<Enemy>& enemies, Player& player,
                              Mix_Chunk* sndHurt);
};
