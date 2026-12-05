#include <memory>
#include "BoardGame_Framework.h"
#include "NumericalBoard.h"
#include "NumericalconsuleUI.h"


int main() {
    auto board = std::make_shared<NumericalBoard>();
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> engine(board, players, ui);
    engine.run();

    return 0;
}