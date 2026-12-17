#include "numerical_board.h"

numerical_board::numerical_board() : bgf::Board<char>(3, 3, EMPTY) {}

bool numerical_board::is_used(int number) const {

    const char c = static_cast<char>('0' + number);

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == c) return true;
        }
    }

    return false;

}

bool numerical_board::update_board(const bgf::Move<char>& move) {

    const int x = move.get_x(), y = move.get_y();
    const int n = move.get_symbol() - '0';

    if (!in_bounds(x, y)) return false;
    if (n < 1 || n > 9) return false;
    if (board[x][y] != EMPTY) return false;     // cell taken
    if (is_used(n)) return false;               // number already used

    const bool odd_turn = (n_moves % 2 == 0);    // Player 1 moves first
    if ((n % 2 == 1) != odd_turn) return false;  // wrong parity for this turn

    board[x][y] = move.get_symbol();
    ++n_moves;

    return true;

}

bool numerical_board::undo_move(const bgf::Move<char>& move) {

    const int x = move.get_x(), y = move.get_y();
    
    if (!in_bounds(x, y) || board[x][y] == EMPTY) {
        return false;
    }
    
    board[x][y] = EMPTY;

    --n_moves;
    
    return true;

}

int numerical_board::line_sum(int x, int y, int dx, int dy) const {

    int sum = 0;
    
    for (int k = 0; k < 3; ++k) {
        const char c = board[x + k * dx][y + k * dy];
        if (c == EMPTY) { return -1; }
        sum += c - '0';
    }
    
    return sum;

}

bool numerical_board::line_sums_to_15() const {

    for (int i = 0; i < 3; ++i) {
        if (line_sum(i, 0, 0, 1) == TARGET_SUM) return true;  // row
        if (line_sum(0, i, 1, 0) == TARGET_SUM) return true;  // column
    }
    return line_sum(0, 0, 1, 1) == TARGET_SUM || line_sum(0, 2, 1, -1) == TARGET_SUM;               // anti-diagonal

}

bool numerical_board::is_win(const bgf::Player<char>& player) const {

    if (!line_sums_to_15()) return false;

    // The player who made the last move completed the line.
    const bool last_mover_was_odd = ((n_moves - 1) % 2 == 0);
    
    return (player.get_symbol() == ODD_SYMBOL) == last_mover_was_odd;

}

bool numerical_board::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !line_sums_to_15();
}

std::vector<bgf::Move<char>> numerical_board::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;
    const int start = (symbol == ODD_SYMBOL) ? 1 : 2;
    
    for (int n = start; n <= 9; n += 2) {
        if (is_used(n)) continue;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == EMPTY)
                moves.emplace_back(i, j, static_cast<char>('0' + n));
            }
        }
    }

    return moves;

}

std::unique_ptr<bgf::Board<char>> numerical_board::clone() const {
    return std::make_unique<numerical_board>(*this);
}