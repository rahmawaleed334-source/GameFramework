#include "FourByFour_Game.h"
#include <algorithm>
#include <limits>
#include <iostream>

FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    // Starting arrangement shown in the assignment: four tokens per player.
    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
    n_moves = 0;
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dx[] = {-1, 1, 0, 0};
    const int dy[] = {0, 0, -1, 1};

    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] != symbol) continue;
            for (int d = 0; d < 4; ++d) {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (in_bounds(nx, ny) && board[nx][ny] == BLANK)
                    moves.emplace_back(nx, ny, symbol, x, y);
            }
        }
    }
    return moves;
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;
    int to_x = move.get_x(), to_y = move.get_y();
    auto from = move.get_origin();
    int from_x = from->first, from_y = from->second;
    char symbol = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[from_x][from_y] != symbol || board[to_x][to_y] != BLANK) return false;
    int distance = std::abs(from_x - to_x) + std::abs(from_y - to_y);
    if (distance != 1) return false;

    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = symbol;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;
    auto from = move.get_origin();
    int from_x = from->first, from_y = from->second;
    int to_x = move.get_x(), to_y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[to_x][to_y] != symbol || board[from_x][from_y] != BLANK) return false;
    board[to_x][to_y] = BLANK;
    board[from_x][from_y] = symbol;
    --n_moves;
    return true;
}

bool FourByFourBoard::has_three(char symbol) const {
    // Every possible group of three consecutive cells in a row, column, or diagonal.
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c <= 1; ++c)
            if (board[r][c] == symbol && board[r][c + 1] == symbol && board[r][c + 2] == symbol) return true;
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r <= 1; ++r)
            if (board[r][c] == symbol && board[r + 1][c] == symbol && board[r + 2][c] == symbol) return true;
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c) {
            if (board[r][c] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c + 2] == symbol) return true;
            if (board[r][c + 2] == symbol && board[r + 1][c + 1] == symbol && board[r + 2][c] == symbol) return true;
        }
    }
    return false;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three(player.get_symbol());
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return get_valid_moves(player.get_symbol()).empty();
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

int FourByFourBoard::evaluate(char symbol) const {
    char opponent = (symbol == 'X') ? 'O' : 'X';
    int score = 0;
    auto score_line = [&](char a, char b, char c) {
        int mine = (a == symbol) + (b == symbol) + (c == symbol);
        int theirs = (a == opponent) + (b == opponent) + (c == opponent);
        if (theirs == 0) score += (mine == 2 ? 8 : mine == 1 ? 2 : 0);
        if (mine == 0) score -= (theirs == 2 ? 8 : theirs == 1 ? 2 : 0);};
    for (int r = 0; r < 4; ++r) for (int c = 0; c <= 1; ++c) score_line(board[r][c], board[r][c+1], board[r][c+2]);
    for (int c = 0; c < 4; ++c) for (int r = 0; r <= 1; ++r) score_line(board[r][c], board[r+1][c], board[r+2][c]);
    for (int r = 0; r <= 1; ++r) for (int c = 0; c <= 1; ++c) {
        score_line(board[r][c], board[r+1][c+1], board[r+2][c+2]);
        score_line(board[r][c+2], board[r+1][c+1], board[r+2][c]);
    }
    return score;
}

int FourByFourBoard::evaluate_position(char symbol) const { return evaluate(symbol); }

FourByFourAI::FourByFourAI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

char FourByFourAI::opponent_symbol() const { return this->symbol == 'X' ? 'O' : 'X'; }

int FourByFourAI::minimax(bgf::Board<char>& position, int depth, bool maximizing,
                          int alpha, int beta) const {
    bgf::Player<char> self("AI", this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
    if (position.is_win(self)) return 1000 - depth;
    if (position.is_win(opponent)) return depth - 1000;
    if (depth == 4) {
        const auto* b = dynamic_cast<const FourByFourBoard*>(&position);
        return b ? b->evaluate_position(this->symbol) : 0;
    }

    char turn_symbol = maximizing ? this->symbol : opponent_symbol();
    auto moves = position.get_valid_moves(turn_symbol);
    if (moves.empty()) return maximizing ? -900 + depth : 900 - depth;

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            if (!position.update_board(move)) continue;
            best = std::max(best, minimax(position, depth + 1, false, alpha, beta));
            position.undo_move(move);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    int best = std::numeric_limits<int>::max();
    for (const auto& move : moves) {
        if (!position.update_board(move)) continue;
        best = std::min(best, minimax(position, depth + 1, true, alpha, beta));
        position.undo_move(move);
        beta = std::min(beta, best);
        if (beta <= alpha) break;
    }
    return best;
}

std::optional<bgf::Move<char>> FourByFourAI::choose_move() {
    const bgf::Board<char>* original = this->get_board_ptr();
    if (!original) return std::nullopt;
    auto simulation = original->clone();
    if (!simulation) return std::nullopt;
    auto moves = simulation->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;
    for (const auto& move : moves) {
        if (!simulation->update_board(move)) continue;
        int score = minimax(*simulation, 1, false,
                            std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
        simulation->undo_move(move);
        if (score > best_score) { best_score = score; best_move = move; }
    }
    return best_move;
}

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        auto type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        if (type == bgf::PlayerType::AI) return std::make_shared<FourByFourAI>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {create("Player X", 'X'), create("Player O", 'O')};
}

std::optional<bgf::Move<char>> FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x, from_y, to_x, to_y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter FROM row column then TO row column (0-3): ";
    while (!(std::cin >> from_x >> from_y >> to_x >> to_y) ||
           from_x < 0 || from_x > 3 || from_y < 0 || from_y > 3 ||
           to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter four numbers from 0 to 3: ";
    }
    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}