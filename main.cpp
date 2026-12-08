#include <iostream>
#include <memory>
#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include "NumericalBoard.h"
#include "NumericalconsuleUI.h"

using namespace std;

int main() {
    int choice;

    cout << "============================\n";
    cout << "       GAME MENU\n";
    cout << "============================\n";
    cout << "1. Memory Tic-Tac-Toe\n";
    cout << "2. Numerical Tic-Tac-Toe\n";
    cout << "3. Exit\n";
    cout << "Choose a game: ";

    cin >> choice;

    if (choice == 1) {
        auto board = make_shared<memory_game>();
        auto ui = make_shared<memory_console_ui>();
        auto players = ui->setup_players();

        bgf::GameEngine<char> engine(board, players, ui);
        engine.run();
    }
    else if (choice == 2) {
        auto board = make_shared<NumericalBoard>();
        auto ui = make_shared<NumericalConsoleUI>();
        auto players = ui->setup_players();

        bgf::GameEngine<int> engine(board, players, ui);
        engine.run();
    }
    else if (choice == 3) {
        cout << "Goodbye!\n";
    }
    else {
        cout << "Invalid choice!\n";
    }

    return 0;
}