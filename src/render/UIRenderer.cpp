#include "render/UIRenderer.h"
#include "entities/Player.h"

void UIRenderer::render(SDL_Renderer* renderer, const Player& player) {
    const int MASK_SIZE = 20, MASK_GAP = 4, UI_X = 20, UI_Y = 20;

    for (int i = 0; i < player.getMaxHP(); ++i) {
        SDL_FRect m = { (float)(UI_X + i * (MASK_SIZE + MASK_GAP)), (float)UI_Y,
                        (float)MASK_SIZE, (float)MASK_SIZE };

        if (i < player.getHP()) {
            SDL_SetRenderDrawColor(renderer, 240, 240, 250, 255);
            SDL_RenderFillRectF(renderer, &m);
            SDL_SetRenderDrawColor(renderer, 200, 200, 210, 255);
            SDL_RenderDrawRectF(renderer, &m);
            SDL_SetRenderDrawColor(renderer, 20, 20, 30, 255);
            SDL_FRect eye = { m.x + 6, m.y + 5, m.w - 12, m.h - 10 };
            SDL_RenderFillRectF(renderer, &eye);
        } else {
            SDL_SetRenderDrawColor(renderer, ColorConfig::HP_EMPTY.r, ColorConfig::HP_EMPTY.g,
                                   ColorConfig::HP_EMPTY.b, ColorConfig::HP_EMPTY.a);
            SDL_RenderFillRectF(renderer, &m);
            SDL_SetRenderDrawColor(renderer, 100, 100, 100, 255);
            SDL_RenderDrawRectF(renderer, &m);
        }
    }

    const int SOUL_X = UI_X, SOUL_Y = UI_Y + MASK_SIZE + 12;
    const int SOUL_W = 120, SOUL_H = 14;

    SDL_SetRenderDrawColor(renderer, 20, 20, 35, 255);
    SDL_FRect sbg = { (float)SOUL_X, (float)SOUL_Y, (float)SOUL_W, (float)SOUL_H };
    SDL_RenderFillRectF(renderer, &sbg);

    float sr = (float)player.getSoul() / player.getMaxSoul();
    if (sr > 0) {
        SDL_SetRenderDrawColor(renderer, 60, 140, 240, 255);
        SDL_FRect sfill = { (float)SOUL_X, (float)SOUL_Y, SOUL_W * sr, (float)SOUL_H };
        SDL_RenderFillRectF(renderer, &sfill);
        if (sr > 0.3f) {
            SDL_SetRenderDrawColor(renderer, 100, 180, 255, 120);
            SDL_FRect sglow = { (float)SOUL_X, (float)SOUL_Y, SOUL_W * sr, 4.0f };
            SDL_RenderFillRectF(renderer, &sglow);
        }
    }

    SDL_SetRenderDrawColor(renderer, 120, 120, 140, 255);
    SDL_RenderDrawRectF(renderer, &sbg);
}
