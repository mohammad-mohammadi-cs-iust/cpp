#include "core/GameState.hpp"
#include "core/Constants.hpp"

GameState::GameState()
    : score(0)
    , bombCount(0)
    , rocketCount(0) {
    reset();
}

Board& GameState::getBoard() {
    return board;
}

const Board& GameState::getBoard() const {
    return board;
}

int GameState::getScore() const {
    return score;
}

void GameState::setScore(int newScore) {
    score = newScore;
    if (score < 0) score = 0;
}

void GameState::addScore(int value) {
    score += value;
    if (score < 0) score = 0;
}

bool GameState::spendScore(int cost) {
    if (score >= cost) {
        score -= cost;
        return true;
    }
    return false;
}

int GameState::getRemainingTime() const {
    return timer.getRemainingSeconds();
}

void GameState::setRemainingTime(int seconds) {
    timer.start(seconds);
}

void GameState::startTimer() {
    timer.start(Constants::INITIAL_TIME_SECONDS);
}

void GameState::updateTime() {
    // زمان به صورت خودکار از تایمر گرفته می‌شود
}

int GameState::getBombCount() const {
    return bombCount;
}

int GameState::getRocketCount() const {
    return rocketCount;
}

void GameState::addBomb(int count) {
    bombCount += count;
    if (bombCount < 0) bombCount = 0;
}

void GameState::addRocket(int count) {
    rocketCount += count;
    if (rocketCount < 0) rocketCount = 0;
}

bool GameState::useBomb() {
    if (bombCount > 0) {
        bombCount--;
        return true;
    }
    return false;
}

bool GameState::useRocket() {
    if (rocketCount > 0) {
        rocketCount--;
        return true;
    }
    return false;
}

void GameState::reset() {
    score = 0;
    bombCount = 0;
    rocketCount = 0;
    board.initializeRandom();
    timer.start(Constants::INITIAL_TIME_SECONDS);
}