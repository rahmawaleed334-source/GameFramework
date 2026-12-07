#include "Memory_Game.h"
#include <iostream>

int main() {
    auto ui = std::make_shared<memory_console_ui>();
    auto board = std::make_shared<memory_game>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
    return 0;
}
