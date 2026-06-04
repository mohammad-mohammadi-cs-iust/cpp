#pragma once

#include <vector>
#include <set>
#include "core/Board.hpp"
#include "core/Match.hpp"
#include "core/Position.hpp"

class MatchFinder {
public:
    std::vector<Match> findAllMatches(const Board& board) const;

    std::vector<Match> findHorizontalMatches(const Board& board) const;
    std::vector<Match> findVerticalMatches(const Board& board) const;

    std::set<Position> getCellsToRemove(
        const Board& board,
        const std::vector<Match>& matches
    ) const;

private:
    void addFourMatchExtraCells(
        const Board& board,
        const Match& match,
        std::set<Position>& cellsToRemove
    ) const;

    void addFiveMatchExtraCells(
        const Board& board,
        const Match& match,
        std::set<Position>& cellsToRemove
    ) const;

    void addNormalMatchCells(
        const Match& match,
        std::set<Position>& cellsToRemove
    ) const;
};