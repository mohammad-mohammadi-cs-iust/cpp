#include "engine/MoveValidator.hpp"

bool MoveValidator::isValidMove(const Board& board, const Position& a, const Position& b) const {
    if (!board.isInside(a) || !board.isInside(b)) return false;
    if (!board.areAdjacent(a, b)) return false;
    
    return createsMatchAfterSwap(board, a, b);
}

bool MoveValidator::createsMatchAfterSwap(Board board, const Position& a, const Position& b) const {
    board.swapGems(a, b);
    auto matches = matchFinder.findAllMatches(board);
    return !matches.empty();
}