#include "Memory_Game.h"

// Constructor
memory_game::memory_game() : Board<char>(3, 3, ' ') {
}

// Update board
bool memory_game::update_board(const Move<char>& move) {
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

// Check winner
bool memory_game::is_win(const Player<char>& player) const {
    char symbol = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol) {
            return true;
        }
    }

    for (int j = 0; j < 3; ++j) {
        if (board[0][j] == symbol &&
            board[1][j] == symbol &&
            board[2][j] == symbol) {
            return true;
        }
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return true;
    }

    return false;
}

// Check draw
bool memory_game::is_draw(const Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

// Hide symbols on displayed board
vector<vector<char>> memory_game::get_display_matrix() const {
    vector<vector<char>> display(3, vector<char>(3, ' '));

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] != ' ') {
                display[i][j] = '/';
            }
        }
    }

    return display;
}

// Player constructor
memory_player::memory_player(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::HUMAN) {
}

// Console UI constructor
memory_console_ui::memory_console_ui()
    : ConsoleUI<char>(3) {
}

// Setup players
array<shared_ptr<Player<char>>, 2>
memory_console_ui::setup_players() {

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

// Get human move
optional<Move<char>>
memory_console_ui::get_human_move(const Player<char>& player) {

    int x, y;

    cout << player.get_name()
         << " (" << player.get_symbol() << ") ";

    cout << "Enter row and column (0-2): ";

    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid input. Please enter two integers.\n";
        return nullopt;
    }

    return Move<char>(x, y, player.get_symbol());
}