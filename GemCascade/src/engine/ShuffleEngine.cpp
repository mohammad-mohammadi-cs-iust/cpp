#include "engine/ShuffleEngine.hpp"
#include "core/Constants.hpp"
#include "utils/Random.hpp"

std::vector<Position> ShuffleEngine::getAllPositions() const {
    std::vector<Position> positions;
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            positions.push_back(Position(row, col));
        }
    }
    return positions;
}

bool ShuffleEngine::hasAnyValidMove(const Board& board) const {
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position current(row, col);
            
            if (col + 1 < Constants::BOARD_SIZE) {
                Position right(row, col + 1);
                if (moveValidator.isValidMove(board, current, right)) {
                    return true;
                }
            }
            
            if (row + 1 < Constants::BOARD_SIZE) {
                Position down(row + 1, col);
                if (moveValidator.isValidMove(board, current, down)) {
                    return true;
                }
            }
        }
    }
    return false;
}

void ShuffleEngine::shuffleUntilValid(Board& board) const {
    while (!hasAnyValidMove(board)) {
        for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
            for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
                board.setGem(Position(row, col), Random::randomGem());
            }
        }
    }
}