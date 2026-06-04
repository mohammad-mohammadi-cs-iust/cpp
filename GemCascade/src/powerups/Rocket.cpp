#include "powerups/Rocket.hpp"
#include "core/Constants.hpp"

int Rocket::getCost() {
    return Constants::ROCKET_COST;
}

std::set<Position> Rocket::getAffectedCells(
    const Board& board,
    const Position& position,
    RocketDirection direction
) {
    std::set<Position> affected;
    
    if (direction == RocketDirection::Row) {
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position pos(position.row, col);
            if (board.isInside(pos)) {
                affected.insert(pos);
            }
        }
    } else {
        for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
            Position pos(row, position.col);
            if (board.isInside(pos)) {
                affected.insert(pos);
            }
        }
    }
    
    return affected;
}