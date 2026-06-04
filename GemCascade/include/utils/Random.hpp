#pragma once

#include "core/Gem.hpp"

class Random {
public:
    static int randomInt(int min, int max);
    static Gem randomGem();
    static char symbolForType(int typeId);
};