#include "Game4.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <limits>
#include<string>
#include <cctype>


// ==================== XOBoard ====================

XOBoard::XOBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    std::ifstream file("dic.txt");
    std::string word;
    while (file >> word) {
        for (char& c : word) {

            c = static_cast<char>(std::toupper (static_cast<unsigned char>(c)));
        }
        if (word.size() == 3) dic.insert(word);
    }


}


bool XOBoard::update_board(const bgf::Move<char>& move) {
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

bool XOBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool XOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    std::string  word;

    for (int i = 0; i < 3; ++i) {
        word.clear();

        for (int j = 0; j < 3; ++j) {
            word += board[i][j];
        }
        if (dic.contains(word)) return true;
    }



    for (int j = 0; j < 3; ++j) {
        word.clear();
        for (int i = 0; i < 3; ++i)
        {
            word += board[i][j];
        }
        if (dic.contains(word)) return true;
    }

    word.clear();
    for (int i = 0; i < 3; ++i) {
        word += board[i][i];
    }
    if (dic.contains(word)) return true;



    word.clear();
    for (int i = 0; i < 3; ++i) {
        word += board[i][2 - i];
    }
    if (dic.find(word) != dic.end()) return true;

    return false;
}

bool XOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> XOBoard::clone() const {
    return std::make_unique<XOBoard>(*this);
}


std::vector<bgf::Move<char>> XOBoard::get_valid_moves(char symbol) const {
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


// ==================== XOMinimaxPlayer ====================

// ==================== XOMinimaxPlayer ====================

XOMinimaxPlayer::XOMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}


// ==================== Minimax ====================

int XOMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing
) const {

    bgf::Player<char> probe(
        this->name,
        this->symbol,
        bgf::PlayerType::AI
    );

    // Check if a valid word was formed
    if (sim_board.is_win(probe)) {

        // The previous move was made by AI
        if (!is_maximizing) {
            return 10 - depth;
        }

        // The previous move was made by opponent
        else {
            return depth - 10;
        }
    }

    // Check for draw
    if (sim_board.is_draw(probe)) {
        return 0;
    }

    // Limit search depth
    if (depth >= 1) {
        return 0;
    }

    if (is_maximizing) {

        int best_score = std::numeric_limits<int>::min();

        // AI's turn
        for (const auto& move :
            sim_board.get_valid_moves(this->symbol)) {

            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(
                sim_board,
                depth + 1,
                false
            );

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }

    else {

        int best_score = std::numeric_limits<int>::max();

        // Opponent's turn
        for (const auto& move :
            sim_board.get_valid_moves(this->symbol)) {

            if (!sim_board.update_board(move)) {
                continue;
            }

            int score = minimax(
                sim_board,
                depth + 1,
                true
            );

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}


// ==================== Choose Move ====================

std::optional<bgf::Move<char>>
XOMinimaxPlayer::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board) {
        return std::nullopt;
    }

    // Create a copy of the current board
    std::unique_ptr<bgf::Board<char>> sim_board =
        board->clone();

    if (!sim_board) {
        return std::nullopt;
    }

    // Get all possible moves (empty cells + A to Z)
    std::vector<bgf::Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty()) {
        return std::nullopt;
    }

    int best_score = std::numeric_limits<int>::min();

    // Store all moves with the best score
    std::vector<bgf::Move<char>> best_moves;

    for (const auto& move : candidates) {

        if (!sim_board->update_board(move)) {
            continue;
        }

        // AI makes its move, opponent plays next
        int score = minimax(*sim_board, 0, false);

        // Restore the board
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

    // Randomly choose between equally good moves
    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<std::size_t> distribution(
        0,
        best_moves.size() - 1
    );

    return best_moves[distribution(rng)];
}

// ==================== XOConsoleUI ====================

XOConsoleUI::XOConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> XOConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player1", 'X'),
        create_player("Player2", 'O')
    };
}

std::optional<bgf::Move<char>> XOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2) and a letter: ";

    while (!(std::cin >> x >> y >> c) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(static_cast<unsigned char>(c))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 and a letter: ";
    }

    c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));

    return bgf::Move<char>(x, y, c);
}