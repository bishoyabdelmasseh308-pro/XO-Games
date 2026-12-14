#pragma once

#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class Player
{
private:
    std::string _name;
    char _symbol;

public:
    Player(const std::string& name, char symbol);

    std::string getName() const;
    char getSymbol() const;
};

#endif

