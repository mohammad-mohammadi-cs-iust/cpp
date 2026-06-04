#include "core/Match.hpp"

Match::Match() : direction(MatchDirection::Horizontal), gemType(-1) {}

Match::Match(const std::vector<Position>& cells, MatchDirection direction, int gemType)
    : cells(cells), direction(direction), gemType(gemType) {}

const std::vector<Position>& Match::getCells() const {
    return cells;
}

MatchDirection Match::getDirection() const {
    return direction;
}

int Match::getGemType() const {
    return gemType;
}

int Match::size() const {
    return static_cast<int>(cells.size());
}

bool Match::isFourMatch() const {
    return size() == 4;
}

bool Match::isFiveOrMoreMatch() const {
    return size() >= 5;
}