#pragma once

#include <string>

namespace ANSI {
    // کنترل‌های پایه
    std::string reset();
    std::string red();
    std::string green();
    std::string yellow();
    std::string blue();
    std::string magenta();
    std::string cyan();
    
    // رنگی کردن متن براساس typeId
    std::string colorize(const std::string& text, int typeId);
    
    // ابزارهای اضافی
    std::string bold();
    std::string clearScreen();
    std::string moveCursor(int row, int col);
}