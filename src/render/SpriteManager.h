#pragma once
#include "core/Config.h"

struct AnimDef {
    int frameCount;
    int frameDuration;
    bool loop;
};

class SpriteManager {
public:
    SpriteManager(SDL_Renderer* renderer);
    ~SpriteManager();

    SDL_Texture* getPlayerTex(PlayerAnim anim, int frame, bool facingRight) const;
    int getPlayerFrameCount(PlayerAnim anim) const;
    int getPlayerFrameDuration(PlayerAnim anim) const;
    bool isPlayerAnimLooping(PlayerAnim anim) const;

    SDL_Texture* getEnemyTex(bool melee, EnemyAnim anim, int frame, bool facingRight) const;
    int getEnemyFrameCount(EnemyAnim anim) const;
    int getEnemyFrameDuration(EnemyAnim anim) const;

    SDL_Texture* getTileTex(TileType type) const;
    SDL_Texture* getProjectileTex(ProjectileOwner owner) const;
    SDL_Texture* getSlashTex(LookDir dir, int phase) const;

private:
    SDL_Renderer* renderer;

    SDL_Texture* mPlayerTex[16][16][2] = {};
    AnimDef mPlayerAnims[16];

    SDL_Texture* mEnemyTex[2][3][8][2] = {};
    AnimDef mEnemyAnims[3];

    SDL_Texture* mTileGround = nullptr;
    SDL_Texture* mTileWall = nullptr;
    SDL_Texture* mTilePlatform = nullptr;
    SDL_Texture* mTileLadder = nullptr;
    SDL_Texture* mProjPlayer = nullptr;
    SDL_Texture* mProjEnemy = nullptr;
    SDL_Texture* mSlashFxH[2] = {};
    SDL_Texture* mSlashFxU[2] = {};
    SDL_Texture* mSlashFxD[2] = {};

    SDL_Texture* makeTexture(int w, int h);
    void blitSurface(SDL_Surface* src, SDL_Surface* dst, int dx, int dy);
    SDL_Surface* makeSurface(int w, int h);

    void fillCircle(SDL_Surface* s, int cx, int cy, int r, Uint32 color);
    void fillOval(SDL_Surface* s, int cx, int cy, int rx, int ry, Uint32 color);
    void fillTriangle(SDL_Surface* s, int x1, int y1, int x2, int y2, int x3, int y3, Uint32 color);
    void drawLine(SDL_Surface* s, int x1, int y1, int x2, int y2, int thick, Uint32 color);

    SDL_Texture* loadTexture(const char* path);
    void loadPlayerAnimSeq(PlayerAnim anim, const char* subdir, int count);
    void loadPlayerAnimFmt(PlayerAnim anim, const char* subdir, const char* prefix,
                           const char* suffix, int startIdx, int count, int zeroPad = 0);

    void genPlayerSprites();
    void genEnemySprites();
    void genTileSprites();
    void genProjectileSprites();

    void drawKnight(SDL_Surface* s, int frame, PlayerAnim anim);
    void drawMeleeEnemy(SDL_Surface* s, int frame, EnemyAnim anim);
    void drawRangedEnemy(SDL_Surface* s, int frame, EnemyAnim anim);

    void setPlayerTex(PlayerAnim anim, int frame, bool facingRight, SDL_Surface* src);
    void setEnemyTex(bool melee, EnemyAnim anim, int frame, bool facingRight, SDL_Surface* src);

    static constexpr Uint32 RGBA(int r, int g, int b, int a) {
        return (a << 24) | (b << 16) | (g << 8) | r;
    }
    SDL_Surface* flipSurface(SDL_Surface* src);
};
