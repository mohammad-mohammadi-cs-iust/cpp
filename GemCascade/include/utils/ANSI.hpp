#pragma once

#include <string>

namespace ANSI {

    std::string reset();
    std::string red();
    std::string green();
    std::string yellow();
    std::string blue();
    std::string magenta();
    std::string cyan();
    
    std::string colorize(const std::string& text, int typeId);
    

    std::string bold();
    std::string clearScreen();
    std::string moveCursor(int row, int col);
}