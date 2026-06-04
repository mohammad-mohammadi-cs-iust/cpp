#include "powerups/Bomb.hpp"
#include "core/Constants.hpp"

int Bomb::getCost() {
    return Constants::BOMB_COST;
}

std::set<Position> Bomb::getAffectedCells(const Board& board, const Position& center) {
    std::set<Position> affected;
    
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            Position pos(center.row + dr, center.col + dc);
            if (board.isInside(pos)) {
                affected.insert(pos);
            }
        }
    }
    
    return affected;
}