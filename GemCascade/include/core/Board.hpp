#pragma once

#include <vector>
#include <string>
#include "core/Gem.hpp"
#include "core/Position.hpp"

class Board {
private:
    std::vector<std::vector<Gem>> grid;

public:
    Board();

    void initializeRandom();
    void clear();

    bool isInside(const Position& pos) const;
    bool areAdjacent(const Position& a, const Position& b) const;

    Gem getGem(const Position& pos) const;
    void setGem(const Position& pos, const Gem& gem);

    Gem& at(const Position& pos);
    const Gem& at(const Position& pos) const;

    void swapGems(const Position& a, const Position& b);

    void markEmpty(const Position& pos);
    bool isEmpty(const Position& pos) const;

    int getRows() const;
    int getCols() const;

    const std::vector<std::vector<Gem>>& getGrid() const;
    void setGrid(const std::vector<std::vector<Gem>>& newGrid);

    std::string serialize() const;
    void deserialize(const std::vector<std::string>& lines);

    // اضافه برای نمایش در فاز ۱
    void display() const;
};