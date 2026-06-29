#pragma once
#include <vector>
#include "entities/Enemy.h"

inline std::vector<Enemy> spawnEnemies() {
    std::vector<Enemy> enemies;
    int nextId = 0;

    {
        Enemy e;
        e.initMelee(500, (MapConfig::ROWS - 5) * MapConfig::TILE_SIZE - EnemyMeleeConfig::HEIGHT, 400, 580, nextId++);
        enemies.push_back(e);
    }
    {
        Enemy e;
        e.initMelee(1050, (MapConfig::ROWS - 5) * MapConfig::TILE_SIZE - EnemyMeleeConfig::HEIGHT, 980, 1140, nextId++);
        enemies.push_back(e);
    }
    {
        Enemy e;
        e.initRanged(1080, 18 * MapConfig::TILE_SIZE - EnemyMeleeConfig::HEIGHT, 1040, 1140, nextId++);
        enemies.push_back(e);
    }
    {
        Enemy e;
        e.initRanged(1500, (MapConfig::ROWS - 5) * MapConfig::TILE_SIZE - EnemyMeleeConfig::HEIGHT, 1450, 1620, nextId++);
        enemies.push_back(e);
    }
    {
        Enemy e;
        e.initMelee(1700, (MapConfig::ROWS - 5) * MapConfig::TILE_SIZE - EnemyMeleeConfig::HEIGHT, 1580, 1780, nextId++);
        enemies.push_back(e);
    }

    return enemies;
}
