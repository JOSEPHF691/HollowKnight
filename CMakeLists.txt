cmake_minimum_required(VERSION 3.20)
project(HollowKnight LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# SDL2 paths (vcpkg x64-windows-static)
set(SDL2_ROOT "C:/vcpkg/installed/x64-windows-static")
set(SDL2_INCLUDE_DIRS "${SDL2_ROOT}/include/SDL2")
set(SDL2_LIBRARIES
    "${SDL2_ROOT}/lib/SDL2-static.lib"
    "${SDL2_ROOT}/lib/SDL2_image-static.lib"
    "${SDL2_ROOT}/lib/SDL2_mixer-static.lib"
    "${SDL2_ROOT}/lib/libpng16.lib"
    "${SDL2_ROOT}/lib/zs.lib"
    "${SDL2_ROOT}/lib/ogg.lib"
    "${SDL2_ROOT}/lib/vorbis.lib"
    "${SDL2_ROOT}/lib/vorbisfile.lib"
    "${SDL2_ROOT}/lib/vorbisenc.lib"
    "${SDL2_ROOT}/lib/libwavpack.lib"
)

add_executable(HollowKnight
    src/main.cpp
    src/engine/Engine.cpp
    src/engine/ResourcePath.cpp
    src/audio/AudioManager.cpp
    src/core/InputManager.cpp
    src/render/SpriteManager.cpp
    src/render/Camera.cpp
    src/render/UIRenderer.cpp
    # EnemySpawner is now header-only (inline)
    src/world/Map.cpp
    src/entities/Player.cpp
    src/entities/Enemy.cpp
    src/systems/PhysicsSystem.cpp
    src/systems/CombatSystem.cpp
    src/systems/ProjectileSystem.cpp
    src/game/GameMode.cpp
)

target_include_directories(HollowKnight PRIVATE src ${SDL2_INCLUDE_DIRS})
target_link_libraries(HollowKnight PRIVATE
    ${SDL2_LIBRARIES}
    winmm imm32 version setupapi ole32 oleaut32 shell32 user32 gdi32
)

# 将非编译文件也加入 VS 解决方案浏览器（仅浏览，不参与编译）
file(GLOB_RECURSE PROJECT_FILES
    "${CMAKE_SOURCE_DIR}/*.md"
    "${CMAKE_SOURCE_DIR}/*.py"
    "${CMAKE_SOURCE_DIR}/hollow-knight-resource-main/*"
)
list(FILTER PROJECT_FILES EXCLUDE REGEX ".*\.(git|gitignore)$")
target_sources(HollowKnight PRIVATE ${PROJECT_FILES})
source_group(TREE "${CMAKE_SOURCE_DIR}" FILES ${PROJECT_FILES})
