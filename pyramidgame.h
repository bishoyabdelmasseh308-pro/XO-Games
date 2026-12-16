#ifndef PYRAMID_GAME_H
#define PYRAMID_GAME_H

#include "Player.h"
#include "PyramidBoard.h"

#include <memory>
#include <string>

class PyramidGame
{
private:
    std::shared_ptr<PyramidBoard> _board;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> _players;

    void playTurn(bgf::GameEngine<char>& engine);

    void displayResult(const bgf::GameEngine<char>& engine) const;

public:
    PyramidGame(const std::string& player1Name,
        const std::string& player2Name);

    void start();
};

#endif
