#pragma once

#include <set>
#include "core/GameState.hpp"
#include "core/Position.hpp"
#include "powerups/Bomb.hpp"
#include "powerups/Rocket.hpp"

class PowerUpManager {
private:
    Bomb bomb;
    Rocket rocket;

public:
    bool buyBomb(GameState& state);
    bool buyRocket(GameState& state);
    bool buyHint(GameState& state);

    std::set<Position> useBomb(GameState& state, const Position& center);

    std::set<Position> useRocket(
        GameState& state,
        const Position& position,
        RocketDirection direction
    );
};