#include "io/InputHandler.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>

PlayerCommand InputHandler::readCommand() const {
    std::string input;
    std::getline(std::cin, input);
    
    // تبدیل به حروف کوچک
    std::transform(input.begin(), input.end(), input.begin(), ::tolower);
    
    return parseCommand(input);
}

PlayerCommand InputHandler::parseCommand(const std::string& input) const {
    PlayerCommand cmd;
    cmd.type = CommandType::Invalid;
    
    std::istringstream iss(input);
    std::string keyword;
    iss >> keyword;
    
    if (keyword == "m" || keyword == "move") {
        int r1, c1, r2, c2;
        if (iss >> r1 >> c1 >> r2 >> c2) {
            cmd.type = CommandType::Move;
            cmd.first = Position(r1, c1);
            cmd.second = Position(r2, c2);
        }
    }
    else if (keyword == "b" || keyword == "bomb") {
        int r, c;
        if (iss >> r >> c) {
            cmd.type = CommandType::UseBomb;
            cmd.target = Position(r, c);
        }
    }
    else if (keyword == "r" || keyword == "rocket") {
        std::string direction;
        int idx;
        if (iss >> direction >> idx) {
            if (direction == "row" || direction == "r") {
                cmd.type = CommandType::UseRocket;
                cmd.rocketDirection = RocketDirection::Row;
                cmd.index = idx;
                cmd.target = Position(idx, 0);
            }
            else if (direction == "col" || direction == "c") {
                cmd.type = CommandType::UseRocket;
                cmd.rocketDirection = RocketDirection::Column;
                cmd.index = idx;
                cmd.target = Position(0, idx);
            }
        }
    }
    else if (keyword == "buy") {
        std::string item;
        iss >> item;
        if (item == "bomb") {
            cmd.type = CommandType::BuyBomb;
        }
        else if (item == "rocket") {
            cmd.type = CommandType::BuyRocket;
        }
    }
    else if (keyword == "hint") {
        cmd.type = CommandType::Hint;
    }
    else if (keyword == "save") {
        cmd.type = CommandType::Save;
    }
    else if (keyword == "quit" || keyword == "exit") {
        cmd.type = CommandType::Quit;
    }
    
    return cmd;
}