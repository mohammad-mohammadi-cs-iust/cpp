#include "utils/Random.hpp"
#include "core/Constants.hpp"
#include <random>
#include <chrono>

static std::mt19937& getRng() {
    static std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    return rng;
}

int Random::randomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max);
    return dist(getRng());
}

char Random::symbolForType(int typeId) {
    // نقشه نوع مهره‌ها به کاراکترهای جذاب‌تر
    const char symbols[] = {
        '@',   // typeId 0
        '#',   // typeId 1
        '$',   // typeId 2
        '%',   // typeId 3
        '&'    // typeId 4
    };
    
    if (typeId >= 0 && typeId < Constants::GEM_TYPES) {
        return symbols[typeId];
    }
    return Constants::EMPTY_CELL;
}

Gem Random::randomGem() {
    int typeId = randomInt(0, Constants::GEM_TYPES - 1);
    char symbol = symbolForType(typeId);
    return Gem(symbol, typeId);
}