#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical_XO_Game.h"
#include "Ultimate_XO_Game.h"
#include "Misère_XO.h"
#include "FourInRow_Game.h"
#include "5x5_XO_Game.h"
#include "Word_XO_Game.h"
#include "Infinity_Game.h"
#include "SUS_Game.h"
#include "diamond_xo.h"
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

void play_SUS_game() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>(board);
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_row_game() {
    auto board = std::make_shared<FourInRowBoard>();
    auto ui = std::make_shared<FourInRowConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_fivexfive_game() {
    auto board = std::make_shared<XO5Board>();
    auto ui = std::make_shared<XOConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity_game() {
    auto board = std::make_shared<InfinityBoard>();
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_xo() {
    auto board = std::make_shared<WordBoard>("dic.txt");
    if (!board->dictionary_loaded()) {
        std::cout << "Dictionary not loaded!\n";
        return ;
    }
    auto ui = std::make_shared<WordConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond_xo() {
    auto board = std::make_shared<DiamondBoard>();
    auto ui = std::make_shared<DiamondConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    int pyramid_main();
    int fourbyfour_main();

    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Classic XO\n"
            << "2. Numerical XO\n"
            << "3. Ultimate XO\n"
            << "4. Misere XO\n"
            << "5. SUS XO\n"
            << "6. Four in a Row XO\n"
            << "7. 5x5 XO\n"
            << "8. Infinity XO\n"
            << "9. Word XO\n"
            << "10. Diamond XO\n"
            << "11. Pyramind XO\n"
            << "12. 4x4 XO\n"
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
            case 5:
                play_SUS_game();
                break;
           case 6:
                play_four_in_row_game();
                break;
           case 7:
                play_fivexfive_game();
                break;
            case 8:
                play_infinity_game();
                break;
            case 9:
                play_word_xo();
                break;
            case 10:
                play_diamond_xo();
                break;
            case 11:
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                pyramid_main();
                break;
            case 12:
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                fourbyfour_main();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}