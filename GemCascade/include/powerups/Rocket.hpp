#pragma once

#include <set>
#include "core/Board.hpp"
#include "core/Position.hpp"

enum class RocketDirection {
    Row,
    Column
};

class Rocket {
public:
    static int getCost();

    static std::set<Position> getAffectedCells(
        const Board& board,
        const Position& position,
        RocketDirection direction
    );
};