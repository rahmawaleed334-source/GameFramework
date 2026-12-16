#include <iostream>
#include <memory>
#include "BoardGame_Framework.h"
#include "Infinity_Game.h"

int main() {
    auto board = std::make_shared<InfinityBoard>();
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    return 0;
}
