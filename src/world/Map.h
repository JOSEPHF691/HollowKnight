#pragma once
#include "core/Config.h"
class SpriteManager;

class Map {
public:
    Map();

    TileType getTile(int col, int row) const;
    TileType getTileAtPixel(float px, float py) const;
    bool isSolid(float px, float py) const;
    bool isPlatform(float px, float py) const;
    bool isLadder(float px, float py) const;

    bool collideSolid(const SDL_FRect& rect, SDL_FRect& outOverlap) const;
    bool collidePlatform(const SDL_FRect& rect, float prevBottom, SDL_FRect& outOverlap) const;
    bool overlapsLadder(const SDL_FRect& rect) const;
    bool isClimbableWall(float px, float py) const;

    void render(SDL_Renderer* renderer, const SDL_Rect& camera, const SpriteManager* sprites) const;

private:
    TileType mTiles[MapConfig::ROWS][MapConfig::COLS];
    void buildMap();
};
