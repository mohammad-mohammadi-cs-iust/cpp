cmake_minimum_required(VERSION 3.14)
project(GemCascade VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

set(SOURCES
    src/main.cpp
    src/core/Gem.cpp
    #src/core/Match.cpp
    src/core/Board.cpp
    src/core/GameState.cpp
    src/core/Game.cpp
    src/utils/Random.cpp
    src/utils/Timer.cpp
    src/utils/ANSI.cpp
    src/engine/MatchFinder.cpp
    src/engine/MoveValidator.cpp
    src/engine/GravityEngine.cpp
    src/engine/ShuffleEngine.cpp
    src/engine/ScoringSystem.cpp
    src/engine/HintSystem.cpp
    src/powerups/Bomb.cpp
    src/powerups/Rocket.cpp
    src/powerups/PowerUpManager.cpp
    src/io/ConsoleUI.cpp
    src/io/InputHandler.cpp
    src/io/SaveManager.cpp
)

add_executable(gem_cascade ${SOURCES})

set_target_properties(gem_cascade PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)