#pragma once
#include <string>
#include "BoardGame_Framework.h"

class Player : public bgf::Player<char>
{
public:
    Player(const std::string& name, char symbol)
        : bgf::Player<char>(name, symbol, bgf::PlayerType::HUMAN) {}

    std::string getName() const { return get_name(); }
    char getSymbol() const { return get_symbol(); }
};