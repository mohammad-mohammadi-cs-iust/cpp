#include "io/SaveManager.hpp"
#include "core/Constants.hpp"
#include <fstream>
#include <iostream>
#include <filesystem>

SaveManager::SaveManager(const std::string& path) : savePath(path) {}

bool SaveManager::save(const GameState& state) const {
    // ایجاد دایرکتوری saves اگر وجود ندارد
    std::filesystem::create_directories("saves");
    
    std::ofstream file(savePath);
    if (!file.is_open()) {
        return false;
    }
    
    file << "SCORE " << state.getScore() << "\n";
    file << "TIME " << state.getRemainingTime() << "\n";
    file << "BOMBS " << state.getBombCount() << "\n";
    file << "ROCKETS " << state.getRocketCount() << "\n";
    file << "BOARD\n";
    
    // ذخیره جدول به صورت متن
    for (int row = 0; row < Constants::BOARD_SIZE; ++row) {
        for (int col = 0; col < Constants::BOARD_SIZE; ++col) {
            Position pos(row, col);
            Gem gem = state.getBoard().getGem(pos);
            file << gem.getSymbol();
        }
        file << "\n";
    }
    
    file << "END\n";
    file.close();
    return true;
}

bool SaveManager::load(GameState& state) const {
    std::ifstream file(savePath);
    if (!file.is_open()) {
        return false;
    }
    
    std::string line;
    int score = 0, time = 0, bombs = 0, rockets = 0;
    std::vector<std::string> boardLines;
    
    bool readingBoard = false;
    
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        if (line == "BOARD") {
            readingBoard = true;
            continue;
        }
        
        if (line == "END") {
            readingBoard = false;
            break;
        }
        
        if (!readingBoard) {
            std::istringstream iss(line);
            std::string key;
            int value;
            if (iss >> key >> value) {
                if (key == "SCORE") score = value;
                else if (key == "TIME") time = value;
                else if (key == "BOMBS") bombs = value;
                else if (key == "ROCKETS") rockets = value;
            }
        } else {
            if (line.length() >= static_cast<size_t>(Constants::BOARD_SIZE)) {
                boardLines.push_back(line.substr(0, Constants::BOARD_SIZE));
            }
        }
    }
    
    file.close();
    
    // اعمال داده‌های بارگذاری شده
    state.setScore(score);
    state.setRemainingTime(time);
    state.addBomb(bombs);
    state.addRocket(rockets);
    
    if (!boardLines.empty()) {
        state.getBoard().deserialize(boardLines);
    }
    
    return true;
}

bool SaveManager::saveExists() const {
    return std::filesystem::exists(savePath);
}