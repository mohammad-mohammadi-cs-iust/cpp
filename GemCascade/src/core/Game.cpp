#include "core/Game.hpp"
#include "core/Constants.hpp"
#include <iostream>

Game::Game() : running(false) {}

void Game::run() {
    showMainMenu();
}

void Game::showMainMenu() {
    int choice = 0;
    while (true) {
        ui.showMainMenu();
        std::cin >> choice;
        std::cin.ignore();
        
        if (choice == 1) {
            startNewGame();
            break;
        } else if (choice == 2) {
            loadLastGame();
            break;
        } else if (choice == 3) {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid choice. Press Enter to try again...";
            std::cin.get();
        }
    }
}

void Game::startNewGame() {
    state = GameState();
    running = true;
    gameLoop();
}

void Game::loadLastGame() {
    if (saveManager.saveExists()) {
        if (saveManager.load(state)) {
            ui.showMessage("Game loaded successfully!");
            running = true;
            gameLoop();
        } else {
            ui.showMessage("Failed to load game! Starting new game...");
            startNewGame();
        }
    } else {
        ui.showMessage("No saved game found! Starting new game...");
        startNewGame();
    }
}

void Game::gameLoop() {
    while (running) {
        ui.renderGame(state, "");
        handlePlayerCommand();
    }
}

void Game::handlePlayerCommand() {
    PlayerCommand cmd = inputHandler.readCommand();
    
    switch (cmd.type) {
        case CommandType::Move:
            handleMove(cmd.first, cmd.second);
            break;
            
        case CommandType::UseBomb:
            if (state.getBombCount() > 0) {
                handleBomb();
            } else {
                ui.showMessage("No bombs available! Buy one from shop.");
            }
            break;
            
        case CommandType::UseRocket:
            if (state.getRocketCount() > 0) {
                handleRocket();
            } else {
                ui.showMessage("No rockets available! Buy one from shop.");
            }
            break;
            
        case CommandType::BuyBomb:
            if (powerUpManager.buyBomb(state)) {
                ui.showMessage("Bomb purchased!");
            } else {
                ui.showMessage("Not enough points! Bomb costs " + std::to_string(Constants::BOMB_COST));
            }
            break;
            
        case CommandType::BuyRocket:
            if (powerUpManager.buyRocket(state)) {
                ui.showMessage("Rocket purchased!");
            } else {
                ui.showMessage("Not enough points! Rocket costs " + std::to_string(Constants::ROCKET_COST));
            }
            break;
            
        case CommandType::Hint:
            handleHint();
            break;
            
        case CommandType::Save:
            saveGame();
            break;
            
        case CommandType::Quit:
            quitGame();
            break;
            
        default:
            ui.showInvalidMoveMessage();
            ui.waitHalfSecond();
            break;
    }
}

void Game::handleMove(const Position& first, const Position& second) {
    if (!moveValidator.isValidMove(state.getBoard(), first, second)) {
        ui.showInvalidMoveMessage();
        ui.waitHalfSecond();
        return;
    }
    
    // اجرای حرکت
    state.getBoard().swapGems(first, second);
    resolveBoardAfterMove();
}

void Game::resolveBoardAfterMove() {
    processChainReactions(1);
    checkAndResolveDeadlock();
    saveGame(); // اتو سیو بعد از هر حرکت معتبر
}

void Game::processChainReactions(int chainIndex) {
    auto matches = matchFinder.findAllMatches(state.getBoard());
    
    if (matches.empty()) {
        return;
    }
    
    auto cellsToRemove = matchFinder.getCellsToRemove(state.getBoard(), matches);
    
    // نمایش سلول‌های حذف شده
    ui.renderBoardWithRemovedCells(state.getBoard(), cellsToRemove, state, 
                                   "Chain " + std::to_string(chainIndex));
    ui.waitHalfSecond();
    
    // حذف سلول‌ها
    for (const auto& pos : cellsToRemove) {
        state.getBoard().markEmpty(pos);
    }
    
    // محاسبه امتیاز
    int gainedScore = scoringSystem.calculateScore(static_cast<int>(cellsToRemove.size()), chainIndex);
    state.addScore(gainedScore);
    
    // اعمال جاذبه
    gravityEngine.applyGravity(state.getBoard());
    ui.renderGame(state, "Chain " + std::to_string(chainIndex) + " | +" + std::to_string(gainedScore) + " pts");
    ui.waitHalfSecond();
    
    // ادامه زنجیره
    processChainReactions(chainIndex + 1);
}

void Game::checkAndResolveDeadlock() {
    if (!shuffleEngine.hasAnyValidMove(state.getBoard())) {
        ui.showDeadlockMessage();
        ui.waitHalfSecond();
        shuffleEngine.shuffleUntilValid(state.getBoard());
        ui.renderGame(state, "Board shuffled!");
        ui.waitHalfSecond();
    }
}

void Game::saveGame() {
    if (saveManager.save(state)) {
        ui.showMessage("Game saved!");
    } else {
        ui.showMessage("Failed to save game!");
    }
}

void Game::quitGame() {
    ui.showMessage("Quitting to main menu...");
    running = false;
    showMainMenu();
}

void Game::handleBomb() {
    ui.showMessage("Enter bomb target (row col): ");
    auto cmd = inputHandler.readCommand();
    
    if (cmd.type == CommandType::UseBomb) {
        auto affected = powerUpManager.useBomb(state, cmd.target);
        
        // حذف سلول‌های متاثر
        for (const auto& pos : affected) {
            state.getBoard().markEmpty(pos);
        }
        
        gravityEngine.applyGravity(state.getBoard());
        ui.renderGame(state, "Bomb used at (" + std::to_string(cmd.target.row) + 
                     "," + std::to_string(cmd.target.col) + ")");
        ui.waitHalfSecond();
        
        // بررسی زنجیره‌های جدید
        resolveBoardAfterMove();
    }
}

void Game::handleRocket() {
    ui.showMessage("Enter rocket target (row/col): ");
    auto cmd = inputHandler.readCommand();
    
    if (cmd.type == CommandType::UseRocket) {
        auto affected = powerUpManager.useRocket(state, cmd.target, cmd.rocketDirection);
        
        for (const auto& pos : affected) {
            state.getBoard().markEmpty(pos);
        }
        
        gravityEngine.applyGravity(state.getBoard());
        ui.renderGame(state, "Rocket used!");
        ui.waitHalfSecond();
        
        resolveBoardAfterMove();
    }
}

void Game::handleHint() {
    if (powerUpManager.buyHint(state)) {
        auto hint = hintSystem.findBestMove(state.getBoard());
        ui.showHint(hint);
    } else {
        ui.showMessage("Not enough points! Hint costs " + std::to_string(Constants::HINT_COST));
    }
    ui.waitHalfSecond();
}

// اضافه کردن این تابع به Game.cpp و فراخوانی در gameLoop

void Game::gameLoop() {
    state.startTimer();
    
    while (running) {
        if (state.getRemainingTime() <= 0) {
            ui.showMessage("TIME'S UP! Game over!");
            ui.waitHalfSecond();
            running = false;
            showMainMenu();
            return;
        }
        
        ui.renderGame(state, "");
        handlePlayerCommand();
    }
}