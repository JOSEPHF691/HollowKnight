#include "render/SpriteManager.h"
#include "engine/ResourcePath.h"
#include <SDL_image.h>
#include <cstring>
#include <cmath>
#include <algorithm>
#include <cstdio>

#define C(r_, g_, b_, a_) ((Uint32)((a_)<<24)|((b_)<<16)|((g_)<<8)|(r_))

// ---- Hollow Knight color palette (for procedural enemies/tiles) ----
static const Uint32 COL_WHITE    = C(245, 245, 252, 255);
static const Uint32 COL_MASK     = C(235, 235, 245, 255);
static const Uint32 COL_MASK_SHD = C(200, 200, 215, 255);
static const Uint32 COL_EYE      = C(8, 6, 12, 255);
static const Uint32 COL_CLOAK    = C(28, 24, 38, 255);
static const Uint32 COL_CLOAK_D  = C(18, 14, 26, 255);
static const Uint32 COL_CLOAK_L  = C(40, 36, 50, 255);
static const Uint32 COL_NAIL     = C(180, 180, 195, 255);
static const Uint32 COL_NAIL_B   = C(225, 225, 235, 255);
static const Uint32 COL_SLASH    = C(255, 255, 255, 210);
static const Uint32 COL_SOUL     = C(70, 160, 255, 230);
static const Uint32 COL_SOUL_B   = C(180, 220, 255, 200);

static const Uint32 COL_MELEE_BODY = C(175, 45, 35, 255);
static const Uint32 COL_MELEE_D    = C(115, 25, 20, 255);
static const Uint32 COL_MELEE_L    = C(210, 70, 55, 255);
static const Uint32 COL_MELEE_EYE  = C(255, 230, 90, 255);
static const Uint32 COL_MELEE_LEG  = C(95, 25, 15, 255);

static const Uint32 COL_RANGED_BODY = C(215, 125, 35, 255);
static const Uint32 COL_RANGED_D    = C(145, 75, 15, 255);
static const Uint32 COL_RANGED_L    = C(240, 160, 70, 255);
static const Uint32 COL_RANGED_EYE  = C(255, 255, 130, 255);
static const Uint32 COL_RANGED_LEG  = C(155, 85, 25, 255);
static const Uint32 COL_RANGED_GUN  = C(175, 95, 25, 255);

static const Uint32 COL_GROUND   = C(70, 55, 38, 255);
static const Uint32 COL_GROUND_D = C(48, 36, 25, 255);
static const Uint32 COL_GROUND_L = C(92, 72, 50, 255);
static const Uint32 COL_WALL     = C(90, 82, 76, 255);
static const Uint32 COL_WALL_D   = C(62, 56, 52, 255);
static const Uint32 COL_WALL_L   = C(108, 100, 92, 255);
static const Uint32 COL_PLAT     = C(115, 92, 62, 255);
static const Uint32 COL_PLAT_D   = C(82, 65, 44, 255);
static const Uint32 COL_LADDER   = C(55, 130, 50, 255);
static const Uint32 COL_LADDER_D = C(35, 90, 38, 255);
static const Uint32 COL_LEAF     = C(75, 160, 55, 255);
static const Uint32 COL_TRANS    = C(0, 0, 0, 0);

// Sprite sizes
constexpr int SPR_W = 48;
constexpr int SPR_H = 56;
constexpr int ENEMY_SPR_W = 40;
constexpr int ENEMY_SPR_H = 48;
constexpr int TILE_SPR_W = 32;
constexpr int TILE_SPR_H = 32;

// ---- SpriteSheet Constructor ----
SpriteManager::SpriteManager(SDL_Renderer* r) : renderer(r) {
    // Player animation definitions (frame counts from PNG resources)
    mPlayerAnims[(int)PlayerAnim::IDLE]        = { 9, 10, true };
    mPlayerAnims[(int)PlayerAnim::WALK]        = { 8, 8, true };
    mPlayerAnims[(int)PlayerAnim::JUMP]        = { 9, 8, false };
    mPlayerAnims[(int)PlayerAnim::FALL]        = { 3, 10, true };
    mPlayerAnims[(int)PlayerAnim::WALL_SLIDE]  = { 3, 1, true };
    mPlayerAnims[(int)PlayerAnim::CLIMB]       = { 3, 10, true };
    mPlayerAnims[(int)PlayerAnim::ATTACK_H]    = { 5, 3, false };
    mPlayerAnims[(int)PlayerAnim::ATTACK_U]    = { 5, 4, false };
    mPlayerAnims[(int)PlayerAnim::ATTACK_D]    = { 5, 4, false };
    mPlayerAnims[(int)PlayerAnim::CAST]        = { 4, 6, false };
    mPlayerAnims[(int)PlayerAnim::HURT]        = { 4, 8, false };
    mPlayerAnims[(int)PlayerAnim::DOUBLE_JUMP] = { 4, 8, false };
    mPlayerAnims[(int)PlayerAnim::LAND]        = { 3, 6, false };
    mPlayerAnims[(int)PlayerAnim::WALL_JUMP]   = { 3, 6, false };

    mEnemyAnims[(int)EnemyAnim::IDLE] = { 4, 15, true };
    mEnemyAnims[(int)EnemyAnim::WALK] = { 4, 8, true };
    mEnemyAnims[(int)EnemyAnim::HURT] = { 2, 8, false };

    genPlayerSprites();   // Now loads PNGs
    genEnemySprites();    // Still procedural
    genTileSprites();     // Still procedural
    genProjectileSprites(); // Still procedural
}

SpriteManager::~SpriteManager() {
    for (int a = 0; a < 15; ++a)
        for (int f = 0; f < 16; ++f)
            for (int d = 0; d < 2; ++d)
                if (mPlayerTex[a][f][d]) SDL_DestroyTexture(mPlayerTex[a][f][d]);
    for (int t = 0; t < 2; ++t)
        for (int a = 0; a < 3; ++a)
            for (int f = 0; f < 8; ++f)
                for (int d = 0; d < 2; ++d)
                    if (mEnemyTex[t][a][f][d]) SDL_DestroyTexture(mEnemyTex[t][a][f][d]);
    if (mTileGround)  SDL_DestroyTexture(mTileGround);
    if (mTileWall)    SDL_DestroyTexture(mTileWall);
    if (mTilePlatform) SDL_DestroyTexture(mTilePlatform);
    if (mTileLadder)  SDL_DestroyTexture(mTileLadder);
    if (mProjPlayer)  SDL_DestroyTexture(mProjPlayer);
    if (mProjEnemy)   SDL_DestroyTexture(mProjEnemy);
    for (int i = 0; i < 2; ++i) {
        if (mSlashFxH[i]) SDL_DestroyTexture(mSlashFxH[i]);
        if (mSlashFxU[i]) SDL_DestroyTexture(mSlashFxU[i]);
        if (mSlashFxD[i]) SDL_DestroyTexture(mSlashFxD[i]);
    }
}

// ---- Surface/texture helpers ----
SDL_Surface* SpriteManager::makeSurface(int w, int h) {
    SDL_Surface* s = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_RGBA32);
    SDL_FillRect(s, nullptr, COL_TRANS);
    return s;
}

SDL_Texture* SpriteManager::makeTexture(int w, int h) {
    return SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32,
                             SDL_TEXTUREACCESS_TARGET, w, h);
}

void SpriteManager::blitSurface(SDL_Surface* src, SDL_Surface* dst, int dx, int dy) {
    SDL_Rect dr = { dx, dy, src->w, src->h };
    SDL_BlitSurface(src, nullptr, dst, &dr);
}

SDL_Surface* SpriteManager::flipSurface(SDL_Surface* src) {
    int w = src->w, h = src->h;
    SDL_Surface* dst = makeSurface(w, h);
    SDL_LockSurface(src);
    SDL_LockSurface(dst);
    Uint32* sp = (Uint32*)src->pixels;
    Uint32* dp = (Uint32*)dst->pixels;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x)
            dp[y * w + (w - 1 - x)] = sp[y * w + x];
    SDL_UnlockSurface(dst);
    SDL_UnlockSurface(src);
    return dst;
}

// ---- Drawing primitives ----
void SpriteManager::fillCircle(SDL_Surface* s, int cx, int cy, int r, Uint32 color) {
    SDL_LockSurface(s);
    Uint32* pixels = (Uint32*)s->pixels;
    int pitch = s->pitch / 4;
    for (int dy = -r; dy <= r; ++dy) {
        int py = cy + dy;
        if (py < 0 || py >= s->h) continue;
        int dx = (int)std::sqrt((float)(r*r - dy*dy));
        for (int x = cx - dx; x <= cx + dx; ++x)
            if (x >= 0 && x < s->w) pixels[py * pitch + x] = color;
    }
    SDL_UnlockSurface(s);
}

void SpriteManager::fillOval(SDL_Surface* s, int cx, int cy, int rx, int ry, Uint32 color) {
    if (rx <= 0 || ry <= 0) return;
    SDL_LockSurface(s);
    Uint32* pixels = (Uint32*)s->pixels;
    int pitch = s->pitch / 4;
    for (int y = -ry; y <= ry; ++y) {
        int py = cy + y;
        if (py < 0 || py >= s->h) continue;
        int dx = (int)(rx * std::sqrt(1.0f - (float)(y*y) / (float)(ry*ry)) + 0.5f);
        for (int x = cx - dx; x <= cx + dx; ++x)
            if (x >= 0 && x < s->w) pixels[py * pitch + x] = color;
    }
    SDL_UnlockSurface(s);
}

void SpriteManager::fillTriangle(SDL_Surface* s, int x1, int y1, int x2, int y2, int x3, int y3, Uint32 color) {
    int minX = std::max(0, std::min({x1, x2, x3}));
    int maxX = std::min(s->w - 1, std::max({x1, x2, x3}));
    int minY = std::max(0, std::min({y1, y2, y3}));
    int maxY = std::min(s->h - 1, std::max({y1, y2, y3}));
    SDL_LockSurface(s);
    Uint32* pixels = (Uint32*)s->pixels;
    int pitch = s->pitch / 4;
    auto edge = [](int ax, int ay, int bx, int by, int px, int py) {
        return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
    };
    for (int y = minY; y <= maxY; ++y)
        for (int x = minX; x <= maxX; ++x) {
            int e1 = edge(x1, y1, x2, y2, x, y);
            int e2 = edge(x2, y2, x3, y3, x, y);
            int e3 = edge(x3, y3, x1, y1, x, y);
            if ((e1 >= 0 && e2 >= 0 && e3 >= 0) || (e1 <= 0 && e2 <= 0 && e3 <= 0))
                pixels[y * pitch + x] = color;
        }
    SDL_UnlockSurface(s);
}

void SpriteManager::drawLine(SDL_Surface* s, int x1, int y1, int x2, int y2, int thick, Uint32 color) {
    SDL_LockSurface(s);
    Uint32* pixels = (Uint32*)s->pixels;
    int pitch = s->pitch / 4;
    int dx = std::abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
    int dy = -std::abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy;
    while (true) {
        for (int ty = -thick/2; ty <= thick/2; ++ty)
            for (int tx = -thick/2; tx <= thick/2; ++tx) {
                int px = x1 + tx, py = y1 + ty;
                if (px >= 0 && px < s->w && py >= 0 && py < s->h)
                    pixels[py * pitch + px] = color;
            }
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
    SDL_UnlockSurface(s);
}

// ---- KNIGHT DRAWING (Hollow Knight style, 48x56 canvas) ----
void SpriteManager::drawKnight(SDL_Surface* s, int frame, PlayerAnim anim) {
    int cx = SPR_W / 2;   // 24
    int offY = 0, offX = 0;
    int legPhase = 0;

    static const int walkCycle[] = {0, -2, 0, 2, 0, -1};
    static const int runOffY[] = {0, -2, 0, 1};
    static const int runOffX[] = {0, 1, 0, -1};
    static const int attHOY[] = {0, -1, 1, 2};
    static const int attUOY[] = {-1, -3, -1};
    static const int attDOY[] = {1, 0, 2};
    static const int castOY[] = {0, -1, -2, -1};

    switch (anim) {
        case PlayerAnim::IDLE:   offY = (frame % 2 == 0) ? 0 : 1; break;
        case PlayerAnim::WALK:   offY = walkCycle[frame % 6]; legPhase = frame; break;
        case PlayerAnim::JUMP:   offY = -3; legPhase = 100; break;
        case PlayerAnim::FALL:   offY = 0; legPhase = 200; break;
        case PlayerAnim::WALL_SLIDE: offY = 0; offX = -4; legPhase = 200; break;
        case PlayerAnim::CLIMB:  offY = (frame % 2 == 0) ? 0 : -2; legPhase = (frame % 2 == 0) ? 10 : 11; break;
        case PlayerAnim::ATTACK_H: offY = attHOY[frame % 4]; legPhase = 0; break;
        case PlayerAnim::ATTACK_U: offY = attUOY[frame % 3]; legPhase = 0; break;
        case PlayerAnim::ATTACK_D: offY = attDOY[frame % 3]; legPhase = 0; break;
        case PlayerAnim::CAST:   offY = castOY[frame % 4]; legPhase = 0; break;
        case PlayerAnim::HURT:   offY = (frame == 0) ? 3 : 0; offX = (frame == 0) ? -3 : 0; break;
        case PlayerAnim::WALL_JUMP: offY = -4; legPhase = 100; break;
    }

    int headY = 18 + offY;
    int bodyTop = headY + 8;

    // ---- CLOAK (drawn first, behind everything) ----
    if (anim == PlayerAnim::JUMP || anim == PlayerAnim::FALL) bodyTop -= 3;

    // Main cloak body — large teardrop
    fillOval(s, cx + offX, bodyTop + 10, 12, 16, COL_CLOAK);
    fillOval(s, cx + offX, bodyTop + 6, 9, 10, COL_CLOAK);
    // Cloak shading — center darkness
    fillOval(s, cx + offX, bodyTop + 12, 7, 12, COL_CLOAK_D);
    // Cloak edge highlight
    fillOval(s, cx + offX - 3, bodyTop + 7, 4, 6, COL_CLOAK_L);

    // ---- LEGS ----
    int legY = bodyTop + 22;
    if (legPhase == 100) {
        // Jump — legs tucked up
        fillOval(s, cx + offX - 5, legY - 3, 3, 5, COL_CLOAK_D);
        fillOval(s, cx + offX + 5, legY - 3, 3, 5, COL_CLOAK_D);
    } else if (legPhase == 200) {
        // Fall/wall — legs spread
        fillOval(s, cx + offX - 6, legY, 3, 6, COL_CLOAK_D);
        fillOval(s, cx + offX + 6, legY, 3, 6, COL_CLOAK_D);
    } else if (legPhase == 10) {
        fillOval(s, cx + offX - 4, legY - 3, 3, 5, COL_CLOAK_D);
        fillOval(s, cx + offX + 4, legY + 1, 3, 6, COL_CLOAK_D);
    } else if (legPhase == 11) {
        fillOval(s, cx + offX - 4, legY + 1, 3, 6, COL_CLOAK_D);
        fillOval(s, cx + offX + 4, legY - 3, 3, 5, COL_CLOAK_D);
    } else {
        int lOff = (legPhase % 2 == 0) ? 3 : -3;
        int rOff = -lOff;
        fillOval(s, cx + offX - 4, legY + lOff, 3, 6, COL_CLOAK_D);
        fillOval(s, cx + offX + 4, legY + rOff, 3, 6, COL_CLOAK_D);
    }

    // ---- MASK (head) ----
    // Main white mask — large oval
    fillOval(s, cx + offX, headY, 14, 11, COL_MASK);
    // Top highlight
    fillOval(s, cx + offX, headY - 1, 12, 7, COL_WHITE);
    // Subtle bottom shadow
    fillOval(s, cx + offX, headY + 3, 10, 6, COL_MASK_SHD);

    // ---- HORNS ----
    // Left horn
    fillTriangle(s, cx+offX-6, headY-7, cx+offX-2, headY-17, cx+offX-1, headY-7, COL_WHITE);
    fillTriangle(s, cx+offX-5, headY-7, cx+offX-2, headY-14, cx+offX-2, headY-7, COL_MASK_SHD);
    // Right horn
    fillTriangle(s, cx+offX+6, headY-7, cx+offX+2, headY-17, cx+offX+1, headY-7, COL_WHITE);
    fillTriangle(s, cx+offX+5, headY-7, cx+offX+2, headY-14, cx+offX+2, headY-7, COL_MASK_SHD);
    // Horn tips
    fillCircle(s, cx+offX-2, headY-16, 2, COL_WHITE);
    fillCircle(s, cx+offX+2, headY-16, 2, COL_WHITE);

    // ---- EYE HOLES ----
    fillOval(s, cx+offX-5, headY-1, 4, 3, COL_EYE);
    fillOval(s, cx+offX+5, headY-1, 4, 3, COL_EYE);

    // ---- NAIL ----
    if (anim == PlayerAnim::ATTACK_H) {
        int ph = frame % 4;
        if (ph == 0)
            drawLine(s, cx+offX, bodyTop+2, cx+offX-18, bodyTop-4, 2, COL_NAIL);
        else if (ph == 1) {
            drawLine(s, cx+offX+4, bodyTop, cx+offX+22, bodyTop-3, 3, COL_NAIL_B);
            fillOval(s, cx+offX+16, bodyTop-8, 10, 5, COL_SLASH);
        } else if (ph == 2) {
            drawLine(s, cx+offX+4, bodyTop+2, cx+offX+24, bodyTop, 2, COL_NAIL);
            fillOval(s, cx+offX+18, bodyTop-5, 7, 4, COL_SLASH);
        } else
            drawLine(s, cx+offX+4, bodyTop+2, cx+offX+12, bodyTop-2, 2, COL_NAIL);
    } else if (anim == PlayerAnim::ATTACK_U) {
        int ph = frame % 3;
        if (ph == 0)
            drawLine(s, cx+offX+2, bodyTop, cx+offX+4, headY-20, 2, COL_NAIL);
        else if (ph == 1) {
            drawLine(s, cx+offX, bodyTop-2, cx+offX, headY-24, 3, COL_NAIL_B);
            fillOval(s, cx+offX-2, headY-26, 10, 6, COL_SLASH);
        } else
            drawLine(s, cx+offX+2, bodyTop, cx+offX-4, headY-12, 2, COL_NAIL);
    } else if (anim == PlayerAnim::ATTACK_D) {
        int ph = frame % 3;
        if (ph == 0)
            drawLine(s, cx+offX+2, bodyTop+14, cx+offX+4, bodyTop+26, 2, COL_NAIL);
        else if (ph == 1) {
            drawLine(s, cx+offX, bodyTop+16, cx+offX, bodyTop+28, 3, COL_NAIL_B);
            fillOval(s, cx+offX-2, bodyTop+26, 10, 6, COL_SLASH);
        } else
            drawLine(s, cx+offX+2, bodyTop+14, cx+offX-4, bodyTop+22, 2, COL_NAIL);
    } else if (anim == PlayerAnim::CAST) {
        int ph = frame % 4;
        if (ph == 1 || ph == 2) {
            fillCircle(s, cx+offX+10, headY-2, 4, COL_SOUL);
            fillCircle(s, cx+offX-10, headY-2, 4, COL_SOUL);
        }
        if (ph == 2) {
            fillCircle(s, cx+offX+14, headY, 3, COL_SOUL_B);
            fillCircle(s, cx+offX-14, headY, 3, COL_SOUL_B);
        }
        if (ph == 3)
            fillCircle(s, cx+offX+18, headY+2, 2, COL_SOUL);
    } else if (anim == PlayerAnim::HURT && frame == 0) {
        // White flash overlay on mask
        fillOval(s, cx+offX, headY, 16, 13, C(255, 255, 255, 150));
    } else {
        // Idle nail — held beside body
        drawLine(s, cx+offX+7, bodyTop+2, cx+offX+2, headY-6, 1, COL_NAIL);
        drawLine(s, cx+offX+7, bodyTop+2, cx+offX+2, headY-6, 1, COL_NAIL_B);
    }
}

// ---- ENEMY DRAWING ----
void SpriteManager::drawMeleeEnemy(SDL_Surface* s, int frame, EnemyAnim anim) {
    int cx = ENEMY_SPR_W / 2;
    int offY = (anim == EnemyAnim::HURT) ? ((frame == 0) ? 3 : 0) : 0;

    if (anim == EnemyAnim::IDLE) offY += (frame % 2 == 0) ? 0 : 1;
    else if (anim == EnemyAnim::WALK) {
        static const int wc[] = {0, -1, 0, 1};
        offY += wc[frame % 4];
    }

    // Body — large round shell
    fillOval(s, cx, 22 + offY, 14, 13, COL_MELEE_BODY);
    fillOval(s, cx, 20 + offY, 12, 10, COL_MELEE_L); // highlight
    // Shell pattern — dark ridges
    fillOval(s, cx, 22 + offY, 8, 3, COL_MELEE_D);
    fillOval(s, cx, 26 + offY, 6, 3, COL_MELEE_D);

    // Head
    fillCircle(s, cx, 10 + offY, 7, COL_MELEE_BODY);
    fillCircle(s, cx, 9 + offY, 5, COL_MELEE_L);

    // Eyes — bright yellow
    fillOval(s, cx-3, 8+offY, 3, 3, COL_MELEE_EYE);
    fillOval(s, cx+3, 8+offY, 3, 3, COL_MELEE_EYE);

    // Mandibles
    fillTriangle(s, cx-4, 14+offY, cx-7, 18+offY, cx-1, 14+offY, COL_MELEE_LEG);
    fillTriangle(s, cx+4, 14+offY, cx+7, 18+offY, cx+1, 14+offY, COL_MELEE_LEG);

    // Legs
    int lo = (anim == EnemyAnim::WALK) ? ((frame % 2) * 3) : 0;
    fillOval(s, cx-10, 32+offY+lo, 3, 7, COL_MELEE_LEG);
    fillOval(s, cx+10, 32+offY-lo, 3, 7, COL_MELEE_LEG);
    fillOval(s, cx-5, 34+offY-lo, 3, 6, COL_MELEE_LEG);
    fillOval(s, cx+5, 34+offY+lo, 3, 6, COL_MELEE_LEG);

    if (anim == EnemyAnim::HURT && frame == 0)
        fillOval(s, cx, 22+offY, 16, 15, C(255, 255, 255, 160));
}

void SpriteManager::drawRangedEnemy(SDL_Surface* s, int frame, EnemyAnim anim) {
    int cx = ENEMY_SPR_W / 2;
    int offY = (anim == EnemyAnim::HURT) ? ((frame == 0) ? 3 : 0) : 0;

    if (anim == EnemyAnim::IDLE) offY += (frame % 2 == 0) ? 0 : 1;
    else if (anim == EnemyAnim::WALK) {
        static const int wc[] = {0, -1, 0, 1};
        offY += wc[frame % 4];
    }

    // Body — pill-shaped, floating
    fillOval(s, cx, 24 + offY, 10, 14, COL_RANGED_BODY);
    fillOval(s, cx, 22 + offY, 8, 11, COL_RANGED_L);
    fillOval(s, cx, 26 + offY, 6, 6, COL_RANGED_D);

    // Head
    fillCircle(s, cx, 12 + offY, 7, COL_RANGED_BODY);
    fillCircle(s, cx, 11 + offY, 5, COL_RANGED_L);

    // Eyes
    fillOval(s, cx-3, 11+offY, 3, 3, COL_RANGED_EYE);
    fillOval(s, cx+3, 11+offY, 3, 3, COL_RANGED_EYE);

    // Weapon appendage
    int gs = (frame % 2 == 0) ? -1 : 1;
    fillOval(s, cx+11, 16+offY, 7, 4, COL_RANGED_GUN);
    fillOval(s, cx+15, 16+offY, 3, 3, COL_RANGED_D);
    fillCircle(s, cx+18, 16+offY, 3, COL_RANGED_BODY);

    // Antennae
    drawLine(s, cx-2, 6+offY, cx-5, 1+offY, 1, COL_RANGED_LEG);
    drawLine(s, cx+2, 6+offY, cx+5, 1+offY, 1, COL_RANGED_LEG);

    // Wispy legs
    fillOval(s, cx-4, 36+offY, 2, 4, COL_RANGED_LEG);
    fillOval(s, cx+4, 36+offY, 2, 4, COL_RANGED_LEG);

    if (anim == EnemyAnim::HURT && frame == 0)
        fillOval(s, cx, 24+offY, 12, 16, C(255, 255, 255, 160));
}

// ---- Store helpers ----
void SpriteManager::setPlayerTex(PlayerAnim anim, int frame, bool facingRight, SDL_Surface* src) {
    int a = (int)anim, f = frame, d = facingRight ? 0 : 1;
    if (mPlayerTex[a][f][d]) SDL_DestroyTexture(mPlayerTex[a][f][d]);
    mPlayerTex[a][f][d] = SDL_CreateTextureFromSurface(renderer, src);
    if (mPlayerTex[a][f][d])
        SDL_SetTextureScaleMode(mPlayerTex[a][f][d], SDL_ScaleModeNearest);
}

void SpriteManager::setEnemyTex(bool melee, EnemyAnim anim, int frame, bool facingRight, SDL_Surface* src) {
    int t = melee ? 0 : 1, a = (int)anim, f = frame, d = facingRight ? 0 : 1;
    if (mEnemyTex[t][a][f][d]) SDL_DestroyTexture(mEnemyTex[t][a][f][d]);
    mEnemyTex[t][a][f][d] = SDL_CreateTextureFromSurface(renderer, src);
    if (mEnemyTex[t][a][f][d])
        SDL_SetTextureScaleMode(mEnemyTex[t][a][f][d], SDL_ScaleModeNearest);
}

// ---- Runtime resource path (avoids compile-time Chinese-path encoding issues) ----
// ---- PNG loading helpers ----
SDL_Texture* SpriteManager::loadTexture(const char* path) {
    SDL_Surface* s = IMG_Load(path);
    if (!s) {
        printf("IMG_Load failed: %s (%s)\n", path, IMG_GetError());
        return nullptr;
    }
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, s);
    SDL_FreeSurface(s);
    if (!tex) {
        printf("CreateTexture failed: %s\n", SDL_GetError());
        return nullptr;
    }
    SDL_SetTextureScaleMode(tex, SDL_ScaleModeNearest);
    return tex;
}

// Load numbered PNG frames: {subdir}/1.PNG, 2.PNG, ... count.PNG
void SpriteManager::loadPlayerAnimSeq(PlayerAnim anim, const char* subdir, int count) {
    char path[512], subpath[256];
    for (int f = 0; f < count; ++f) {
        snprintf(subpath, sizeof(subpath), "Sprites/Player/%s/%d.PNG", subdir, f + 1);
        buildResourcePath(path, sizeof(path), subpath);
        SDL_Surface* s = IMG_Load(path);
        if (!s) {
            printf("Failed to load: %s\n", path);
            continue;
        }
        setPlayerTex(anim, f, false, s);   // original PNGs face left
        SDL_Surface* fl = flipSurface(s);
        setPlayerTex(anim, f, true, fl);   // flipped faces right
        SDL_FreeSurface(fl);
        SDL_FreeSurface(s);
    }
}

// Load frames with custom format: {subdir}/{prefix}{index}{suffix}
void SpriteManager::loadPlayerAnimFmt(PlayerAnim anim, const char* subdir,
                                     const char* prefix, const char* suffix,
                                     int startIdx, int count, int zeroPad) {
    char path[512], subpath[256];
    for (int f = 0; f < count; ++f) {
        if (zeroPad > 0)
            snprintf(subpath, sizeof(subpath), "Sprites/Player/%s/%s%0*d%s",
                     subdir, prefix, zeroPad, startIdx + f, suffix);
        else
            snprintf(subpath, sizeof(subpath), "Sprites/Player/%s/%s%d%s",
                     subdir, prefix, startIdx + f, suffix);
        buildResourcePath(path, sizeof(path), subpath);
        SDL_Surface* s = IMG_Load(path);
        if (!s) {
            printf("Failed to load: %s\n", path);
            continue;
        }
        setPlayerTex(anim, f, false, s);   // original PNGs face left
        SDL_Surface* fl = flipSurface(s);
        setPlayerTex(anim, f, true, fl);   // flipped faces right
        SDL_FreeSurface(fl);
        SDL_FreeSurface(s);
    }
}

// ---- Generators ----
void SpriteManager::genPlayerSprites() {
    // Load PNG sprites from resource directory
    loadPlayerAnimSeq(PlayerAnim::IDLE,       "Idle", 9);
    loadPlayerAnimSeq(PlayerAnim::WALK,       "Run", 8);
    loadPlayerAnimSeq(PlayerAnim::JUMP,       "Jump/Up", 9);
    loadPlayerAnimSeq(PlayerAnim::FALL,       "Jump/Repeat", 3);
    loadPlayerAnimSeq(PlayerAnim::WALL_SLIDE, "Jump/Repeat", 3);
    loadPlayerAnimSeq(PlayerAnim::CLIMB,      "Climb/Climb", 3);
    loadPlayerAnimSeq(PlayerAnim::WALL_JUMP,  "Climb/ClimbJump", 3);

    // Double jump with wing spread
    loadPlayerAnimFmt(PlayerAnim::DOUBLE_JUMP, "Jump/JumpTwo", "", ".PNG", 1, 4, 2);

    // Landing buffer animation (SoftLand 3 frames)
    loadPlayerAnimSeq(PlayerAnim::LAND, "Jump/SoftLand", 3);

    // Slash VFX — load split sprite sheets (top half=early, bottom half=late)
    {
        // Horizontal slash: 160x251 → two 160x125 slices
        char path[512];
        buildResourcePath(path, sizeof(path), "Sprites/Knight/Attack/Attack/1/lr1.png");
        SDL_Surface* sheet = IMG_Load(path);
        if (sheet) {
            int halfH = sheet->h / 2;
            for (int i = 0; i < 2; ++i) {
                SDL_Surface* slice = makeSurface(sheet->w, halfH);
                SDL_Rect srcRect = { 0, i * halfH, sheet->w, halfH };
                SDL_BlitSurface(sheet, &srcRect, slice, nullptr);
                mSlashFxH[i] = SDL_CreateTextureFromSurface(renderer, slice);
                if (mSlashFxH[i])
                    SDL_SetTextureScaleMode(mSlashFxH[i], SDL_ScaleModeNearest);
                SDL_FreeSurface(slice);
            }
            SDL_FreeSurface(sheet);
        } else { printf("Failed to load lr1.png\n"); }

        // Up slash: 196x434 → two 196x217 slices
        buildResourcePath(path, sizeof(path), "Sprites/Knight/Attack/Up/up.png");
        sheet = IMG_Load(path);
        if (sheet) {
            int halfH = sheet->h / 2;
            for (int i = 0; i < 2; ++i) {
                SDL_Surface* slice = makeSurface(sheet->w, halfH);
                SDL_Rect srcRect = { 0, i * halfH, sheet->w, halfH };
                SDL_BlitSurface(sheet, &srcRect, slice, nullptr);
                mSlashFxU[i] = SDL_CreateTextureFromSurface(renderer, slice);
                if (mSlashFxU[i])
                    SDL_SetTextureScaleMode(mSlashFxU[i], SDL_ScaleModeNearest);
                SDL_FreeSurface(slice);
            }
            SDL_FreeSurface(sheet);
        } else { printf("Failed to load up.png\n"); }

        // Down slash: 166x490 → two 166x245 slices
        buildResourcePath(path, sizeof(path), "Sprites/Knight/Attack/Down/down.png");
        sheet = IMG_Load(path);
        if (sheet) {
            int halfH = sheet->h / 2;
            for (int i = 0; i < 2; ++i) {
                SDL_Surface* slice = makeSurface(sheet->w, halfH);
                SDL_Rect srcRect = { 0, i * halfH, sheet->w, halfH };
                SDL_BlitSurface(sheet, &srcRect, slice, nullptr);
                mSlashFxD[i] = SDL_CreateTextureFromSurface(renderer, slice);
                if (mSlashFxD[i])
                    SDL_SetTextureScaleMode(mSlashFxD[i], SDL_ScaleModeNearest);
                SDL_FreeSurface(slice);
            }
            SDL_FreeSurface(sheet);
        } else { printf("Failed to load down.png\n"); }
    }

    // Horizontal attack: load right-facing sprites directly
    {
        char path[512], subpath[256];
        for (int f = 0; f < 5; ++f) {
            snprintf(subpath, sizeof(subpath), "Sprites/Player/Attack/AttackRight/%d.PNG", f + 1);
            buildResourcePath(path, sizeof(path), subpath);
            SDL_Surface* s = IMG_Load(path);
            if (s) {
                setPlayerTex(PlayerAnim::ATTACK_H, f, true, s);
                SDL_FreeSurface(s);
            } else {
                printf("Failed to load: %s\n", path);
            }
            snprintf(subpath, sizeof(subpath), "Sprites/Player/Attack/AttackLeft/%d.PNG", f + 1);
            buildResourcePath(path, sizeof(path), subpath);
            s = IMG_Load(path);
            if (s) {
                setPlayerTex(PlayerAnim::ATTACK_H, f, false, s);
                SDL_FreeSurface(s);
            } else {
                printf("Failed to load: %s\n", path);
            }
        }
    }

    // Vertical attacks (use same sprites for both facings, flipped for left)
    loadPlayerAnimSeq(PlayerAnim::ATTACK_U, "Attack/AttackUp", 5);
    loadPlayerAnimSeq(PlayerAnim::ATTACK_D, "Attack/AttackDown", 5);

    // CAST: use Focus/Recover sprites (4 frames, zero-padded: Recover01.PNG)
    loadPlayerAnimFmt(PlayerAnim::CAST, "Focus", "Recover", ".PNG", 1, 4, 2);

    // HURT: Hit.png, Hit2.png, Hit3.png, Hit4.png
    {
        char path[512], subpath[256];
        for (int f = 0; f < 4; ++f) {
            if (f == 0)
                snprintf(subpath, sizeof(subpath), "Sprites/Player/Hit/Hit.png");
            else
                snprintf(subpath, sizeof(subpath), "Sprites/Player/Hit/Hit%d.png", f + 1);
            buildResourcePath(path, sizeof(path), subpath);
            SDL_Surface* s = IMG_Load(path);
            if (!s) {
                printf("Failed to load: %s\n", path);
                continue;
            }
            setPlayerTex(PlayerAnim::HURT, f, false, s);  // original faces left
            SDL_Surface* fl = flipSurface(s);
            setPlayerTex(PlayerAnim::HURT, f, true, fl);   // flipped faces right
            SDL_FreeSurface(fl);
            SDL_FreeSurface(s);
        }
    }

    // ---- Procedural fallback & debug: fill any missing textures ----
    {
        const char* animNames[] = {
            "IDLE", "WALK", "JUMP", "FALL", "WALL_SLIDE", "CLIMB",
            "ATTACK_H", "ATTACK_U", "ATTACK_D", "CAST", "HURT",
            "DOUBLE_JUMP", "LAND", "WALL_JUMP"
        };
        for (int a = 0; a < 14; ++a) {
            int missing = 0;
            int fc = mPlayerAnims[a].frameCount;
            for (int f = 0; f < fc; ++f) {
                for (int d = 0; d < 2; ++d) {
                    if (mPlayerTex[a][f][d] == nullptr) {
                        ++missing;
                        SDL_Surface* s = makeSurface(SPR_W, SPR_H);
                        drawKnight(s, f, (PlayerAnim)a);
                        if (d == 1) { // left-facing: flip
                            SDL_Surface* fl = flipSurface(s);
                            setPlayerTex((PlayerAnim)a, f, false, fl);
                            SDL_FreeSurface(fl);
                        } else {
                            setPlayerTex((PlayerAnim)a, f, true, s);
                        }
                        SDL_FreeSurface(s);
                    }
                }
            }
            if (missing > 0)
                printf("WARNING: %s — %d/%d textures missing, using procedural fallback\n",
                       animNames[a], missing, fc * 2);
        }
    }
}

void SpriteManager::genEnemySprites() {
    for (int t = 0; t < 2; ++t) {
        bool melee = (t == 0);
        EnemyAnim anims[] = { EnemyAnim::IDLE, EnemyAnim::WALK, EnemyAnim::HURT };
        for (auto anim : anims) {
            int fc = mEnemyAnims[(int)anim].frameCount;
            for (int f = 0; f < fc; ++f) {
                SDL_Surface* s = makeSurface(ENEMY_SPR_W, ENEMY_SPR_H);
                if (melee) drawMeleeEnemy(s, f, anim);
                else       drawRangedEnemy(s, f, anim);
                setEnemyTex(melee, anim, f, true, s);
                SDL_Surface* fl = flipSurface(s);
                setEnemyTex(melee, anim, f, false, fl);
                SDL_FreeSurface(fl);
                SDL_FreeSurface(s);
            }
        }
    }
}

void SpriteManager::genTileSprites() {
    // Ground
    {
        SDL_Surface* s = makeSurface(TILE_SPR_W, TILE_SPR_H);
        SDL_FillRect(s, nullptr, COL_GROUND);
        for (int i = 0; i < 35; ++i) {
            int px = (i*37+11)%TILE_SPR_W, py = (i*53+7)%TILE_SPR_H;
            fillCircle(s, px, py, 1+(i%3), COL_GROUND_D);
        }
        for (int i = 0; i < 18; ++i) {
            int px = (i*29+5)%TILE_SPR_W, py = (i*41+13)%TILE_SPR_H;
            fillCircle(s, px, py, 1, COL_GROUND_L);
        }
        for (int x = 0; x < TILE_SPR_W; ++x) {
            SDL_LockSurface(s);
            ((Uint32*)s->pixels)[x] = COL_GROUND_L;
            ((Uint32*)s->pixels)[TILE_SPR_W + x] = COL_GROUND_L;
            SDL_UnlockSurface(s);
        }
        mTileGround = SDL_CreateTextureFromSurface(renderer, s);
        SDL_SetTextureScaleMode(mTileGround, SDL_ScaleModeNearest);
        SDL_FreeSurface(s);
    }
    // Wall
    {
        SDL_Surface* s = makeSurface(TILE_SPR_W, TILE_SPR_H);
        SDL_FillRect(s, nullptr, COL_WALL);
        for (int row = 0; row < TILE_SPR_H; row += 8) {
            int off = (row/8)%2==0 ? 0 : 8;
            for (int col = off; col < TILE_SPR_W; col += 16) {
                SDL_LockSurface(s);
                Uint32* p = (Uint32*)s->pixels;
                int pitch = s->pitch/4;
                for (int x = col; x < std::min(col+15, TILE_SPR_W); ++x) {
                    int idx = (row+7)*pitch + x;
                    if (idx >= 0 && idx < TILE_SPR_W*TILE_SPR_H) p[idx] = COL_WALL_D;
                }
                SDL_UnlockSurface(s);
            }
        }
        mTileWall = SDL_CreateTextureFromSurface(renderer, s);
        SDL_SetTextureScaleMode(mTileWall, SDL_ScaleModeNearest);
        SDL_FreeSurface(s);
    }
    // Platform
    {
        SDL_Surface* s = makeSurface(TILE_SPR_W, TILE_SPR_H);
        SDL_FillRect(s, nullptr, COL_PLAT);
        for (int i = 0; i < 5; ++i) {
            int y = 4 + i*6;
            SDL_LockSurface(s);
            Uint32* p = (Uint32*)s->pixels;
            int pitch = s->pitch/4;
            for (int x = 2; x < TILE_SPR_W-2; ++x) p[y*pitch+x] = COL_PLAT_D;
            SDL_UnlockSurface(s);
        }
        mTilePlatform = SDL_CreateTextureFromSurface(renderer, s);
        SDL_SetTextureScaleMode(mTilePlatform, SDL_ScaleModeNearest);
        SDL_FreeSurface(s);
    }
    // Ladder
    {
        SDL_Surface* s = makeSurface(TILE_SPR_W, TILE_SPR_H);
        SDL_FillRect(s, nullptr, COL_TRANS);
        for (int i = 0; i < 8; ++i) {
            SDL_LockSurface(s);
            Uint32* p = (Uint32*)s->pixels;
            int pitch = s->pitch/4, y = i*4;
            for (int x = 2; x < TILE_SPR_W-2; ++x) p[y*pitch+x] = COL_LADDER_D;
            SDL_UnlockSurface(s);
        }
        for (int r = 0; r < TILE_SPR_H; ++r) {
            SDL_LockSurface(s);
            Uint32* p = (Uint32*)s->pixels;
            int pitch = s->pitch/4;
            for (int x = 4; x <= 7; ++x) p[r*pitch+x] = COL_LADDER;
            for (int x = TILE_SPR_W-8; x <= TILE_SPR_W-5; ++x) p[r*pitch+x] = COL_LADDER;
            SDL_UnlockSurface(s);
        }
        for (int r = 3; r < TILE_SPR_H; r += 6) {
            SDL_LockSurface(s);
            Uint32* p = (Uint32*)s->pixels;
            int pitch = s->pitch/4;
            for (int x = 5; x < TILE_SPR_W-5; ++x) p[r*pitch+x] = COL_LADDER;
            SDL_UnlockSurface(s);
        }
        fillOval(s, 2, 9, 4, 3, COL_LEAF);
        fillOval(s, TILE_SPR_W-3, 19, 4, 3, COL_LEAF);
        fillOval(s, 3, 27, 3, 4, COL_LEAF);
        mTileLadder = SDL_CreateTextureFromSurface(renderer, s);
        SDL_SetTextureScaleMode(mTileLadder, SDL_ScaleModeNearest);
        SDL_FreeSurface(s);
    }
}

void SpriteManager::genProjectileSprites() {
    // Player soul projectile
    {
        SDL_Surface* s = makeSurface(20, 20);
        fillCircle(s, 10, 10, 8, COL_SOUL);
        fillCircle(s, 10, 10, 5, C(120, 200, 255, 255));
        fillCircle(s, 10, 10, 3, COL_WHITE);
        mProjPlayer = SDL_CreateTextureFromSurface(renderer, s);
        SDL_SetTextureScaleMode(mProjPlayer, SDL_ScaleModeNearest);
        SDL_FreeSurface(s);
    }
    // Enemy projectile
    {
        SDL_Surface* s = makeSurface(16, 16);
        fillCircle(s, 8, 8, 6, C(255, 110, 30, 255));
        fillCircle(s, 8, 8, 4, C(255, 170, 60, 255));
        fillCircle(s, 8, 8, 2, C(255, 240, 180, 255));
        mProjEnemy = SDL_CreateTextureFromSurface(renderer, s);
        SDL_SetTextureScaleMode(mProjEnemy, SDL_ScaleModeNearest);
        SDL_FreeSurface(s);
    }
}

// ---- Accessors ----
SDL_Texture* SpriteManager::getPlayerTex(PlayerAnim anim, int frame, bool facingRight) const {
    int a = (int)anim, f = frame % mPlayerAnims[a].frameCount, d = facingRight ? 0 : 1;
    return mPlayerTex[a][f][d];
}
int SpriteManager::getPlayerFrameCount(PlayerAnim anim) const {
    return mPlayerAnims[(int)anim].frameCount;
}
int SpriteManager::getPlayerFrameDuration(PlayerAnim anim) const {
    return mPlayerAnims[(int)anim].frameDuration;
}
bool SpriteManager::isPlayerAnimLooping(PlayerAnim anim) const {
    return mPlayerAnims[(int)anim].loop;
}
SDL_Texture* SpriteManager::getEnemyTex(bool melee, EnemyAnim anim, int frame, bool facingRight) const {
    int t = melee ? 0 : 1, a = (int)anim, f = frame % mEnemyAnims[a].frameCount, d = facingRight ? 0 : 1;
    return mEnemyTex[t][a][f][d];
}
int SpriteManager::getEnemyFrameCount(EnemyAnim anim) const {
    return mEnemyAnims[(int)anim].frameCount;
}
int SpriteManager::getEnemyFrameDuration(EnemyAnim anim) const {
    return mEnemyAnims[(int)anim].frameDuration;
}

SDL_Texture* SpriteManager::getTileTex(TileType type) const {
    switch (type) {
        case TileType::SOLID:      return mTileGround;
        case TileType::WALL_CLIMB: return mTileWall;
        case TileType::PLATFORM:   return mTilePlatform;
        case TileType::LADDER:     return mTileLadder;
        default: return nullptr;
    }
}

SDL_Texture* SpriteManager::getProjectileTex(ProjectileOwner owner) const {
    return (owner == ProjectileOwner::PLAYER) ? mProjPlayer : mProjEnemy;
}

SDL_Texture* SpriteManager::getSlashTex(LookDir dir, int phase) const {
    switch (dir) {
        case LookDir::UP:   return mSlashFxU[phase];
        case LookDir::DOWN: return mSlashFxD[phase];
        default:            return mSlashFxH[phase];
    }
}
