#include"4x4_board.h"
#include "player.h"
#include"4x4_XO.h"
#include <iostream>
using namespace std;

    Board::Board()
        : bgf::Board<char>(SIZE, SIZE, '.')
    {
        InitializeBoard();
    }
    void Board::InitializeBoard()
    {
        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                board[i][j] = '.';
            }
        }
        board[0][0] = 'X';
        board[0][1] = 'X';
        board[1][0] = 'X';
        board[1][1] = 'X';

        board[2][2] = 'O';
        board[2][3] = 'O';
        board[3][2] = 'O';
        board[3][3] = 'O';
    }
    void Board::DisplayBoard() const{
        cout << "   0 1 2 3\n";

        for (int i = 0; i < SIZE; i++)
        {
            cout << i << "  ";

            for (int j = 0; j < SIZE; j++)
            {
                cout << board[i][j] << " ";
            }

            cout << endl;
        }
    }

    bool Board::IsEmpty(int row, int col) const
    {
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
            return false;

        return board[row][col] == '.';
    }

    bool Board::IsValidMove(char playerSymbol,
        int fromRow, int fromCol,
        int toRow, int toCol) const
    {

        if (fromRow < 0 || fromRow >= SIZE ||
            fromCol < 0 || fromCol >= SIZE)
            return false;


        if (board[fromRow][fromCol] != playerSymbol)
            return false;


        if (!IsEmpty(toRow, toCol))
            return false;

        bool horizontal = (fromRow == toRow &&
            (toCol == fromCol + 1 || toCol == fromCol - 1));

        bool vertical = (fromCol == toCol &&
            (toRow == fromRow + 1 || toRow == fromRow - 1));

        return horizontal || vertical;
    }

    bool Board::MoveToken(char playerSymbol,
        int fromRow, int fromCol,
        int toRow, int toCol)
    {
        if (!IsValidMove(playerSymbol, fromRow, fromCol, toRow, toCol))
            return false;

        board[toRow][toCol] = board[fromRow][fromCol];

        board[fromRow][fromCol] = '.';

        return true;
    }
    bool Board::CheckWin(char playerSymbol) const
    {


        int directions[4][2] =
        {
            {0, 1},
            {1, 0},
            {1, 1},
            {1, -1}
        };

        for (int row = 0; row < SIZE; row++)
        {
            for (int col = 0; col < SIZE; col++)
            {

                if (board[row][col] != playerSymbol)
                    continue;

                for (int d = 0; d < 4; d++)
                {
                    int dr = directions[d][0];
                    int dc = directions[d][1];

                    int row2 = row + dr;
                    int col2 = col + dc;

                    int row3 = row + 2 * dr;
                    int col3 = col + 2 * dc;


                    if (row3 < 0 || row3 >= SIZE ||
                        col3 < 0 || col3 >= SIZE)
                        continue;


                    if (board[row2][col2] == playerSymbol &&
                        board[row3][col3] == playerSymbol)
                    {
                        return true;
                    }
                }
            }
        }

        return false;
    }

    bool Board::update_board(const bgf::Move<char>& move)
    {
        if (!move.has_origin())
            return false;

        if (!MoveToken(move.get_symbol(),
            *move.get_from_x(), *move.get_from_y(),
            move.get_x(), move.get_y()))
            return false;

        n_moves++;
        return true;
    }
    bool Board::is_win(const bgf::Player<char>& player) const
    {
        return CheckWin(player.get_symbol());
    }
    bool Board::is_draw(const bgf::Player<char>&) const
    {
        return false; // this game has no draw
    }

   Game::Game(string player1Name,string player2Name)
       : board(make_shared<Board>()),
       player1(make_shared<Player>(player1Name, 'X')),
       player2(make_shared<Player>(player2Name, 'O')),
       engine(board, { player1, player2 })
   {

   }
   const Player& Game::GetCurrentPlayer() const {
       return static_cast<const Player&>(engine.get_current_player());
   }

   void Game::PlayTurn()
   {

       const Player& currentPlayer = GetCurrentPlayer();

       cout << "\nCurrent Player: " << currentPlayer.getName() << endl;
       cout << "Your Symbol: " << currentPlayer.getSymbol() << endl;

       int fromRow, fromCol;
       int toRow, toCol;

       bool validMove = false;


       while (!validMove)
       {
           cout << "Enter token position (row col): ";
           cin >> fromRow >> fromCol;

           cout << "Enter new position (row col): ";
           cin >> toRow >> toCol;

           validMove = engine.submit_move(bgf::Move<char>(
               toRow, toCol,
               currentPlayer.getSymbol(),
               fromRow, fromCol
           ));

           if (!validMove)
           {
               cout << "Invalid Move! Try Again.\n";
           }
       }


       board->DisplayBoard();


       if (engine.get_status() == bgf::GameStatus::WIN)
       {
           cout << "\nCongratulations! "
               << currentPlayer.getName() << " Wins!\n";
       }
   }

   void Game::RunGame()
   {
       cout << "\n===== 4 x 4 Tic-Tac-Toe =====\n";


       board->DisplayBoard();


       while (engine.get_status() == bgf::GameStatus::IN_PROGRESS)
       {
           PlayTurn();
       }

       cout << "\nGame Over!\n";
   }


int main()
{
    string name1, name2;

    cout << "Enter Player 1 Name: ";
    cin >> name1;

    cout << "Enter Player 2 Name: ";
    cin >> name2;

    Game game(name1, name2);

    game.RunGame();

    return 0;

}
