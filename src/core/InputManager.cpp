#include "core/InputManager.h"
#include <cstring>

void InputManager::update() {
    // capture previous state for edge detection
    if (mKeystate) {
        std::memcpy(mPrevState, mKeystate, SDL_NUM_SCANCODES);
    }

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                mQuit = true;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
                    mQuit = true;
                break;
        }
    }

    mKeystate = SDL_GetKeyboardState(nullptr);
}

bool InputManager::isHeld(GameAction action) const {
    if (!mKeystate) return false;
    switch (action) {
        case GameAction::MOVE_LEFT:  return mKeystate[SDL_SCANCODE_LEFT]  || mKeystate[SDL_SCANCODE_A];
        case GameAction::MOVE_RIGHT: return mKeystate[SDL_SCANCODE_RIGHT] || mKeystate[SDL_SCANCODE_D];
        case GameAction::LOOK_UP:    return mKeystate[SDL_SCANCODE_UP]    || mKeystate[SDL_SCANCODE_W];
        case GameAction::LOOK_DOWN:  return mKeystate[SDL_SCANCODE_DOWN]  || mKeystate[SDL_SCANCODE_S];
        case GameAction::JUMP:       return mKeystate[SDL_SCANCODE_SPACE] || mKeystate[SDL_SCANCODE_Z] || mKeystate[SDL_SCANCODE_K];
        case GameAction::ATTACK:     return mKeystate[SDL_SCANCODE_J];
        case GameAction::SKILL:      return mKeystate[SDL_SCANCODE_X] || mKeystate[SDL_SCANCODE_C];
        default: return false;
    }
}

bool InputManager::isPressed(GameAction action) const {
    if (!mKeystate) return false;
    bool now = isHeld(action);
    bool prev = false;
    switch (action) {
        case GameAction::JUMP:   prev = mPrevState[SDL_SCANCODE_SPACE] || mPrevState[SDL_SCANCODE_Z] || mPrevState[SDL_SCANCODE_K]; break;
        case GameAction::ATTACK: prev = mPrevState[SDL_SCANCODE_J]; break;
        case GameAction::SKILL:  prev = mPrevState[SDL_SCANCODE_X] || mPrevState[SDL_SCANCODE_C]; break;
        default: return false;
    }
    return now && !prev;
}

LookDir InputManager::getLookDir() const {
    bool up   = isHeld(GameAction::LOOK_UP);
    bool down = isHeld(GameAction::LOOK_DOWN);
    if (up && !down)       return LookDir::UP;
    else if (down && !up)  return LookDir::DOWN;
    else                   return LookDir::HORIZONTAL;
}
