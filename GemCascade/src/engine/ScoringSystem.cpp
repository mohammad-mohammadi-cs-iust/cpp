#include "engine/ScoringSystem.hpp"

int ScoringSystem::getMultiplier(int chainIndex) const {
    int multiplier = 10;
    for (int i = 1; i < chainIndex; ++i) {
        multiplier *= 2;
    }
    return multiplier;
}

int ScoringSystem::calculateScore(int removedCellsCount, int chainIndex) const {
    return removedCellsCount * getMultiplier(chainIndex);
}