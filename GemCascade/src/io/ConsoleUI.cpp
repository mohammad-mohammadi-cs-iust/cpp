#include "io/ConsoleUI.hpp"
#include "core/Constants.hpp"
#include "utils/ANSI.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>

#ifdef _WIN32
    #define CLEAR_COMMAND "cls"
#else
    #define CLEAR_COMMAND "clear"
#endif

void ConsoleUI::clearScreen() const {
    std::cout << ANSI::clearScreen();
}

void ConsoleUI::showMainMenu() const {
    clearScreen();
    std::cout << ANSI::bold() << "========================================\n";
    std::cout << "         GEM CASCADE - MAIN MENU       \n";
    std::cout << "========================================\n" << ANSI::reset();
    std::cout << "\n  1. Start New Game\n";
    std::cout << "  2. Load Last Game\n";
    std::cout << "  3. Quit\n\n";
    std::cout << "Choice: ";
}

void ConsoleUI::renderGame(const GameState& state, const std::string& message) const {
    clearScreen();
    
    std::cout << ANSI::bold() << "========================================\n";
    std::cout << "            GEM CASCADE                \n";
    std::cout << "========================================\n" << ANSI::reset();
    
    std::cout << ANSI::cyan() << "Score: " << state.getScore() << ANSI::reset();
    std::cout << "  |  ";
    std::cout << ANSI::yellow() << "Time: " << state.getRemainingTime() << "s" << ANSI::reset();
    std::cout << "\n";
    std::cout << ANSI::magenta() << "Bombs: " << state.getBombCount() << ANSI::reset();
    std::cout << "  |  ";
    std::cout << ANSI::green() << "Rockets: " << state.getRocketCount() << ANSI::reset();
    std::cout << "\n\n";
    
    renderBoard(state.getBoard());
    
    printShop(state);
    printControls();
    
    if (!message.empty()) {
        std::cout << "\n" << ANSI::yellow() << ">>> " << message << " <<<" << ANSI::reset() << "\n";
    }
    
    std::cout << "\n" << ANSI::bold() << "> " << ANSI::reset();
}

void ConsoleUI::renderBoard(const Board& board) const {
    std::cout << "   ";
    for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
        std::cout << " " << ANSI::cyan() << col << ANSI::reset() << "  ";
    }
    std::cout << "\n";
    
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        std::cout << " " << ANSI::cyan() << row << ANSI::reset() << " ";
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position pos(row, col);
            Gem gem = board.getGem(pos);
            std::cout << " " << getColoredGem(gem) << "  ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

void ConsoleUI::renderBoardWithRemovedCells(
    const Board& board,
    const std::set<Position>& removedCells,
    const GameState& state,
    const std::string& message
) const {
    clearScreen();
    
    std::cout << ANSI::bold() << "========================================\n";
    std::cout << "            GEM CASCADE                \n";
    std::cout << "========================================\n" << ANSI::reset();
    
    std::cout << ANSI::cyan() << "Score: " << state.getScore() << ANSI::reset() << "\n\n";
    
    std::cout << "   ";
    for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
        std::cout << " " << ANSI::cyan() << col << ANSI::reset() << "  ";
    }
    std::cout << "\n";
    
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        std::cout << " " << ANSI::cyan() << row << ANSI::reset() << " ";
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position pos(row, col);
            if (removedCells.find(pos) != removedCells.end()) {
                std::cout << " " << Constants::EMPTY_CELL << "  ";
            } else {
                Gem gem = board.getGem(pos);
                std::cout << " " << getColoredGem(gem) << "  ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
    
    if (!message.empty()) {
        std::cout << ANSI::yellow() << ">>> " << message << " <<<" << ANSI::reset() << "\n\n";
    }
}

void ConsoleUI::showMessage(const std::string& message) const {
    std::cout << "\n" << ANSI::green() << ">>> " << message << " <<<" << ANSI::reset() << "\n";
}

void ConsoleUI::showInvalidMoveMessage() const {
    std::cout << "\n" << ANSI::red() << ">>> INVALID MOVE! Try again. <<<" << ANSI::reset() << "\n";
}

void ConsoleUI::showDeadlockMessage() const {
    std::cout << "\n" << ANSI::red() << ">>> DEADLOCK DETECTED! Board is being shuffled... <<<" << ANSI::reset() << "\n";
}

void ConsoleUI::showHint(const HintMove& hint) const {
    if (hint.exists) {
        std::cout << "\n" << ANSI::bold() << ANSI::green()
                  << "✨ HINT: Move (" << hint.first.row << "," << hint.first.col 
                  << ") <-> (" << hint.second.row << "," << hint.second.col 
                  << ") | Estimated Score: " << hint.estimatedScore 
                  << ANSI::reset() << "\n";
        std::cout << ANSI::yellow() << "Press Enter to continue..." << ANSI::reset();
        std::cin.get();
    } else {
        std::cout << "\n" << ANSI::red() << "No valid moves found!" << ANSI::reset() << "\n";
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void ConsoleUI::waitHalfSecond() const {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
}

std::string ConsoleUI::getColoredGem(const Gem& gem) const {
    if (gem.isEmpty()) {
        return std::string(1, Constants::EMPTY_CELL);
    }
    return ANSI::colorize(std::string(1, gem.getSymbol()), gem.getTypeId());
}

void ConsoleUI::printControls() const {
    std::cout << ANSI::bold() << "--- CONTROLS ---\n" << ANSI::reset();
    std::cout << "  m r1 c1 r2 c2  : Move gems\n";
    std::cout << "  b r c          : Use Bomb (3x3 area)\n";
    std::cout << "  r row r        : Use Rocket on row\n";
    std::cout << "  r col c        : Use Rocket on column\n";
    std::cout << "  buy bomb       : Buy Bomb (cost: " << Constants::BOMB_COST << ")\n";
    std::cout << "  buy rocket     : Buy Rocket (cost: " << Constants::ROCKET_COST << ")\n";
    std::cout << "  hint           : Show best move (cost: " << Constants::HINT_COST << ")\n";
    std::cout << "  save           : Save game\n";
    std::cout << "  quit           : Quit to menu\n";
}

void ConsoleUI::printShop(const GameState& state) const {
    std::cout << ANSI::bold() << "--- SHOP ---\n" << ANSI::reset();
    std::cout << "  " << ANSI::red() << "Bomb" << ANSI::reset() << ":   " << Constants::BOMB_COST << " pts  (you have: " << state.getBombCount() << ")\n";
    std::cout << "  " << ANSI::green() << "Rocket" << ANSI::reset() << ": " << Constants::ROCKET_COST << " pts  (you have: " << state.getRocketCount() << ")\n";
}