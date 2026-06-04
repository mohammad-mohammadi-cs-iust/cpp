#pragma once

#include "core/Board.hpp"
#include "utils/Timer.hpp"

class GameState {
private:
    Board board;
    int score;
    Timer timer;
    int bombCount;
    int rocketCount;

public:
    GameState();

    Board& getBoard();
    const Board& getBoard() const;

    int getScore() const;
    void setScore(int newScore);
    void addScore(int value);
    bool spendScore(int cost);

    int getRemainingTime() const;
    void setRemainingTime(int seconds);
    void startTimer();
    void updateTime();

    int getBombCount() const;
    int getRocketCount() const;

    void addBomb(int count = 1);
    void addRocket(int count = 1);

    bool useBomb();
    bool useRocket();

    void reset();
};