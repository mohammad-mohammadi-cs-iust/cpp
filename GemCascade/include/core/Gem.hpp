#pragma once

#include <string>

class Gem {
private:
    char symbol;
    int typeId;

public:
    Gem();
    Gem(char symbol, int typeId);

    char getSymbol() const;
    int getTypeId() const;

    bool isEmpty() const;
    void setEmpty();

    void setSymbol(char newSymbol);
    void setTypeId(int newTypeId);

    bool operator==(const Gem& other) const;
    

    static char getDefaultSymbolForType(int typeId);
};