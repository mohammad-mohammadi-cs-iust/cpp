#include "core/Board.hpp"
#include "core/Constants.hpp"
#include "utils/Random.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>

Board::Board() {
    grid.resize(Constants::BOARD_SIZE, std::vector<Gem>(
        Constants::BOARD_SIZE, Gem()
    ));
    initializeRandom();
}

void Board::initializeRandom() {
    for (int r = 0; r < Constants::BOARD_SIZE; ++r) {
        for (int c = 0; c < Constants::BOARD_SIZE; ++c) {
            grid[r][c] = Random::randomGem();
        }
    }
}

void Board::clear() {
    for (int r = 0; r < Constants::BOARD_SIZE; ++r) {
        for (int c = 0; c < Constants::BOARD_SIZE; ++c) {
            grid[r][c].setEmpty();
        }
    }
}

bool Board::isInside(const Position& pos) const {
    return pos.row >= 0 && pos.row < Constants::BOARD_SIZE &&
           pos.col >= 0 && pos.col < Constants::BOARD_SIZE;
}

bool Board::areAdjacent(const Position& a, const Position& b) const {
    if (!isInside(a) || !isInside(b)) return false;
    int dr = std::abs(a.row - b.row);
    int dc = std::abs(a.col - b.col);
    return (dr == 1 && dc == 0) || (dr == 0 && dc == 1);
}

Gem Board::getGem(const Position& pos) const {
    if (!isInside(pos)) return Gem();
    return grid[pos.row][pos.col];
}

void Board::setGem(const Position& pos, const Gem& gem) {
    if (isInside(pos)) {
        grid[pos.row][pos.col] = gem;
    }
}

Gem& Board::at(const Position& pos) {
    return grid[pos.row][pos.col];
}

const Gem& Board::at(const Position& pos) const {
    return grid[pos.row][pos.col];
}

void Board::swapGems(const Position& a, const Position& b) {
    if (isInside(a) && isInside(b)) {
        std::swap(grid[a.row][a.col], grid[b.row][b.col]);
    }
}

void Board::markEmpty(const Position& pos) {
    if (isInside(pos)) {
        grid[pos.row][pos.col].setEmpty();
    }
}

bool Board::isEmpty(const Position& pos) const {
    return isInside(pos) && grid[pos.row][pos.col].isEmpty();
}

int Board::getRows() const {
    return static_cast<int>(grid.size());
}

int Board::getCols() const {
    return grid.empty() ? 0 : static_cast<int>(grid[0].size());
}

const std::vector<std::vector<Gem>>& Board::getGrid() const {
    return grid;
}

void Board::setGrid(const std::vector<std::vector<Gem>>& newGrid) {
    grid = newGrid;
}

std::string Board::serialize() const {
    std::stringstream ss;
    for (int r = 0; r < Constants::BOARD_SIZE; ++r) {
        for (int c = 0; c < Constants::BOARD_SIZE; ++c) {
            ss << grid[r][c].getSymbol();
        }
        if (r < Constants::BOARD_SIZE - 1) ss << '\n';
    }
    return ss.str();
}

void Board::deserialize(const std::vector<std::string>& lines) {
    for (size_t r = 0; r < lines.size() && r < grid.size(); ++r) {
        for (size_t c = 0; c < lines[r].size() && c < grid[r].size(); ++c) {
            char ch = lines[r][c];
            // پیدا کردن typeId براساس symbol
            int typeId = -1;
            for (int i = 0; i < Constants::GEM_TYPES; ++i) {
                if (Random::symbolForType(i) == ch) {
                    typeId = i;
                    break;
                }
            }
            if (typeId != -1) {
                grid[r][c] = Gem(ch, typeId);
            } else {
                grid[r][c].setEmpty();
            }
        }
    }
}

void Board::display() const {
    std::cout << "\n   ";
    for (int c = 0; c < Constants::BOARD_SIZE; ++c) {
        std::cout << " " << c << "  ";
    }
    std::cout << "\n";
    
    for (int r = 0; r < Constants::BOARD_SIZE; ++r) {
        std::cout << " " << r << " ";
        for (int c = 0; c < Constants::BOARD_SIZE; ++c) {
            std::cout << " " << grid[r][c].getSymbol() << "  ";
        }
        std::cout << "\n";
    }
    std::cout << std::endl;
}