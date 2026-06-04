#pragma once

#include <set>
#include "core/Board.hpp"
#include "core/Position.hpp"

class Bomb {
public:
    static int getCost();
    static std::set<Position> getAffectedCells(const Board& board, const Position& center);
};