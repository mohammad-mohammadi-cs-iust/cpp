#pragma once

#include <vector>
#include "core/Position.hpp"

enum class MatchDirection {
    Horizontal,
    Vertical
};

class Match {
private:
    std::vector<Position> cells;
    MatchDirection direction;
    int gemType;

public:
    Match();
    Match(const std::vector<Position>& cells, MatchDirection direction, int gemType);

    const std::vector<Position>& getCells() const;
    MatchDirection getDirection() const;
    int getGemType() const;
    int size() const;

    bool isFourMatch() const;
    bool isFiveOrMoreMatch() const;
};

// فاز ۱: فقط تعریف کلاس، پیاده‌سازی در فاز بعدی
inline Match::Match() : direction(MatchDirection::Horizontal), gemType(-1) {}
inline Match::Match(const std::vector<Position>& c, MatchDirection d, int gt)
    : cells(c), direction(d), gemType(gt) {}

inline const std::vector<Position>& Match::getCells() const { return cells; }
inline MatchDirection Match::getDirection() const { return direction; }
inline int Match::getGemType() const { return gemType; }
inline int Match::size() const { return static_cast<int>(cells.size()); }
inline bool Match::isFourMatch() const { return size() == 4; }
inline bool Match::isFiveOrMoreMatch() const { return size() >= 5; }