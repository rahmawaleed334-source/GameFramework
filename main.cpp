#include <memory>
#include "BoardGame_Framework.h"
#include "Game3.h"

int main() {
    auto board = std::make_shared<XOBoard>();
    auto ui = std::make_shared<XOConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> engine(board, players, ui);
    engine.run();

    return 0;
}