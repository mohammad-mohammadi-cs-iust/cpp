#pragma once

#include "core/Board.hpp"

class GravityEngine {
public:
    void applyGravity(Board& board) const;

private:
    void collapseColumn(Board& board, int col) const;
    void fillEmptyCells(Board& board) const;
};