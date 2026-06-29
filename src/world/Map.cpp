#include "Map.h"
#include "render/SpriteManager.h"
#include <cstring>

Map::Map() {
    buildMap();
}

void Map::buildMap() {
    for (int r = 0; r < MapConfig::ROWS; ++r)
        for (int c = 0; c < MapConfig::COLS; ++c)
            mTiles[r][c] = TileType::EMPTY;

    auto fillRect = [&](int col, int row, int w, int h, TileType t) {
        for (int r = row; r < row + h && r < MapConfig::ROWS; ++r)
            for (int c = col; c < col + w && c < MapConfig::COLS; ++c)
                mTiles[r][c] = t;
    };
    auto fillHLine = [&](int col, int row, int len, TileType t) {
        fillRect(col, row, len, 1, t);
    };
    auto fillVLine = [&](int col, int row, int len, TileType t) {
        fillRect(col, row, 1, len, t);
    };

    // MAIN GROUND
    fillRect(0, 32, 10, 3, TileType::SOLID);
    fillRect(12, 32, 8, 3, TileType::SOLID);
    fillRect(22, 32, 6, 3, TileType::SOLID);
    fillRect(30, 32, 12, 3, TileType::SOLID);
    fillRect(44, 32, 16, 3, TileType::SOLID);

    // WALLS
    fillVLine(0, 20, 12, TileType::SOLID);
    fillVLine(30, 16, 16, TileType::WALL_CLIMB);
    fillVLine(31, 16, 16, TileType::WALL_CLIMB);
    fillVLine(36, 20, 12, TileType::WALL_CLIMB);
    fillVLine(37, 20, 12, TileType::WALL_CLIMB);

    // ELEVATED GROUND
    fillRect(2, 26, 4, 1, TileType::SOLID);
    fillRect(13, 24, 5, 1, TileType::SOLID);
    fillRect(32, 18, 4, 1, TileType::SOLID);

    // ONE-WAY PLATFORMS
    fillHLine(6, 28, 5, TileType::PLATFORM);
    fillHLine(18, 21, 5, TileType::PLATFORM);
    fillHLine(9, 22, 4, TileType::PLATFORM);
    fillHLine(39, 16, 5, TileType::PLATFORM);
    fillHLine(48, 25, 6, TileType::PLATFORM);
    fillHLine(52, 20, 5, TileType::PLATFORM);

    // LADDERS
    fillRect(25, 25, 1, 7, TileType::LADDER);
    fillRect(33, 19, 1, 13, TileType::LADDER);
    fillRect(46, 22, 1, 10, TileType::LADDER);

    // SCATTERED
    fillHLine(40, 28, 3, TileType::PLATFORM);
    fillRect(55, 30, 3, 1, TileType::SOLID);
    fillRect(20, 16, 2, 1, TileType::SOLID);
    fillRect(50, 15, 3, 1, TileType::SOLID);
}

TileType Map::getTile(int col, int row) const {
    if (col < 0 || col >= MapConfig::COLS || row < 0 || row >= MapConfig::ROWS)
        return TileType::EMPTY;
    return mTiles[row][col];
}

TileType Map::getTileAtPixel(float px, float py) const {
    return getTile((int)(px / MapConfig::TILE_SIZE), (int)(py / MapConfig::TILE_SIZE));
}

bool Map::isSolid(float px, float py) const {
    TileType t = getTileAtPixel(px, py);
    return t == TileType::SOLID || t == TileType::WALL_CLIMB;
}

bool Map::isClimbableWall(float px, float py) const {
    return getTileAtPixel(px, py) == TileType::WALL_CLIMB;
}

bool Map::isPlatform(float px, float py) const {
    return getTileAtPixel(px, py) == TileType::PLATFORM;
}

bool Map::isLadder(float px, float py) const {
    return getTileAtPixel(px, py) == TileType::LADDER;
}

bool Map::collideSolid(const SDL_FRect& rect, SDL_FRect& outOverlap) const {
    int leftTile   = (int)(rect.x / MapConfig::TILE_SIZE);
    int rightTile  = (int)((rect.x + rect.w) / MapConfig::TILE_SIZE);
    int topTile    = (int)(rect.y / MapConfig::TILE_SIZE);
    int bottomTile = (int)((rect.y + rect.h) / MapConfig::TILE_SIZE);

    for (int r = topTile; r <= bottomTile; ++r) {
        for (int c = leftTile; c <= rightTile; ++c) {
            TileType t = getTile(c, r);
            if (t != TileType::SOLID && t != TileType::WALL_CLIMB) continue;

            float tileX = (float)(c * MapConfig::TILE_SIZE);
            float tileY = (float)(r * MapConfig::TILE_SIZE);
            float tileR = tileX + MapConfig::TILE_SIZE;
            float tileB = tileY + MapConfig::TILE_SIZE;

            float oL = rect.x > tileX ? rect.x : tileX;
            float oR = (rect.x + rect.w) < tileR ? (rect.x + rect.w) : tileR;
            float overlapX = oR - oL;

            float oT = rect.y > tileY ? rect.y : tileY;
            float oB = (rect.y + rect.h) < tileB ? (rect.y + rect.h) : tileB;
            float overlapY = oB - oT;

            if (overlapX > 0 && overlapY > 0) {
                outOverlap = { overlapX, overlapY, overlapX, overlapY };
                return true;
            }
        }
    }
    return false;
}

bool Map::collidePlatform(const SDL_FRect& rect, float prevBottom,
                          SDL_FRect& outOverlap) const {
    int leftTile   = (int)(rect.x / MapConfig::TILE_SIZE);
    int rightTile  = (int)((rect.x + rect.w) / MapConfig::TILE_SIZE);
    int topTile    = (int)(rect.y / MapConfig::TILE_SIZE);
    int bottomTile = (int)((rect.y + rect.h) / MapConfig::TILE_SIZE);

    for (int r = topTile; r <= bottomTile; ++r) {
        for (int c = leftTile; c <= rightTile; ++c) {
            if (getTile(c, r) != TileType::PLATFORM) continue;

            float platTop = (float)(r * MapConfig::TILE_SIZE);

            if (prevBottom > platTop) continue;

            float tileR = (float)((c + 1) * MapConfig::TILE_SIZE);
            float tileB = (float)((r + 1) * MapConfig::TILE_SIZE);

            float oL = rect.x > (float)(c * MapConfig::TILE_SIZE) ? rect.x : (float)(c * MapConfig::TILE_SIZE);
            float oR = (rect.x + rect.w) < tileR ? (rect.x + rect.w) : tileR;
            float overlapX = oR - oL;

            float rectB = rect.y + rect.h;
            float overlapY = rectB - platTop;

            if (overlapX > 0 && overlapY > 0 && overlapY < MapConfig::TILE_SIZE) {
                outOverlap = { 0, overlapY, overlapX, overlapY };
                return true;
            }
        }
    }
    return false;
}

bool Map::overlapsLadder(const SDL_FRect& rect) const {
    int leftTile   = (int)(rect.x / MapConfig::TILE_SIZE);
    int rightTile  = (int)((rect.x + rect.w) / MapConfig::TILE_SIZE);
    int topTile    = (int)(rect.y / MapConfig::TILE_SIZE);
    int bottomTile = (int)((rect.y + rect.h) / MapConfig::TILE_SIZE);

    for (int r = topTile; r <= bottomTile; ++r)
        for (int c = leftTile; c <= rightTile; ++c)
            if (getTile(c, r) == TileType::LADDER) {
                float tileCX = (c + 0.5f) * MapConfig::TILE_SIZE;
                float playerCX = rect.x + rect.w / 2;
                if (SDL_fabsf(playerCX - tileCX) < 8.0f)
                    return true;
            }
    return false;
}

void Map::render(SDL_Renderer* renderer, const SDL_Rect& camera, const SpriteManager* sprites) const {
    int startCol = camera.x / MapConfig::TILE_SIZE;
    int endCol   = (camera.x + camera.w) / MapConfig::TILE_SIZE + 1;
    int startRow = camera.y / MapConfig::TILE_SIZE;
    int endRow   = (camera.y + camera.h) / MapConfig::TILE_SIZE + 1;

    if (startCol < 0) startCol = 0;
    if (endCol > MapConfig::COLS) endCol = MapConfig::COLS;
    if (startRow < 0) startRow = 0;
    if (endRow > MapConfig::ROWS) endRow = MapConfig::ROWS;

    for (int r = startRow; r < endRow; ++r) {
        for (int c = startCol; c < endCol; ++c) {
            TileType t = mTiles[r][c];
            if (t == TileType::EMPTY) continue;

            SDL_Texture* tex = sprites ? sprites->getTileTex(t) : nullptr;

            float tx = (float)(c * MapConfig::TILE_SIZE - camera.x);
            float ty = (float)(r * MapConfig::TILE_SIZE - camera.y);

            if (t == TileType::LADDER) {
                SDL_FRect vine = { tx + MapConfig::TILE_SIZE/2.0f - 2, ty, 4, (float)MapConfig::TILE_SIZE };
                SDL_SetRenderDrawColor(renderer, 45, 120, 45, 255);
                SDL_RenderFillRectF(renderer, &vine);
                if ((c + r) % 3 == 0) {
                    SDL_FRect leaf = { tx + MapConfig::TILE_SIZE/2.0f - 6, ty + MapConfig::TILE_SIZE/3.0f, 6, 2 };
                    SDL_SetRenderDrawColor(renderer, 65, 150, 55, 255);
                    SDL_RenderFillRectF(renderer, &leaf);
                }
            } else {
                SDL_FRect dst = { tx, ty, (float)MapConfig::TILE_SIZE, (float)MapConfig::TILE_SIZE };
                if (tex) {
                    SDL_RenderCopyF(renderer, tex, nullptr, &dst);
                } else {
                    SDL_Color col;
                    switch (t) {
                        case TileType::SOLID: col = ColorConfig::GROUND; break;
                        case TileType::WALL_CLIMB: col = ColorConfig::WALL; break;
                        case TileType::PLATFORM: col = ColorConfig::PLATFORM; break;
                        default: continue;
                    }
                    SDL_SetRenderDrawColor(renderer, col.r, col.g, col.b, col.a);
                    SDL_RenderFillRectF(renderer, &dst);
                }
            }
        }
    }
}
