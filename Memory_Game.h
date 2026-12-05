#pragma once
#include "BoardGame_Framework.h"
#include <iostream>
using namespace std;
using namespace bgf;
class memory_game : public Board<char> {
public:
    memory_game() : Board<char>(3, 3, ' ') {
    }
    bool update_board(const Move<char>& move) override {

        int x = move.get_x();
        int y = move.get_y();
        if (!in_bounds(x, y)) {
            return false;
        }
        if (board[x][y] != ' ') {
            return false;
        }
        board[x][y] = move.get_symbol();
        n_moves++;
        return true;
    }
    bool is_win(const Player<char>& player) const override {
        char symbol = player.get_symbol();
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
                return true;
            }
        }
        for (int j = 0; j < 3; ++j) {
            if (board[0][j] == symbol &&board[1][j] == symbol &&board[2][j] == symbol) {
                return true;
            }
        }
        if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
            return true;
        }
        if (board[0][2] == symbol && board[1][1] == symbol &&board[2][0] == symbol) {
            return true;
        }

        return false;
    }
    bool is_draw(const Player<char>& player) const override {
        return n_moves == 9 && !is_win(player);
    }
    vector<vector<char>> get_display_matrix() const override {
        vector<vector<char>> display(
            3, vector<char>(3, ' '));

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {

                if (board[i][j] != ' ') {
                    display[i][j] = '/';
                }
            }
        }

        return display;
    }
};
class memory_player : public Player<char> {
public:
    memory_player(std::string name, char symbol)
        : Player<char>(
            name, symbol, PlayerType::HUMAN) {
    }
};
class memory_console_ui : public ConsoleUI<char> {
public:
    memory_console_ui() : ConsoleUI<char>(3) {
    }
    array<shared_ptr<Player<char>>, 2>
        setup_players() override {
        string name1, name2;
        cout << "Enter Player 1 name: ";
        getline(cin >> ws, name1);
        cout << "Enter Player 2 name: ";
        getline(cin >> ws, name2);
        array<shared_ptr<Player<char>>, 2> players = {
            make_shared<memory_player>(name1, 'X'),
            make_shared<memory_player>(name2, 'O')
        };
        return players;
    }
        optional<Move<char>> get_human_move(
        const Player<char>& player) override {
        int x, y;

        cout << player.get_name()
                  << " (" << player.get_symbol() << ") ";

        cout << "Enter row and column (0-2): ";

        if (!(cin >> x >> y)) {

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Please enter two integers.\n";

            return std::nullopt;
        }
        return Move<char>(x, y, player.get_symbol());
    }

};
