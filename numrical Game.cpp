#include "Numerical_Game.h"
#include <iostream>
#include <limits>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK), used_numbers(10, false) {
}

// Convention: player_symbol == 1 -> Odd numbers (1, 3, 5, 7, 9)
//             player_symbol == 2 -> Even numbers (2, 4, 6, 8)
bool NumericalBoard::is_allowed_for_symbol(int num, int player_symbol) const {
    if (num < 1 || num > 9) return false;
    if (player_symbol == 1) return (num % 2 == 1);
    if (player_symbol == 2) return (num % 2 == 0);
    return false;
}

bool NumericalBoard::has_line_sum_15() const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK &&
            (board[i][0] + board[i][1] + board[i][2] == 15)) {
            return true;
        }
        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK &&
            (board[0][i] + board[1][i] + board[2][i] == 15)) {
            return true;
        }
    }

    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK &&
        (board[0][0] + board[1][1] + board[2][2] == 15)) {
        return true;
    }

    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK &&
        (board[0][2] + board[1][1] + board[2][0] == 15)) {
        return true;
    }

    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (num < 1 || num > 9 || used_numbers[num]) {
        return false;
    }

    board[x][y] = num;
    used_numbers[num] = true;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    if (num >= 1 && num <= 9) {
        used_numbers[num] = false;
    }
    --n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    return has_line_sum_15();
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<int> NumericalBoard::get_available_numbers(int player_symbol) const {
    std::vector<int> avail;
    for (int n = 1; n <= 9; ++n) {
        if (!used_numbers[n] && is_allowed_for_symbol(n, player_symbol)) {
            avail.push_back(n);
        }
    }
    return avail;
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    std::vector<int> avail = get_available_numbers(symbol);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (int num : avail) {
                    moves.emplace_back(i, j, num);
                }
            }
        }
    }
    return moves;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int role_id) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random Computer\n> ";
        int choice = 1;
        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, role_id);
        }
        return std::make_shared<bgf::Player<int>>(name, role_id, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player 1 (Odd: 1,3,5,7,9)", 1),
        create_player("Player 2 (Even: 2,4,6,8)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int role_id = player.get_symbol();
    const auto* num_board = dynamic_cast<const NumericalBoard*>(player.get_board_ptr());

    if (num_board) {
        auto avail = num_board->get_available_numbers(role_id);
        std::cout << "\n" << player.get_name() << " ("
            << (role_id == 1 ? "Odd" : "Even") << ") available numbers: ";
        for (size_t i = 0; i < avail.size(); ++i) {
            std::cout << avail[i] << (i + 1 < avail.size() ? ", " : "\n");
        }
    }

    int num, x, y;
    std::cout << "Enter number, row (0..2), col (0..2): ";
    while (!(std::cin >> num >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter three integers (number x y): ";
    }

    if (num_board) {
        auto avail = num_board->get_available_numbers(role_id);
        bool allowed = false;
        for (int v : avail) {
            if (v == num) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            std::cout << "Number not allowed or already used.\n";
            return std::nullopt;
        }
    }

    return bgf::Move<int>(x, y, num);
}