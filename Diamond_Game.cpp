#include "Diamond_Game.h"
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, ' ') {
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ') return false;

    board[x][y] = ' ';
    n_moves--;
    return true;
}
bool DiamondBoard::has_line(char s, int dir, int len) const {
    int dr[4] = { 0, 1, 1, 1 };
    int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            bool ok = true;
            for (int k = 0; k < len; k++) {
                int rr = r + k * dr[dir];
                int cc = c + k * dc[dir];
                if (!in_bounds(rr, cc) || board[rr][cc] != s) {
                    ok = false;
                }
            }
            if (ok) return true;
        }
    }
    return false;
}

// win = line of 3 + line of 4 in different directions
bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int a = 0; a < 4; a++) {
        for (int b = 0; b < 4; b++) {
            if (a != b && has_line(s, a, 3) && has_line(s, b, 4)) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


DiamondAI::DiamondAI(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

std::optional<bgf::Move<char>> DiamondAI::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();

    char opp = 'X';
    if (symbol == 'X') opp = 'O';
    bgf::Player<char> me("me", symbol, bgf::PlayerType::AI);
    bgf::Player<char> other("other", opp, bgf::PlayerType::HUMAN);

    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    for (auto move : moves) {
        sim_board->update_board(move);
        bool win = sim_board->is_win(me);
        sim_board->undo_move(move);
        if (win) return move;
    }

    for (auto move : moves) {
        bgf::Move<char> opp_move(move.get_x(), move.get_y(), opp);
        sim_board->update_board(opp_move);
        bool opp_win = sim_board->is_win(other);
        sim_board->undo_move(opp_move);
        if (opp_win) return move;
    }

    for (auto move : moves) {
        if (move.get_x() == 2 && move.get_y() == 2) return move;
    }

    return moves[0];
}

DiamondUI::DiamondUI() : bgf::ConsoleUI<char>(3) {
}

void DiamondUI::display_board_matrix(const std::vector<std::vector<char>>& m) const {
    std::cout << "\n     ";
    for (int c = 0; c < 5; c++) {
        std::cout << c << "   ";
    }
    std::cout << "\n";

    for (int r = 0; r < 5; r++) {
        std::cout << " " << r << "  ";
        for (int c = 0; c < 5; c++) {
            std::cout << "[" << m[r][c] << "] ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::string labels[2] = { "Player X", "Player O" };
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<DiamondAI>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> DiamondUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column (0 to 4): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
