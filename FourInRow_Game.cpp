#include "FourInRow_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

FourInRowBoard::FourInRowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourInRowBoard::find_free_row(int col) const {
    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            return r;
        }
    }
    return -1;
}

bool FourInRowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col >= columns) {
        return false;
    }

    int row = find_free_row(col);
    if (row == -1) {
        return false;
    }

    board[row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInRowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();

    if (col < 0 || col >= columns) {
        return false;
    }

    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != BLANK) {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

bool FourInRowBoard::has_four(char s) const {
    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                int end_x = i + 3 * dx[d];
                int end_y = j + 3 * dy[d];
                if (!in_bounds(end_x, end_y)) continue;

                int count = 0;
                for (int k = 0; k < 4; ++k) {
                    if (board[i + k * dx[d]][j + k * dy[d]] == s) {
                        ++count;
                    }
                }
                if (count == 4) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourInRowBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInRowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> FourInRowBoard::clone() const {
    return std::make_unique<FourInRowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int col = 0; col < columns; ++col) {
        int row = find_free_row(col);
        if (row != -1) {
            moves.emplace_back(row, col, symbol);
        }
    }
    return moves;
}

FourInRowMinimaxPlayer::FourInRowMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FourInRowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FourInRowMinimaxPlayer::score_window(int mine, int theirs) const {
    if (mine > 0 && theirs > 0) return 0;

    if (mine == 3) return 5;
    if (mine == 2) return 2;
    if (theirs == 3) return -4;
    if (theirs == 2) return -1;
    return 0;
}

int FourInRowMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    const std::vector<std::vector<char>>& grid = sim_board.get_board_matrix();
    char me = this->symbol;
    char opp = opponent_symbol();
    int rows = sim_board.get_rows();
    int columns = sim_board.get_columns();
    int score = 0;

    int middle = columns / 2;
    for (int r = 0; r < rows; ++r) {
        if (grid[r][middle] == me) score += 3;
        else if (grid[r][middle] == opp) score -= 3;
    }

    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            for (int d = 0; d < 4; ++d) {
                if (!sim_board.in_bounds(i + 3 * dx[d], j + 3 * dy[d])) continue;

                int mine = 0;
                int theirs = 0;
                for (int k = 0; k < 4; ++k) {
                    char c = grid[i + k * dx[d]][j + k * dy[d]];
                    if (c == me) ++mine;
                    else if (c == opp) ++theirs;
                }
                score += score_window(mine, theirs);
            }
        }
    }
    return score;
}

int FourInRowMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe)) return 0;

    if (depth == MAX_DEPTH) return evaluate(sim_board);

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

std::optional<bgf::Move<char>> FourInRowMinimaxPlayer::choose_move() {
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

FourInRowConsoleUI::FourInRowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInRowConsoleUI::setup_players() {
    std::cout << "\n=== Four-in-a-row ===\n";
    std::cout << "Choose a column. Your piece falls to the lowest empty square.\n\n";

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        if (type == bgf::PlayerType::AI) {
            return std::make_shared<FourInRowMinimaxPlayer>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> FourInRowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a number between 0 and 6: ";
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}
