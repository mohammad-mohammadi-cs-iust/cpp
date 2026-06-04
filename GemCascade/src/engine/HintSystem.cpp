#include "engine/HintSystem.hpp"
#include "core/Constants.hpp"

int HintSystem::evaluateMove(Board board, const Position& a, const Position& b) const {
    board.swapGems(a, b);
    
    auto matches = matchFinder.findAllMatches(board);
    if (matches.empty()) return 0;
    
    auto cellsToRemove = matchFinder.getCellsToRemove(board, matches);
    return scoringSystem.calculateScore(static_cast<int>(cellsToRemove.size()), 1);
}

HintMove HintSystem::findBestMove(const Board& board) const {
    HintMove best;
    best.exists = false;
    best.estimatedScore = -1;
    
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position current(row, col);
            
            if (col + 1 < Constants::BOARD_SIZE) {
                Position right(row, col + 1);
                int score = evaluateMove(board, current, right);
                if (score > best.estimatedScore) {
                    best.estimatedScore = score;
                    best.first = current;
                    best.second = right;
                    best.exists = true;
                }
            }
            
            if (row + 1 < Constants::BOARD_SIZE) {
                Position down(row + 1, col);
                int score = evaluateMove(board, current, down);
                if (score > best.estimatedScore) {
                    best.estimatedScore = score;
                    best.first = current;
                    best.second = down;
                    best.exists = true;
                }
            }
        }
    }
    
    return best;
}