#include "BoardGame_Framework.h"
#include "Memory_Game.h"
#include <iostream>
using namespace std;
int main() {
    auto ui = make_shared<memory_console_ui>();
    auto board = make_shared<memory_game>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    return 0;
}
