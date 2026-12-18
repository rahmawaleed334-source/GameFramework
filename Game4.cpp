#include "Game4.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <utility>

// ==================== WordXOBoard ====================

WordXOBoard::WordXOBoard()
    : bgf::Board<char>(3, 3, BLANK) {

    std::ifstream file("dic.txt");
    std::string word;

    while (file >> word) {
        for (char& c : word) {
            c = static_cast<char>(
                std::toupper(static_cast<unsigned char>(c))
            );
        }

        if (word.size() == 3) {
            dic.insert(word);
        }
    }
}

bool WordXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordXOBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordXOBoard::is_win(const bgf::Player<char>& player) const {
    std::string word;

    // Check rows
    for (int i = 0; i < 3; ++i) {
        word.clear();

        for (int j = 0; j < 3; ++j) {
            word += board[i][j];
        }

        if (dic.find(word) != dic.end()) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; ++j) {
        word.clear();

        for (int i = 0; i < 3; ++i) {
            word += board[i][j];
        }

        if (dic.find(word) != dic.end()) {
            return true;
        }
    }

    // Check main diagonal
    word.clear();

    for (int i = 0; i < 3; ++i) {
        word += board[i][i];
    }

    if (dic.find(word) != dic.end()) {
        return true;
    }

    // Check other diagonal
    word.clear();

    for (int i = 0; i < 3; ++i) {
        word += board[i][2 - i];
    }

    return dic.find(word) != dic.end();
}

bool WordXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordXOBoard::clone() const {
    return std::make_unique<WordXOBoard>(*this);
}

std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char letter = 'A'; letter <= 'Z'; ++letter) {
                    moves.emplace_back(i, j, letter);
                }
            }
        }
    }

    return moves;
}

// ==================== WordXOMinimaxPlayer ====================

WordXOMinimaxPlayer::WordXOMinimaxPlayer(
    std::string name,
    char symbol
)
    : bgf::Player<char>(
        std::move(name),
        symbol,
        bgf::PlayerType::AI
    ) {
}

char WordXOMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int WordXOMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const {

    bgf::Player<char> probe(
        this->name,
        this->symbol,
        bgf::PlayerType::AI
    );

    if (sim_board.is_win(probe)) {
        return is_maximizing ? depth - 10 : 10 - depth;
    }

    if (sim_board.is_draw(probe)) {
        return 0;
    }

    if (depth >= 1) {
        return 0;
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }

    int best_score = std::numeric_limits<int>::max();
    for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
        if (!sim_board.update_board(move)) {
            continue;
        }

        int score = minimax(sim_board, depth + 1, true);
        sim_board.undo_move(move);

        best_score = std::min(best_score, score);
    }

    return best_score;
}

// ==================== Choose Move ====================

std::optional<bgf::Move<char>>
WordXOMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board) {
        return std::nullopt;
    }

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();

    if (!sim_board) {
        return std::nullopt;
    }

    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();

    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : candidates) {
        if (!sim_board->update_board(move)) {
            continue;
        }

        int score = minimax(*sim_board, 0, false);

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(move);
        }
        else if (score == best_score) {
            best_moves.push_back(move);
        }
    }

    if (best_moves.empty()) {
        return std::nullopt;
    }

    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<std::size_t> distribution(
        0,
        best_moves.size() - 1
    );

    return best_moves[distribution(rng)];
}

// ==================== WordXOConsoleUI ====================

WordXOConsoleUI::WordXOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordXOConsoleUI::setup_players() {

    auto create_player =
        [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {

        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );

        case bgf::PlayerType::AI:
            return std::make_shared<WordXOMinimaxPlayer>(
                name, symbol
            );

        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
    };

    return {
        create_player("Player1", 'X'),
        create_player("Player2", 'O')
    };
}

std::optional<bgf::Move<char>>
WordXOConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int x, y;
    char c;

    std::cout << "\n" << player.get_name()
        << " (" << player.get_symbol()
        << "), enter x and y (0 to 2) and a letter: ";

    while (
        !(std::cin >> x >> y >> c) ||
        x < 0 || x > 2 ||
        y < 0 || y > 2 ||
        !std::isalpha(static_cast<unsigned char>(c))
    ) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid input. Enter two numbers "
                     "between 0 and 2 and a letter: ";
    }

    c = static_cast<char>(
        std::toupper(static_cast<unsigned char>(c))
    );

    return bgf::Move<char>(x, y, c);
}
