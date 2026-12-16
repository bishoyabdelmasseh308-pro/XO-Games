#pragma once
#include "BoardGame_Framework.h"

class Board : public bgf::Board<char> {
private:

    enum { SIZE = 4 };

public:

    Board();

    void InitializeBoard();

    void DisplayBoard() const;

    bool IsEmpty(int row, int col) const;

    bool IsValidMove(char playerSymbol,
        int fromRow, int fromCol,
        int toRow, int toCol) const;

    bool MoveToken(char playerSymbol,
        int fromRow, int fromCol,
        int toRow, int toCol);
    bool CheckWin(char playerSymbol) const;

    // bgf::Board interface
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
};