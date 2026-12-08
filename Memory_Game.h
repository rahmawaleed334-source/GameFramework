#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;
using namespace bgf;

class memory_game : public Board<char> {
public:
    memory_game();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    vector<vector<char>> get_display_matrix() const override;
};

class memory_player : public Player<char> {
public:
    memory_player(string name, char symbol);
};

class memory_console_ui : public ConsoleUI<char> {
public:
    memory_console_ui();

    array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(
        const Player<char>& player
    ) override;
};