#pragma once

#include "core/Board.hpp"
#include "core/Position.hpp"
#include "engine/MatchFinder.hpp"

class MoveValidator {
private:
    MatchFinder matchFinder;

public:
    bool isValidMove(const Board& board, const Position& a, const Position& b) const;
    bool createsMatchAfterSwap(Board board, const Position& a, const Position& b) const;
};