#include <iostream>
#include"player.h"
#include"pyramidboard.h"
#include"pyramidgame.h"
using namespace std;

PyramidBoard::PyramidBoard()
	: bgf::Board<char>(1, CELL_COUNT, ' ') {

	for (int i = 0; i < CELL_COUNT; i++) {
		_cells[i] = ' ';

	}
}

void PyramidBoard::display() const {


    cout << "          ["
        << (_cells[0] == ' ' ? '1' : _cells[0])
        << "]" << endl << endl;

    cout << "       ["
        << (_cells[1] == ' ' ? '2' : _cells[1])
        << "] ["
        << (_cells[2] == ' ' ? '3' : _cells[2])
        << "] ["
        << (_cells[3] == ' ' ? '4' : _cells[3])
        << "]" << endl << endl;


    cout << "    [" << (_cells[4] == ' ' ? '5' : _cells[4])
        << "] ["
        << (_cells[5] == ' ' ? '6' : _cells[5])
        << "] ["
        << (_cells[6] == ' ' ? '7' : _cells[6])
        << "] ["
        << (_cells[7] == ' ' ? '8' : _cells[7])
        << "] ["
        << (_cells[8] == ' ' ? '9' : _cells[8])
        << "]" << endl;
}

    bool PyramidBoard::placeMark(int position, char symbol) {

        if (!isValidPosition(position))
            return false;

        int index = position - 1;

        if (_cells[index] != ' ')
            return false;

        _cells[index] = symbol;
        board[0][index] = symbol;
        n_moves++;

        return true;
    }

    bool PyramidBoard::isValidPosition(int position) const {

        if (position < 1 || position>9)
            return false;
        else
            return true;
    }

    const int PyramidBoard::WINNING_LINES[7][3] = {
    {1, 2, 3},
    {4, 5, 6},
    {5, 6, 7},
    {6, 7, 8},
    {0, 1, 4},
    {0, 2, 6},
    {0, 3, 8}
    };

    bool PyramidBoard::checkWinner(char symbol) const{


            for (int i = 0; i < 7; i++) {

                int first = WINNING_LINES[i][0];
                int second = WINNING_LINES[i][1];
                int third = WINNING_LINES[i][2];

                if (_cells[first] == symbol &&
                    _cells[second] == symbol &&
                    _cells[third] == symbol) {

                    return true;
                }
            }

            return false;
        }

    bool PyramidBoard::isFull() const {

        for (int i = 0; i < CELL_COUNT; i++) {

            if (_cells[i] == ' ')
                return false;
        }

        return true;
    }

    void PyramidBoard::reset() {
        for (int i = 0; i < CELL_COUNT; i++) {
            _cells[i] = ' ';
            board[0][i] = ' ';
        }
        n_moves = 0;
    }

    // Move: x is always 0, y = position - 1
    bool PyramidBoard::update_board(const bgf::Move<char>& move) {
        return move.get_x() == 0 && placeMark(move.get_y() + 1, move.get_symbol());
    }

    bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
        return checkWinner(player.get_symbol());
    }

    bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
        return isFull() && !is_win(player);
    }

    PyramidGame::PyramidGame(const string& player1Name,
        const string& player2Name) : _board(make_shared<PyramidBoard>()),
        _players{
            make_shared<Player>(player1Name, 'X'),
            make_shared<Player>(player2Name, 'O')
        }
    {

    }

    void PyramidGame::playTurn(bgf::GameEngine<char>& engine) {

        const Player& currentPlayer = static_cast<const Player&>(engine.get_current_player());

        int position;

        cout << "\nPlayer: " << currentPlayer.getName() << endl;
        cout << "Symbol: " << currentPlayer.getSymbol() << endl;

        while (true) {

            cout << "Choose a position (1-9): ";

            if (!(cin >> position)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "Invalid input! Enter a number.\n";
                continue;
            }

            if (engine.submit_move(bgf::Move<char>(0, position - 1, currentPlayer.getSymbol()))) {
                break;
            }

            cout << "Invalid position or occupied cell. Try again!\n";
        }
    }

    void PyramidGame::displayResult(const bgf::GameEngine<char>& engine) const {

        if (engine.get_status() == bgf::GameStatus::WIN) {

            // the engine keeps the winner as the current player
            const Player& winner = static_cast<const Player&>(engine.get_current_player());

            cout << "\nCongratulations! "
                << winner.getName()
                << " wins!\n";
        }
        else {
            cout << "\nGame Over! It's a draw.\n";
        }
    }

    void PyramidGame::start() {

        _board->reset();
        bgf::GameEngine<char> engine(_board, _players);

        while (engine.get_status() == bgf::GameStatus::IN_PROGRESS) {

            system("cls");

            cout << "\n===== Pyramid Tic Tac Toe =====\n";

            _board->display();

            playTurn(engine);
        }

        system("cls");

        cout << "\n===== Pyramid Tic Tac Toe =====\n";

        _board->display();

        displayResult(engine);
    }

int main()
{
    string player1Name;
    string player2Name;

    cout << "Enter Player 1 name: ";
    getline(cin, player1Name);

    cout << "Enter Player 2 name: ";
    getline(cin, player2Name);

    PyramidGame game(player1Name, player2Name);

    game.start();

    return 0;
}