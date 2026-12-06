#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class UltimateBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char DRAWN = 'D';

    std::array<char, 9> small_status;

    int next_board;

    bool small_has_line(int b, char s) const;
    bool small_is_full(int b) const;

public:
    UltimateBoard();

    static int small_index(int x, int y);
    int get_next_board() const;
    char get_small_status(int b) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::vector<std::vector<char>> get_display_matrix() const override;
};

class UltimateSmartPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4;

    char opponent_symbol() const;
    int evaluate(const bgf::Board<char>& state) const;
    int minimax(const bgf::Board<char>& state, int depth, int alpha, int beta, bool is_maximizing) const;

public:
    UltimateSmartPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class UltimateConsoleUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<UltimateBoard> board;

public:
    UltimateConsoleUI(std::shared_ptr<UltimateBoard> b);

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
