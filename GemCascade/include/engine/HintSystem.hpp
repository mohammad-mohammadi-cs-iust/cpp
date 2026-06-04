#pragma once

#include "core/Board.hpp"
#include "core/Position.hpp"
#include "engine/MatchFinder.hpp"
#include "engine/ScoringSystem.hpp"

struct HintMove {
    Position first;
    Position second;
    int estimatedScore;
    bool exists;
};

class HintSystem {
private:
    MatchFinder matchFinder;
    ScoringSystem scoringSystem;

public:
    HintMove findBestMove(const Board& board) const;

private:
    int evaluateMove(Board board, const Position& a, const Position& b) const;
};