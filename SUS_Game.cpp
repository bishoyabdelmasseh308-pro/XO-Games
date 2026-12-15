#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUSBoard::is_full() const {
    return n_moves == 9;
}

int SUSBoard::count_new_sus(int x, int y) const {
    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    int count = 0;

    for (int d = 0; d < 4; ++d) {
        for (int k = 0; k < 3; ++k) {
            int sx = x - k * dx[d];
            int sy = y - k * dy[d];
            int mx = sx + dx[d];
            int my = sy + dy[d];
            int ex = sx + 2 * dx[d];
            int ey = sy + 2 * dy[d];

            if (in_bounds(sx, sy) && in_bounds(ex, ey) &&
                board[sx][sy] == 'S' && board[mx][my] == 'U' && board[ex][ey] == 'S') {
                ++count;
            }
        }
    }
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (sym != 'S' && sym != 'U') {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    int points = count_new_sus(x, y);
    if (sym == 'S') {
        score_s += points;
    }
    else {
        score_u += points;
    }
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    char sym = board[x][y];
    int points = count_new_sus(x, y);
    if (sym == 'S') {
        score_s -= points;
    }
    else {
        score_u -= points;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int SUSBoard::get_score(char symbol) const {
    return (symbol == 'S') ? score_s : score_u;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (!is_full()) return false;

    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (!is_full()) return false;

    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    if (!is_full()) return false;

    return score_s == score_u;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'S') ? 'U' : 'S';
}

int SUSMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_lose(self_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> SUSMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

SUSConsoleUI::SUSConsoleUI(std::shared_ptr<SUSBoard> board)
    : bgf::ConsoleUI<char>(3), board(board) {
}

void SUSConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    bgf::ConsoleUI<char>::display_board_matrix(matrix);
    std::cout << "Score -> S player: " << board->get_score('S')
        << " | U player: " << board->get_score('U') << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::cout << "\n=== SUS ===\n";
    std::cout << "Player 1 plays 'S' and Player 2 plays 'U'.\n";
    std::cout << "You get a point for every S-U-S line you make.\n\n";

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<SUSMinimaxPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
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
