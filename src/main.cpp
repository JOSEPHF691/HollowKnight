#include "engine/Engine.h"
#include "audio/AudioManager.h"
#include "game/GameMode.h"
#include <cstdio>

int main(int argc, char* argv[]) {
    Engine engine;
    if (!engine.init()) {
        printf("Failed to initialize engine.\n");
        return 1;
    }

    AudioManager audio;

    GameMode game(engine, audio);
    if (!game.init()) {
        printf("Failed to initialize game.\n");
        return 1;
    }

    game.run();
    return 0;
}
