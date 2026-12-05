#include"NumericalBoard.h"

NumericalBoard::NumericalBoard():bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int sym = move.get_symbol();

    if (!in_bounds(x, y)||board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool NumericalBoard::is_win(const bgf::Player<int>& Player) const {
    for (int i = 0; i < 3; ++i) {
        bool row_filled =board[i][0] !=BLANK && board[i][1] !=BLANK && board[i][2]!=BLANK;
        if (row_filled && board[i][0]+board[i][1]+board[i][2]==15){
            return true;
        }
         bool col_filled =board[0][i] !=BLANK && board[1][i] !=BLANK && board[2][i]!=BLANK;
        if(col_filled && board[0][i]+board[1][i]+board[2][i]==15){
            return true;
        }
    }

    bool diag1_filled =board[0][0] !=BLANK && board[1][1] !=BLANK && board[2][2] !=BLANK ;
    if (diag1_filled && board[0][0]+board[1][1]+board[2][2]==15) {
        return true ;
}
      bool diag2_filled=board[0][2] !=BLANK && board[1][1] !=BLANK && board[2][0] !=BLANK ;
      if(diag2_filled && board[0][2]+board[1][1] + board[2][0]==15)   return true ;


      return false;
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}
std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}
std::vector<bgf::Move<int>>NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    moves.reserve(9 - n_moves);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<int>(i,j,symbol));
            }
        }
    }
    return moves;
}
