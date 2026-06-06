#pragma once

#include "core/GameState.hpp"
#include "io/ConsoleUI.hpp"
#include "io/InputHandler.hpp"
#include "io/SaveManager.hpp"
#include "engine/MatchFinder.hpp"
#include "engine/MoveValidator.hpp"
#include "engine/GravityEngine.hpp"
#include "engine/ShuffleEngine.hpp"
#include "engine/ScoringSystem.hpp"
#include "engine/HintSystem.hpp"
#include "powerups/PowerUpManager.hpp"

class Game {
private:
    GameState state;
    
    ConsoleUI ui;
    InputHandler inputHandler;
    SaveManager saveManager;
    
    MatchFinder matchFinder;
    MoveValidator moveValidator;
    GravityEngine gravityEngine;
    ShuffleEngine shuffleEngine;
    ScoringSystem scoringSystem;
    HintSystem hintSystem;
    PowerUpManager powerUpManager;
    
    bool running;
    
public:
    Game();
    
    void run();
    void showMainMenu();
    void startNewGame();
    void loadLastGame();
    
private:
    void gameLoop();
    
    void handlePlayerCommand();
    void handleMove(const Position& first, const Position& second);
    
    void resolveBoardAfterMove();
    void processChainReactions(int chainIndex);
    
    void checkAndResolveDeadlock();
    
    void saveGame();
    void quitGame();
    
    void handleBomb(const PlayerCommand& cmd);
    void handleRocket(const PlayerCommand& cmd);
    void handleHint();
};