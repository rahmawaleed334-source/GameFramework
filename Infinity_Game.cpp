#include <limits>
#include "Infinity_Game.h"

InfinityBoard::InfinityBoard() : bgf::Board<char>(3, 3, ' ') {
}

bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    board[x][y] = move.get_symbol();
    n_moves++;
    history.push_back({ x, y });

    if (has_line(move.get_symbol())) {
        winner = move.get_symbol();
        return true;
    }

    if (history.size() > 6) {
        board[history[0].first][history[0].second] = ' ';
        history.erase(history.begin());
    }

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return winner == player.get_symbol();
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

InfinityMinimaxPlayer::InfinityMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char InfinityMinimaxPlayer::opponent_symbol() const {
    if (get_symbol() == 'X') return 'O';
    return 'X';
}

int InfinityMinimaxPlayer::minimax(bgf::Board<char>& b, int depth, bool is_max) const {
    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (b.is_win(me)) return 10 - depth;
    if (b.is_win(opp)) return depth - 10;

    if (depth == 6) return 0;

    if (is_max) {
        int best = -1000;
        for (auto move : b.get_valid_moves(get_symbol())) {
            std::unique_ptr<bgf::Board<char>> next = b.clone();
            next->update_board(move);
            int score = minimax(*next, depth + 1, false);
            if (score > best) best = score;
        }
        return best;
    }
    else {
        int best = 1000;
        for (auto move : b.get_valid_moves(opponent_symbol())) {
            std::unique_ptr<bgf::Board<char>> next = b.clone();
            next->update_board(move);
            int score = minimax(*next, depth + 1, true);
            if (score < best) best = score;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> InfinityMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = get_board_ptr();
    if (!board) return std::nullopt;
    std::vector<bgf::Move<char>> moves = board->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -1000;
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (auto move : moves) {
        std::unique_ptr<bgf::Board<char>> next = board->clone();
        next->update_board(move);
        int score = minimax(*next, 0, false);

        if (score > best_score || (score == best_score && move.get_x() == 1 && move.get_y() == 1)) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

InfinityConsoleUI::InfinityConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::string labels[2] = { "Player X", "Player O" };
    char symbols[2] = { 'X', 'O' };
    for (int i = 0; i < 2; i++) {
        std::string name = prompt_player_name(labels[i]);
        bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<InfinityMinimaxPlayer>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
