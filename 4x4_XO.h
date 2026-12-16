#pragma once
#include "4x4_board.h"
#include "player.h"
#include <memory>
#include <string>
using namespace std;

class Game
{
private:

    shared_ptr<Board> board;

    shared_ptr<Player> player1;
    shared_ptr<Player> player2;

    bgf::GameEngine<char> engine;

    const Player& GetCurrentPlayer() const;
    void PlayTurn();

public:
    Game(string player1Name, string player2Name);
    void RunGame();
};
