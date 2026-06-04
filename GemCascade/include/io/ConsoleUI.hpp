#pragma once

#include <string>
#include <set>
#include "core/GameState.hpp"
#include "core/Position.hpp"
#include "engine/HintSystem.hpp"

class ConsoleUI {
public:
    void clearScreen() const;

    void showMainMenu() const;

    void renderGame(
        const GameState& state,
        const std::string& message = ""
    ) const;

    void renderBoard(const Board& board) const;

    void renderBoardWithRemovedCells(
        const Board& board,
        const std::set<Position>& removedCells,
        const GameState& state,
        const std::string& message
    ) const;

    void showMessage(const std::string& message) const;
    void showInvalidMoveMessage() const;
    void showDeadlockMessage() const;
    void showHint(const HintMove& hint) const;

    void waitHalfSecond() const;

private:
    std::string getColoredGem(const Gem& gem) const;
    void printControls() const;
    void printShop(const GameState& state) const;
};