#include "engine/GravityEngine.hpp"
#include "core/Constants.hpp"
#include "utils/Random.hpp"
#include <vector>

void GravityEngine::applyGravity(Board& board) const {
    for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
        collapseColumn(board, col);
    }
    fillEmptyCells(board);
}

void GravityEngine::collapseColumn(Board& board, int col) const {
    std::vector<Gem> nonEmptyGems;
    
    for (int row = Constants::BOARD_SIZE - 1; row >= 0; --row) {
        Position pos(row, col);
        if (!board.isEmpty(pos)) {
            nonEmptyGems.push_back(board.getGem(pos));
        }
    }
    
    for (int row = Constants::BOARD_SIZE - 1; row >= 0; --row) {
        Position pos(row, col);
        if (!nonEmptyGems.empty()) {
            board.setGem(pos, nonEmptyGems.back());
            nonEmptyGems.pop_back();
        } else {
            board.markEmpty(pos);
        }
    }
}

void GravityEngine::fillEmptyCells(Board& board) const {
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position pos(row, col);
            if (board.isEmpty(pos)) {
                board.setGem(pos, Random::randomGem());
            }
        }
    }
}