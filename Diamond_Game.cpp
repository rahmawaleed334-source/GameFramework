#include "Diamond_Game.h"
#include <cstdlib>
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard() : bgf::Board<char>(7, 7, ' ') {
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (abs(i - 3) + abs(j - 3) > 3) {
                board[i][j] = '#';
            }
        }
    }
}
bool DiamondBoard::has_line(char s, int dir, int len) const {
    int dr[4] = { 0, 1, 1, 1 };
    int dc[4] = { 1, 0, 1, -1 };

    for (int r = 0; r < 7; r++) {
        for (int c = 0; c < 7; c++) {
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

    if (!in_bounds(x, y) || board[x][y] == ' ' || board[x][y] == '#') return false;

    board[x][y] = ' ';
    n_moves--;
    return true;
}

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
    for (int i = 0; i < 7; i++) {
        for (int j = 0; j < 7; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
    if (get_symbol() == 'X') return 'O';
    return 'X';
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& b, int depth, bool is_max) const {
    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (b.is_win(me)) return 10 - depth;
    if (b.is_win(opp)) return depth - 10;
    if (b.is_draw(me)) return 0;

    if (depth == 2) return 0;

    if (is_max) {
        int best = -1000;
        for (auto move : b.get_valid_moves(get_symbol())) {
            b.update_board(move);
            int score = minimax(b, depth + 1, false);
            b.undo_move(move);
            if (score > best) best = score;
        }
        return best;
    }
    else {
        int best = 1000;
        for (auto move : b.get_valid_moves(opponent_symbol())) {
            b.update_board(move);
            int score = minimax(b, depth + 1, true);
            b.undo_move(move);
            if (score < best) best = score;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;
    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    std::vector<bgf::Move<char>> moves = sim_board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (auto move : moves) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score || (score == best_score && move.get_x() == 3 && move.get_y() == 3)) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {
}

void DiamondConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& m) const {
    std::cout << "\n     ";
    for (int c = 0; c < 7; c++) {
        std::cout << c << "   ";
    }
    std::cout << "\n";

    for (int r = 0; r < 7; r++) {
        std::cout << " " << r << "  ";
        for (int c = 0; c < 7; c++) {
            if (m[r][c] == '#') std::cout << "    ";   
            else std::cout << "[" << m[r][c] << "] ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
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
            players[i] = std::make_shared<DiamondMinimaxPlayer>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
    
