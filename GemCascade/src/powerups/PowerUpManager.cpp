#include "powerups/PowerUpManager.hpp"
#include "core/Constants.hpp"

bool PowerUpManager::buyBomb(GameState& state) {
    if (state.spendScore(Bomb::getCost())) {
        state.addBomb(1);
        return true;
    }
    return false;
}

bool PowerUpManager::buyRocket(GameState& state) {
    if (state.spendScore(Rocket::getCost())) {
        state.addRocket(1);
        return true;
    }
    return false;
}

bool PowerUpManager::buyHint(GameState& state) {
    // Hint مثل بمب و موشک ذخیره نمی‌شود، مستقیم هزینه کم می‌شود
    return state.spendScore(Constants::HINT_COST);
}

std::set<Position> PowerUpManager::useBomb(GameState& state, const Position& center) {
    if (state.getBombCount() <= 0) {
        return {};  // بمبی برای استفاده نیست
    }
    
    // در اینجا فقط سلول‌های متاثر را برمی‌گردانیم
    // خود حذف توسط Game انجام می‌شود
    state.addBomb(-1);  // یک عدد از موجودی کم می‌شود
    return Bomb::getAffectedCells(state.getBoard(), center);
}

std::set<Position> PowerUpManager::useRocket(
    GameState& state,
    const Position& position,
    RocketDirection direction
) {
    if (state.getRocketCount() <= 0) {
        return {};
    }
    
    state.addRocket(-1);
    return Rocket::getAffectedCells(state.getBoard(), position, direction);
}