#pragma once

struct Position {
    int row;
    int col;

    Position();
    Position(int r, int c);

    bool operator==(const Position& other) const;
    bool operator<(const Position& other) const;
};

inline Position::Position() : row(0), col(0) {}
inline Position::Position(int r, int c) : row(r), col(c) {}

inline bool Position::operator==(const Position& other) const {
    return row == other.row && col == other.col;
}

inline bool Position::operator<(const Position& other) const {
    if (row != other.row) return row < other.row;
    return col < other.col;
}