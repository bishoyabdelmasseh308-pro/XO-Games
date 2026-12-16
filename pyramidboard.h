#ifndef PYRAMID_BOARD_H
#define PYRAMID_BOARD_H

#include "BoardGame_Framework.h"

class PyramidBoard : public bgf::Board<char>
{
private:
    static const int CELL_COUNT = 9;

    char _cells[CELL_COUNT];

    static const int WINNING_LINES[7][3];

    bool isValidPosition(int position) const;

public:
    PyramidBoard();

    void display() const;

    bool placeMark(int position, char symbol);

    bool checkWinner(char symbol) const;

    bool isFull() const;

    void reset();

    // bgf::Board interface
    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;
};

#endif
