#pragma once

#include "core/Board.hpp"
#include "core/Position.hpp"
#include <set>

class PowerUp {
public:
    virtual ~PowerUp() = default;

    virtual int getCost() const = 0;
    virtual const char* getName() const = 0;

    virtual std::set<Position> getAffectedCells(
        const Board& board,
        const Position& center
    ) const = 0;
};