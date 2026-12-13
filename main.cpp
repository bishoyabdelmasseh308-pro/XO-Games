#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_XO_Game.h"
#include "Ultimate_XO_Game.h"
#include "Misère_XO.h"
#include <iostream>

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numeric_xo() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_ultimate_xo() {
    auto board = std::make_shared<UltimateBoard>();
    auto ui = std::make_shared<UltimateConsoleUI>(board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misère_xo() {
    auto ui = std::make_shared<MisèreConsolUI>();
    auto board = std::make_shared<MisèreBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic XO\n"
            << "2. Numerical XO\n"
            << "3. Ultimate XO\n"
            << "4. Misere XO\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_xo();
                break;
            case 2:
                play_numeric_xo();
                break;
            case 3:
                play_ultimate_xo();
                break;
            case 4:
                play_misère_xo();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}