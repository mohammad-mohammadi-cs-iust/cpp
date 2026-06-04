#include "engine/MatchFinder.hpp"
#include "core/Constants.hpp"
#include <algorithm>

std::vector<Match> MatchFinder::findAllMatches(const Board& board) const {
    std::vector<Match> matches;
    
    auto horizontal = findHorizontalMatches(board);
    auto vertical = findVerticalMatches(board);
    
    matches.insert(matches.end(), horizontal.begin(), horizontal.end());
    matches.insert(matches.end(), vertical.begin(), vertical.end());
    
    return matches;
}

std::vector<Match> MatchFinder::findHorizontalMatches(const Board& board) const {
    std::vector<Match> matches;
    
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        int len = 1;
        int currentType = -1;
        
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position pos(row, col);
            const Gem& gem = board.getGem(pos);
            
            if (gem.isEmpty()) {
                len = 1;
                currentType = -1;
                continue;
            }
            
            if (gem.getTypeId() == currentType) {
                len++;
            } else {
                if (len >= 3) {
                    std::vector<Position> cells;
                    for (int c = col - len; c < col; ++c) {
                        cells.push_back(Position(row, c));
                    }
                    matches.push_back(Match(cells, MatchDirection::Horizontal, currentType));
                }
                len = 1;
                currentType = gem.getTypeId();
            }
        }
        
        if (len >= 3) {
            std::vector<Position> cells;
            for (int c = Constants::BOARD_SIZE - len; c < Constants::BOARD_SIZE; ++c) {
                cells.push_back(Position(row, c));
            }
            matches.push_back(Match(cells, MatchDirection::Horizontal, currentType));
        }
    }
    
    return matches;
}

std::vector<Match> MatchFinder::findVerticalMatches(const Board& board) const {
    std::vector<Match> matches;
    
    for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
        int len = 1;
        int currentType = -1;
        
        for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
            Position pos(row, col);
            const Gem& gem = board.getGem(pos);
            
            if (gem.isEmpty()) {
                len = 1;
                currentType = -1;
                continue;
            }
            
            if (gem.getTypeId() == currentType) {
                len++;
            } else {
                if (len >= 3) {
                    std::vector<Position> cells;
                    for (int r = row - len; r < row; ++r) {
                        cells.push_back(Position(r, col));
                    }
                    matches.push_back(Match(cells, MatchDirection::Vertical, currentType));
                }
                len = 1;
                currentType = gem.getTypeId();
            }
        }
        
        if (len >= 3) {
            std::vector<Position> cells;
            for (int r = Constants::BOARD_SIZE - len; r < Constants::BOARD_SIZE; ++r) {
                cells.push_back(Position(r, col));
            }
            matches.push_back(Match(cells, MatchDirection::Vertical, currentType));
        }
    }
    
    return matches;
}

std::set<Position> MatchFinder::getCellsToRemove(
    const Board& board,
    const std::vector<Match>& matches
) const {
    std::set<Position> cellsToRemove;
    
    for (const auto& match : matches) {
        addNormalMatchCells(match, cellsToRemove);
        
        if (match.isFourMatch()) {
            addFourMatchExtraCells(board, match, cellsToRemove);
        } else if (match.isFiveOrMoreMatch()) {
            addFiveMatchExtraCells(board, match, cellsToRemove);
        }
    }
    
    return cellsToRemove;
}

void MatchFinder::addNormalMatchCells(
    const Match& match,
    std::set<Position>& cellsToRemove
) const {
    for (const auto& pos : match.getCells()) {
        cellsToRemove.insert(pos);
    }
}

void MatchFinder::addFourMatchExtraCells(
    const Board& board,
    const Match& match,
    std::set<Position>& cellsToRemove
) const {
    const auto& cells = match.getCells();
    if (cells.empty()) return;
    
    if (match.getDirection() == MatchDirection::Horizontal) {
        int row = cells[0].row;
        int added = 0;
        
        for (int col = 0; col < Constants::BOARD_SIZE && added < 4; ++col) {
            Position pos(row, col);
            if (std::find(cells.begin(), cells.end(), pos) == cells.end()) {
                cellsToRemove.insert(pos);
                added++;
            }
        }
    } else {
        int col = cells[0].col;
        int added = 0;
        
        for (int row = 0; row < Constants::BOARD_SIZE && added < 4; ++row) {
            Position pos(row, col);
            if (std::find(cells.begin(), cells.end(), pos) == cells.end()) {
                cellsToRemove.insert(pos);
                added++;
            }
        }
    }
}

void MatchFinder::addFiveMatchExtraCells(
    const Board& board,
    const Match& match,
    std::set<Position>& cellsToRemove
) const {
    int targetType = match.getGemType();
    
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position pos(row, col);
            const Gem& gem = board.getGem(pos);
            if (!gem.isEmpty() && gem.getTypeId() == targetType) {
                cellsToRemove.insert(pos);
            }
        }
    }
}