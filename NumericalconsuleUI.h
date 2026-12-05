#pragma once

#include "NumericalPlayer.h"
#include "NumericalBoard.h"
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};


