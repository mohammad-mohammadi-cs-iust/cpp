#pragma once

#include <string>
#include "core/Position.hpp"
#include "powerups/Rocket.hpp"

enum class CommandType {
    Move,
    BuyBomb,
    BuyRocket,
    UseBomb,
    UseRocket,
    Hint,
    Save,
    Quit,
    Invalid
};

struct PlayerCommand {
    CommandType type;

    Position first;
    Position second;

    Position target;
    RocketDirection rocketDirection;

    int index;
};

class InputHandler {
public:
    PlayerCommand readCommand() const;

private:
    PlayerCommand parseCommand(const std::string& input) const;
};