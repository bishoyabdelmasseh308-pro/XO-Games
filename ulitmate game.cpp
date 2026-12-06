#include "Ultimate_XO_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== UltimateBoard ====================

UltimateBoard::UltimateBoard()
    : bgf::Board<char>(9, 9, BLANK) {
    small_status.fill(BLANK);
    next_board = -1;
}

int UltimateBoard::small_index(int x, int y) {
    return (x / 3) * 3 + (y / 3);
}

int UltimateBoard::get_next_board() const {
    return next_board;
}

char UltimateBoard::get_small_status(int b) const {
    return small_status[b];
}

bool UltimateBoard::small_has_line(int b, char s) const {
    int r = (b / 3) * 3;
    int c = (b % 3) * 3;

    for (int i = 0; i < 3; ++i) {
        if (board[r + i][c] == s && board[r + i][c + 1] == s && board[r + i][c + 2] == s)
            return true;
        if (board[r][c + i] == s && board[r + 1][c + i] == s && board[r + 2][c + i] == s)
            return true;
    }
    if (board[r][c] == s && board[r + 1][c + 1] == s && board[r + 2][c + 2] == s)
        return true;
    if (board[r][c + 2] == s && board[r + 1][c + 1] == s && board[r + 2][c] == s)
        return true;
    return false;
}

bool UltimateBoard::small_is_full(int b) const {
    int r = (b / 3) * 3;
    int c = (b % 3) * 3;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[r + i][c + j] == BLANK)
                return false;
    return true;
}

bool UltimateBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    int b = small_index(x, y);
    if (small_status[b] != BLANK) {
        return false;
    }
    if (next_board != -1 && b != next_board) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;

    if (small_has_line(b, sym)) {
        small_status[b] = sym;
    }
    else if (small_is_full(b)) {
        small_status[b] = DRAWN;
    }

    // the cell position inside the small board decides the next small board
    int target = (x % 3) * 3 + (y % 3);
    if (small_status[target] != BLANK) {
        next_board = -1;
    }
    else {
        next_board = target;
    }
    return true;
}

bool UltimateBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if (small_status[i * 3] == s && small_status[i * 3 + 1] == s && small_status[i * 3 + 2] == s)
            return true;
        if (small_status[i] == s && small_status[i + 3] == s && small_status[i + 6] == s)
            return true;
    }
    if (small_status[0] == s && small_status[4] == s && small_status[8] == s)
        return true;
    if (small_status[2] == s && small_status[4] == s && small_status[6] == s)
        return true;
    return false;
}

bool UltimateBoard::is_draw(const bgf::Player<char>& player) const {
    if (is_win(player)) return false;

    for (int b = 0; b < 9; ++b) {
        if (small_status[b] == BLANK) return false;
    }
    return true;
}

std::unique_ptr<bgf::Board<char>> UltimateBoard::clone() const {
    return std::make_unique<UltimateBoard>(*this);
}

std::vector<bgf::Move<char>> UltimateBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 9; ++i) {
        for (int j = 0; j < 9; ++j) {
            int b = small_index(i, j);
            bool right_board = (next_board == -1 || b == next_board);

            if (board[i][j] == BLANK && small_status[b] == BLANK && right_board) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> UltimateBoard::get_display_matrix() const {
    std::vector<std::vector<char>> shown = board;

    // a finished small board is shown filled with its winner ('-' for a draw)
    for (int b = 0; b < 9; ++b) {
        if (small_status[b] == BLANK) continue;

        char fill = (small_status[b] == DRAWN) ? '-' : small_status[b];
        int r = (b / 3) * 3;
        int c = (b % 3) * 3;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                shown[r + i][c + j] = fill;
    }
    return shown;
}

// ==================== UltimateSmartPlayer ====================

UltimateSmartPlayer::UltimateSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char UltimateSmartPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

// used when the search reaches MAX_DEPTH: small boards I own minus small boards the opponent owns
int UltimateSmartPlayer::evaluate(const bgf::Board<char>& state) const {
    const UltimateBoard* ub = dynamic_cast<const UltimateBoard*>(&state);
    if (!ub) return 0;

    int score = 0;
    for (int b = 0; b < 9; ++b) {
        if (ub->get_small_status(b) == this->symbol) score += 10;
        else if (ub->get_small_status(b) == opponent_symbol()) score -= 10;
    }
    return score;
}

// minimax with alpha-beta pruning, score is from the AI's point of view
int UltimateSmartPlayer::minimax(const bgf::Board<char>& state, int depth, int alpha, int beta, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (state.is_win(self_probe)) return 1000 - depth;
    if (state.is_win(opp_probe)) return depth - 1000;
    if (state.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return evaluate(state);

    char current = is_maximizing ? this->symbol : opponent_symbol();
    std::vector<bgf::Move<char>> moves = state.get_valid_moves(current);
    if (moves.empty()) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            std::unique_ptr<bgf::Board<char>> child = state.clone();
            child->update_board(move);

            best_score = std::max(best_score, minimax(*child, depth + 1, alpha, beta, false));
            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            std::unique_ptr<bgf::Board<char>> child = state.clone();
            child->update_board(move);

            best_score = std::min(best_score, minimax(*child, depth + 1, alpha, beta, true));
            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> UltimateSmartPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> moves = board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : moves) {
        std::unique_ptr<bgf::Board<char>> child = board->clone();
        child->update_board(move);

        int score = minimax(*child, 1, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== UltimateConsoleUI ====================

UltimateConsoleUI::UltimateConsoleUI(std::shared_ptr<UltimateBoard> b)
    : bgf::ConsoleUI<char>(1), board(b) {
}

void UltimateConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n     0 1 2   3 4 5   6 7 8\n";
    std::cout << "   +-------+-------+-------+\n";

    for (int i = 0; i < 9; ++i) {
        std::cout << " " << i << " |";
        for (int j = 0; j < 9; ++j) {
            char c = matrix[i][j];
            if (c == ' ') c = '.';
            std::cout << " " << c;
            if (j % 3 == 2) std::cout << " |";
        }
        std::cout << "\n";
        if (i % 3 == 2) std::cout << "   +-------+-------+-------+\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> UltimateConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<UltimateSmartPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> UltimateConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int nb = board->get_next_board();
    if (nb == -1) {
        std::cout << "\nYou can play in any small board.";
    }
    else {
        std::cout << "\nYou must play in small board (row " << nb / 3
            << ", column " << nb % 3 << ").";
    }

    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 8): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 8 || y < 0 || y > 8) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 8: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
