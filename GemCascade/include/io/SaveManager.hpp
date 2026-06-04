#pragma once

#include <string>
#include "core/GameState.hpp"

class SaveManager {
private:
    std::string savePath;

public:
    SaveManager(const std::string& path = "saves/last_game.txt");

    bool save(const GameState& state) const;
    bool load(GameState& state) const;

    bool saveExists() const;
};