#pragma once

#include "core/Board.hpp"
#include "core/Position.hpp"
#include "engine/MoveValidator.hpp"
#include <vector>

class ShuffleEngine {
private:
    MoveValidator moveValidator;

public:
    bool hasAnyValidMove(const Board& board) const;
    void shuffleUntilValid(Board& board) const;

private:
    std::vector<Position> getAllPositions() const;
};