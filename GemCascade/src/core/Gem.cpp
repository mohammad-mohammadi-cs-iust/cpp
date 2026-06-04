#include "core/Gem.hpp"
#include "core/Constants.hpp"
#include "utils/Random.hpp"

Gem::Gem() : symbol(Constants::EMPTY_CELL), typeId(-1) {}

Gem::Gem(char symbol, int typeId)
    : symbol(symbol), typeId(typeId) {}

char Gem::getSymbol() const {
    return symbol;
}

int Gem::getTypeId() const {
    return typeId;
}

bool Gem::isEmpty() const {
    return symbol == Constants::EMPTY_CELL || typeId == -1;
}

void Gem::setEmpty() {
    symbol = Constants::EMPTY_CELL;
    typeId = -1;
}

void Gem::setSymbol(char newSymbol) {
    symbol = newSymbol;
}

void Gem::setTypeId(int newTypeId) {
    typeId = newTypeId;
}

bool Gem::operator==(const Gem& other) const {
    return typeId == other.typeId && !isEmpty() && !other.isEmpty();
}

char Gem::getDefaultSymbolForType(int typeId) {
    return Random::symbolForType(typeId);
}