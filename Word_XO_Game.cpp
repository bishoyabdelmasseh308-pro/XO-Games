#include "Word_XO_Game.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

//  WordBoard 

WordBoard::WordBoard(const std::string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {
    dictionary = std::make_shared<std::set<std::string>>();

    std::ifstream file(dict_file);
    std::string line;
    while (file >> line) {
        if (line.size() != 3) continue;

        bool only_letters = true;
        for (int i = 0; i < 3; i++) {
            if (!std::isalpha((unsigned char)line[i])) only_letters = false;
            line[i] = (char)std::toupper((unsigned char)line[i]);
        }
        if (only_letters) dictionary->insert(line);
    }
}

bool WordBoard::dictionary_loaded() const {
    return !dictionary->empty();
}

bool WordBoard::is_word(char a, char b, char c) const {
    if (a == BLANK || b == BLANK || c == BLANK) return false;

    std::string word = "";
    word += a;
    word += b;
    word += c;

    std::string reversed = "";
    reversed += c;
    reversed += b;
    reversed += a;

    return dictionary->count(word) > 0 || dictionary->count(reversed) > 0;
}


bool WordBoard::has_word() const {
    for (int i = 0; i < 3; i++) {
        if (is_word(board[i][0], board[i][1], board[i][2])) return true;   // row
        if (is_word(board[0][i], board[1][i], board[2][i])) return true;   // column
    }
    if (is_word(board[0][0], board[1][1], board[2][2])) return true;       // diagonal
    if (is_word(board[0][2], board[1][1], board[2][0])) return true;       // anti-diagonal
    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = (char)std::toupper((unsigned char)move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }
    if (!std::isalpha((unsigned char)letter)) {
        return false;
    }

    board[x][y] = letter;
    n_moves++;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>&) const {
    return has_word();
}

bool WordBoard::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_word();
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}


std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }
    return moves;
}

// WordMinimaxPlayer

WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}


int WordMinimaxPlayer::minimax(WordBoard& sim_board, int depth, bool is_maximizing) const {
    // somebody just made a word: if it is my turn now, the opponent made it
    if (sim_board.has_word()) {
        if (is_maximizing) return depth - 1000;
        return 1000 - depth;
    }
    if (sim_board.get_n_moves() == 9) return 0;
    if (depth == MAX_DEPTH) return 0;

    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(this->symbol);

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

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (board == nullptr) return std::nullopt;

    // work on a copy so the real board is never changed
    std::unique_ptr<bgf::Board<char>> copy = board->clone();
    WordBoard* sim_board = dynamic_cast<WordBoard*>(copy.get());
    if (sim_board == nullptr) return std::nullopt;

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -100000;
    std::vector<int> best_indexes;   // all the moves that have the best score

    for (int i = 0; i < (int)moves.size(); i++) {
        sim_board->update_board(moves[i]);
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(moves[i]);

        if (score > best_score) {
            best_score = score;
            best_indexes.clear();
            best_indexes.push_back(i);
        }
        else if (score == best_score) {
            best_indexes.push_back(i);
        }
    }

    std::uniform_int_distribution<int> dist(0, (int)best_indexes.size() - 1);
    return moves[best_indexes[dist(rng)]];
}

// WordConsoleUI 

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    display_message("\nWord Tic Tac Toe: place letters, the first player who makes a valid 3-letter word wins!");

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI)
            return std::make_shared<WordMinimaxPlayer>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        };

    return {
        create_player("Player 1", '1'),
        create_player("Player 2", '2')
    };
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char letter;
    std::cout << "\n" << player.get_name() << ", enter x y and a letter (example: 0 1 A): ";

    while (!(std::cin >> x >> y >> letter) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha((unsigned char)letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter x (0-2), y (0-2) and a letter: ";
    }

    letter = (char)std::toupper((unsigned char)letter);
    return bgf::Move<char>(x, y, letter);
}
