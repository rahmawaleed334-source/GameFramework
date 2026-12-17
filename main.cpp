#include <iostream>
#include <memory>
#include <limits>

#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include "Four_in_a_row.h"
#include "Game3.h"
#include "Game4.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "NumericalBoard.h"
#include "NumericalconsuleUI.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"

using namespace std;

void show_menu() {
    cout << "\n==============================================\n";
    cout << "             FCAI BOARD GAMES\n";
    cout << "==============================================\n";
    cout << " 1. SUS\n";
    cout << " 2. Four-in-a-row\n";
    cout << " 3. 5x5 Tic-Tac-Toe\n";
    cout << " 4. Word Tic-Tac-Toe\n";
    cout << " 5. Misere Tic-Tac-Toe\n";
    cout << " 6. Diamond Tic-Tac-Toe\n";
    cout << " 7. 4x4 Tic-Tac-Toe\n";
    cout << " 8. Pyramid Tic-Tac-Toe\n";
    cout << " 9. Numerical Tic-Tac-Toe\n";
    cout << "10. Obstacles Tic-Tac-Toe (not added yet)\n";
    cout << "11. Infinity Tic-Tac-Toe\n";
    cout << "12. Ultimate Tic-Tac-Toe (not added yet)\n";
    cout << "13. Memory Tic-Tac-Toe\n";
    cout << " 0. Exit\n";
    cout << "----------------------------------------------\n";
    cout << "Choose a game: ";
}

int main() {
    int choice;

    while (true) {
        show_menu();

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            cout << "Goodbye!\n";
            break;
        }

        switch (choice) {

        case 1: {
            auto board = make_shared<SUS_Board>();
            auto ui = make_shared<SUS_UI>();
            ui->set_board(board);
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 2: {
            auto board = make_shared<FourInRow_Board>();
            auto ui = make_shared<FourInRow_UI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 3: {
            auto board = make_shared<XOBoard>();
            auto ui = make_shared<XOConsoleUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 4: {
            auto board = make_shared<WordXOBoard>();
            auto ui = make_shared<WordXOConsoleUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 5: {
            auto board = make_shared<MisereBoard>();
            auto ui = make_shared<MisereConsoleUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 6: {
            auto board = make_shared<DiamondBoard>();
            auto ui = make_shared<DiamondConsoleUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 7: {
            auto board = make_shared<FourByFourBoard>();
            auto ui = make_shared<FourByFourConsoleUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 8: {
            auto board = make_shared<PyramidBoard>();
            auto ui = make_shared<PyramidConsoleUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }
        case 9: {
            auto board = make_shared<NumericalBoard>();
            auto ui = make_shared<NumericalConsoleUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<int> game(board, players, ui);
            game.run();
            break;
        }

        case 10:
            cout << "Obstacles Tic-Tac-Toe files are not included yet.\n";
            break;

        case 11: {
            auto board = make_shared<InfinityBoard>();
            auto ui = make_shared<InfinityConsoleUI>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        case 12:
            cout << "Ultimate Tic-Tac-Toe files are not included yet.\n";
            break;

        case 13: {
            auto board = make_shared<memory_game>();
            auto ui = make_shared<memory_console_ui>();
            auto players = ui->setup_players();
            bgf::GameEngine<char> game(board, players, ui);
            game.run();
            break;
        }

        default:
            cout << "Invalid input. Choose from 0 to 13.\n";
            break;
        }
    }

    return 0;
}
