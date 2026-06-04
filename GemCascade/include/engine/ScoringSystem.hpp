#pragma once

class ScoringSystem {
public:
    int calculateScore(int removedCellsCount, int chainIndex) const;
    int getMultiplier(int chainIndex) const;
};