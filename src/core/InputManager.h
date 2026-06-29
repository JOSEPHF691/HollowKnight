#pragma once
#include <SDL.h>
#include "core/Config.h"

enum class GameAction {
    MOVE_LEFT, MOVE_RIGHT, LOOK_UP, LOOK_DOWN,
    JUMP, ATTACK, SKILL, QUIT
};

class InputManager {
public:
    void update();

    bool isHeld(GameAction action) const;
    bool isPressed(GameAction action) const;  // edge-triggered
    LookDir getLookDir() const;
    bool quitRequested() const { return mQuit; }

private:
    const Uint8* mKeystate = nullptr;
    Uint8 mPrevState[SDL_NUM_SCANCODES] = {};
    bool mQuit = false;
};
