#include "systems/CombatSystem.h"
#include "entities/Player.h"
#include "entities/Enemy.h"
#include "audio/AudioManager.h"

bool CombatSystem::rectsOverlap(const SDL_FRect& a, const SDL_FRect& b) {
    return a.x < b.x + b.w && a.x + a.w > b.x &&
           a.y < b.y + b.h && a.y + a.h > b.y;
}

void CombatSystem::resolve(std::vector<Enemy>& enemies,
                            std::vector<Projectile>& playerProjs,
                            std::vector<Projectile>& enemyProjs,
                            Player& player,
                            Mix_Chunk* sndAttack, Mix_Chunk* sndHurt, Mix_Chunk* sndEnemyDeath) {
    playerNailVsEnemies(enemies, player, sndAttack, sndEnemyDeath);
    playerProjVsEnemies(enemies, playerProjs);
    enemyProjVsPlayer(enemyProjs, player, sndHurt);
    meleeContactVsPlayer(enemies, player, sndHurt);
}

void CombatSystem::playerNailVsEnemies(std::vector<Enemy>& enemies, Player& player,
                                        Mix_Chunk* sndAttack, Mix_Chunk* sndEnemyDeath) {
    if (!player.isAttacking()) return;
    SDL_FRect nail = player.getNailHitbox();
    for (auto& en : enemies) {
        if (!en.alive || player.hasHitEnemy(en.id)) continue;
        if (rectsOverlap(nail, en.getRect())) {
            bool wasAlive = en.alive;
            en.takeDamage(PlayerConfig::NAIL_DAMAGE);
            player.markEnemyHit(en.id);
            player.gainSoul(PlayerConfig::SOUL_PER_HIT);
            if (!en.alive && wasAlive) mAudio.playSound(sndEnemyDeath);
            else mAudio.playSound(sndAttack);
        }
    }
}

void CombatSystem::playerProjVsEnemies(std::vector<Enemy>& enemies,
                                        std::vector<Projectile>& projs) {
    for (auto& p : projs) {
        if (p.lifetime <= 0) continue;
        SDL_FRect pr = { p.x, p.y, (float)p.size, (float)p.size };
        for (auto& en : enemies) {
            if (!en.alive) continue;
            if (rectsOverlap(pr, en.getRect())) {
                en.takeDamage(p.damage);
                p.lifetime = 0;
                break;
            }
        }
    }
}

void CombatSystem::enemyProjVsPlayer(std::vector<Projectile>& projs, Player& player,
                                      Mix_Chunk* sndHurt) {
    if (player.isInvincible()) return;
    SDL_FRect pr = player.getRect();
    for (auto& p : projs) {
        if (p.lifetime <= 0) continue;
        SDL_FRect pr3 = { p.x, p.y, (float)p.size, (float)p.size };
        if (rectsOverlap(pr3, pr)) {
            player.takeDamage(p.damage);
            mAudio.playSound(sndHurt);
            p.lifetime = 0;
        }
    }
}

void CombatSystem::meleeContactVsPlayer(std::vector<Enemy>& enemies, Player& player,
                                         Mix_Chunk* sndHurt) {
    if (player.isInvincible()) return;
    SDL_FRect pr = player.getRect();
    for (auto& en : enemies) {
        if (!en.alive || en.type != EnemyType::MELEE || en.attackCooldown > 0) continue;
        if (rectsOverlap(pr, en.getRect())) {
            player.takeDamage(EnemyMeleeConfig::DAMAGE);
            mAudio.playSound(sndHurt);
            en.attackCooldown = EnemyMeleeConfig::ATTACK_COOLDOWN;
        }
    }
}
