#include "engine/ResourcePath.h"
#include <SDL.h>
#include <cstdio>
#include <sys/stat.h>

static bool fileExists(const char* path) {
    struct stat st;
    return stat(path, &st) == 0;
}

void buildResourcePath(char* out, int outSize, const char* subpath) {
    char* base = SDL_GetBasePath();

    // Try multiple relative levels — VS CMake uses out/build/<config>/
    // while command-line builds use build_vs/<config>/
    const char* prefixes[] = {
        "",                // same dir as exe
        "../",             // one level up
        "../../",          // two levels up (build_vs/Debug → project root)
        "../../../",       // three levels up (out/build/x64-Debug → project root)
    };

    for (int i = 0; i < 4; ++i) {
        snprintf(out, outSize, "%s%shollow-knight-resource-main/%s",
                 base, prefixes[i], subpath);

        // Check if the directory exists (try the parent dir of the file)
        char dirCheck[512];
        snprintf(dirCheck, sizeof(dirCheck), "%s%shollow-knight-resource-main",
                 base, prefixes[i]);
        if (fileExists(dirCheck)) {
            SDL_free(base);
            return;
        }
    }

    // Fallback: use ../../ (original behavior)
    snprintf(out, outSize, "%s../../hollow-knight-resource-main/%s",
             base, subpath);
    SDL_free(base);
}
