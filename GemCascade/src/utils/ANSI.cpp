#include "utils/ANSI.hpp"
#include <sstream>

namespace ANSI {

std::string reset() {
    return "\033[0m";
}

std::string red() {
    return "\033[31m";
}

std::string green() {
    return "\033[32m";
}

std::string yellow() {
    return "\033[33m";
}

std::string blue() {
    return "\033[34m";
}

std::string magenta() {
    return "\033[35m";
}

std::string cyan() {
    return "\033[36m";
}

std::string bold() {
    return "\033[1m";
}

std::string clearScreen() {
    return "\033[2J\033[1;1H";
}

std::string moveCursor(int row, int col) {
    std::stringstream ss;
    ss << "\033[" << row << ";" << col << "H";
    return ss.str();
}

std::string colorize(const std::string& text, int typeId) {
    if (typeId < 0) {
        return text;
    }
    
    std::string color;
    switch (typeId % 6) {
        case 0: color = red(); break;
        case 1: color = green(); break;
        case 2: color = yellow(); break;
        case 3: color = blue(); break;
        case 4: color = magenta(); break;
        case 5: color = cyan(); break;
    }
    
    return color + text + reset();
}

} // namespace ANSI