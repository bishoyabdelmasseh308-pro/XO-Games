#include "Infinity_Game.h"
#include <cctype>
#include <iostream>
#include <limits>

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::has_doomed_mark() const {
    return marks.size() > MAX_MARKS;
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    bool doomed = has_doomed_mark();

    bool cell_is_doomed = doomed && marks.front().first == x && marks.front().second == y;

    if (board[x][y] != BLANK && !cell_is_doomed) {
        return false;
    }

    if (doomed) {
        board[marks.front().first][marks.front().second] = BLANK;
        marks.pop();
    }

    board[x][y] = sym;
    marks.push(std::make_pair(x, y));
    ++n_moves;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    bool doomed = has_doomed_mark();

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            bool cell_is_doomed = doomed && marks.front().first == i && marks.front().second == j;
            if (board[i][j] == BLANK || cell_is_doomed) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> InfinityBoard::get_display_matrix() const {
    std::vector<std::vector<char>> matrix = board;

    if (has_doomed_mark()) {
        int x = marks.front().first;
        int y = marks.front().second;
        matrix[x][y] = static_cast<char>(std::tolower(matrix[x][y]));
    }
    return matrix;
}

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    std::cout << "\n=== Infinity Tic-Tac-Toe ===\n";
    std::cout << "After 6 moves, the oldest mark vanishes on every move.\n";
    std::cout << "A lowercase letter (x or o) is the mark that will vanish next.\n\n";

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is not ready for this game. Using Random Computer instead.\n";
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
