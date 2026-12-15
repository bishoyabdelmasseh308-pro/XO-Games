#include "XO5x5_Game.h"
#include <iostream>
#include <limits>

// ==================== XO5Board ====================

XO5Board::XO5Board()
    : bgf::Board<char>(5, 5, BLANK) {
}

// counts every three-in-a-row of this symbol (rows, columns and both diagonals)
int XO5Board::count_sequences(char s) const {
    int count = 0;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            // right
            if (j + 2 < 5 && board[i][j] == s && board[i][j + 1] == s && board[i][j + 2] == s)
                count++;
            // down
            if (i + 2 < 5 && board[i][j] == s && board[i + 1][j] == s && board[i + 2][j] == s)
                count++;
            // diagonal down-right
            if (i + 2 < 5 && j + 2 < 5 && board[i][j] == s && board[i + 1][j + 1] == s && board[i + 2][j + 2] == s)
                count++;
            // diagonal down-left
            if (i + 2 < 5 && j - 2 >= 0 && board[i][j] == s && board[i + 1][j - 1] == s && board[i + 2][j - 2] == s)
                count++;
        }
    }
    return count;
}

bool XO5Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (n_moves >= MAX_MOVES) {
        return false;
    }
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool XO5Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

// the game is decided only after the 24th move
bool XO5Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;

    char s = player.get_symbol();
    char other = 'X';
    if (s == 'X') other = 'O';

    return count_sequences(s) > count_sequences(other);
}

bool XO5Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;

    char s = player.get_symbol();
    char other = 'X';
    if (s == 'X') other = 'O';

    return count_sequences(s) < count_sequences(other);
}

bool XO5Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) return false;

    char s = player.get_symbol();
    char other = 'X';
    if (s == 'X') other = 'O';

    return count_sequences(s) == count_sequences(other);
}

std::unique_ptr<bgf::Board<char>> XO5Board::clone() const {
    return std::make_unique<XO5Board>(*this);
}

std::vector<bgf::Move<char>> XO5Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    if (n_moves >= MAX_MOVES) return moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== XO5MinimaxPlayer ====================

XO5MinimaxPlayer::XO5MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char XO5MinimaxPlayer::opponent_symbol() const {
    if (this->symbol == 'X') return 'O';
    return 'X';
}

int XO5MinimaxPlayer::minimax(XO5Board& sim_board, int depth, bool is_maximizing) const {
    // the game is over or we looked far enough: my sequences minus the opponent's
    if (depth == MAX_DEPTH || sim_board.get_n_moves() == XO5Board::MAX_MOVES) {
        return sim_board.count_sequences(this->symbol) - sim_board.count_sequences(opponent_symbol());
    }

    char current_symbol;
    if (is_maximizing) current_symbol = this->symbol;
    else current_symbol = opponent_symbol();

    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(current_symbol);

    int best_score;
    if (is_maximizing) best_score = -100000;
    else best_score = 100000;

    for (int i = 0; i < (int)moves.size(); i++) {
        sim_board.update_board(moves[i]);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(moves[i]);

        if (is_maximizing) {
            if (score > best_score) best_score = score;
        }
        else {
            if (score < best_score) best_score = score;
        }
    }
    return best_score;
}

std::optional<bgf::Move<char>> XO5MinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (board == nullptr) return std::nullopt;

    // work on a copy so the real board is never changed
    std::unique_ptr<bgf::Board<char>> copy = board->clone();
    XO5Board* sim_board = dynamic_cast<XO5Board*>(copy.get());
    if (sim_board == nullptr) return std::nullopt;

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -100000;
    int best_index = 0;

    for (int i = 0; i < (int)moves.size(); i++) {
        sim_board->update_board(moves[i]);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(moves[i]);

        if (score > best_score) {
            best_score = score;
            best_index = i;
        }
    }
    return moves[best_index];
}

// ==================== XO5ConsoleUI ====================

XO5ConsoleUI::XO5ConsoleUI(std::shared_ptr<XO5Board> b)
    : bgf::ConsoleUI<char>(3), board(b) {
}

void XO5ConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);

    std::cout << "Sequences -> X: " << board->count_sequences('X')
        << " | O: " << board->count_sequences('O') << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XO5ConsoleUI::setup_players() {
    display_message("\n5x5 Tic Tac Toe: 24 moves, the player with more three-in-a-row sequences wins!");

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<XO5MinimaxPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> XO5ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
