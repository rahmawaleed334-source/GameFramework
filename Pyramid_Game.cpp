#include "Pyramid_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

namespace {
    const std::vector<std::pair<int, int>> pyramid_cells = {
        {0, 2},
        {1, 1}, {1, 2}, {1, 3},
        {2, 0}, {2, 1}, {2, 2}, {2, 3}, {2, 4}
    };

    const std::vector<std::array<std::pair<int, int>, 3>> winning_lines = {
        {{{1,1}, {1,2}, {1,3}}},
        {{{2,0}, {2,1}, {2,2}}},
        {{{2,1}, {2,2}, {2,3}}},
        {{{2,2}, {2,3}, {2,4}}},
        {{{0,2}, {1,2}, {2,2}}},
        {{{0,2}, {1,1}, {2,0}}},
        {{{0,2}, {1,3}, {2,4}}}
    };

    bool valid_pyramid_cell(int r, int c) {
        for (const auto& cell : pyramid_cells)
            if (cell.first == r && cell.second == c)
                return true;
        return false;
    }
}

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK) {}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();

    if (!in_bounds(x, y) || !valid_pyramid_cell(x, y) || board[x][y] != BLANK)
        return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();

    if (!in_bounds(x, y) || !valid_pyramid_cell(x, y) || board[x][y] != move.get_symbol())
        return false;

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (const auto& cell : pyramid_cells) {
        int r = cell.first, c = cell.second;

        if (board[r][c] == BLANK)
            moves.emplace_back(r, c, symbol);
    }

    return moves;
}

bool PyramidBoard::has_three(char symbol) const {
    for (const auto& line : winning_lines) {
        bool match = true;

        for (const auto& cell : line) {
            if (board[cell.first][cell.second] != symbol) {
                match = false;
                break;
            }
        }

        if (match) return true;
    }

    return false;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

int PyramidBoard::evaluate(char symbol) const {
    char opponent = symbol == 'X' ? 'O' : 'X';
    int score = 0;

    for (const auto& line : winning_lines) {
        int mine = 0, theirs = 0;

        for (const auto& cell : line) {
            char value = board[cell.first][cell.second];

            if (value == symbol) ++mine;
            else if (value == opponent) ++theirs;
        }

        if (theirs == 0)
            score += (mine == 2 ? 10 : mine == 1 ? 2 : 0);

        if (mine == 0)
            score -= (theirs == 2 ? 10 : theirs == 1 ? 2 : 0);
    }

    return score;
}

int PyramidBoard::evaluate_position(char symbol) const {
    return evaluate(symbol);
}

PyramidAI::PyramidAI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char PyramidAI::opponent_symbol() const {
    return symbol == 'X' ? 'O' : 'X';
}

int PyramidAI::minimax(bgf::Board<char>& position, int depth,
                       bool maximizing, int alpha, int beta) const {
    bgf::Player<char> self("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol(),
                               bgf::PlayerType::HUMAN);

    if (position.is_win(self)) return 100 - depth;
    if (position.is_win(opponent)) return depth - 100;
    if (position.is_draw(self)) return 0;

    char turn = maximizing ? symbol : opponent_symbol();
    auto moves = position.get_valid_moves(turn);

    if (moves.empty()) return 0;

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            position.update_board(move);

            best = std::max(best,
                minimax(position, depth + 1, false, alpha, beta));

            position.undo_move(move);
            alpha = std::max(alpha, best);

            if (beta <= alpha) break;
        }

        return best;
    }

    int best = std::numeric_limits<int>::max();

    for (const auto& move : moves) {
        position.update_board(move);

        best = std::min(best,
            minimax(position, depth + 1, true, alpha, beta));

        position.undo_move(move);
        beta = std::min(beta, best);

        if (beta <= alpha) break;
    }

    return best;
}

std::optional<bgf::Move<char>> PyramidAI::choose_move() {
    const bgf::Board<char>* original = get_board_ptr();

    if (!original) return std::nullopt;

    auto simulation = original->clone();
    if (!simulation) return std::nullopt;

    auto moves = simulation->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {
        simulation->update_board(move);

        int score = minimax(*simulation, 1, false,
            std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max());

        simulation->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players() {

    auto create = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        auto type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return std::make_shared<PyramidAI>(name, symbol);

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create("Player X", 'X'),
        create("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int row, column;

    std::cout << "\n" << player.get_name() << " ("
              << player.get_symbol()
              << "), enter row and column. Valid cells: "
              << "(0,2), (1,1)-(1,3), (2,0)-(2,4): ";

    while (!(std::cin >> row >> column) ||
           row < 0 || row > 2 ||
           column < 0 || column > 4 ||
           !valid_pyramid_cell(row, column)) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid cell. Enter a valid row and column: ";
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}

void PyramidConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {

    std::cout << "\n";

    std::cout << "          [" << matrix[0][2] << "]\n\n";

    std::cout << "      [" << matrix[1][1] << "] "
              << "[" << matrix[1][2] << "] "
              << "[" << matrix[1][3] << "]\n\n";

    std::cout << "  [" << matrix[2][0] << "] "
              << "[" << matrix[2][1] << "] "
              << "[" << matrix[2][2] << "] "
              << "[" << matrix[2][3] << "] "
              << "[" << matrix[2][4] << "]\n\n";
}