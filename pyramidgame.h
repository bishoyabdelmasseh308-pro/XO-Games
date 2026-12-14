
#ifndef PYRAMID_GAME_H
#define PYRAMID_GAME_H

#include "Player.h"
#include "PyramidBoard.h"

#include <string>

class PyramidGame
{
private:
    PyramidBoard _board;

    Player _players[2];

    int _currentPlayerIndex;

    void playTurn();

    void switchPlayer();

    void displayResult() const;

public:
    PyramidGame(const std::string& player1Name,
        const std::string& player2Name);

    void start();
};

#endif

