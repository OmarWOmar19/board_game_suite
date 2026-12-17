#include "xo5_board.h"

// The game ends after 24 moves (12 for each player), one square stays empty.
static const int TOTAL_MOVES = 24;

xo5_board::xo5_board() : bgf::Board<char>(5, 5, ' ') {}

bool xo5_board::update_board(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if (n_moves >= TOTAL_MOVES) return false;
    if (!in_bounds(row, column)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[row][column] != ' ') return false;

    board[row][column] = symbol;

    ++n_moves;

    return true;

}

int xo5_board::count_sequences(char symbol) const {

    // Directions: right, down, down-right, down-left.
    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    int count = 0;

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            for (int d = 0; d < 4; ++d) {

                // The last cell of the 3-cell line starting here.
                const int end_row = row + 2 * dx[d];
                const int end_column = column + 2 * dy[d];

                if (!in_bounds(end_row, end_column)) continue;

                if (board[row][column] == symbol &&
                    board[row + dx[d]][column + dy[d]] == symbol &&
                    board[end_row][end_column] == symbol) {
                    ++count;
                }

            }
        }
    }

    return count;

}

bool xo5_board::is_win(const bgf::Player<char>& player) const {

    if (n_moves != TOTAL_MOVES) return false;

    const char mine = player.get_symbol();
    const char other = (mine == 'X') ? 'O' : 'X';

    return count_sequences(mine) > count_sequences(other);

}

bool xo5_board::is_lose(const bgf::Player<char>& player) const {

    if (n_moves != TOTAL_MOVES) return false;

    const char mine = player.get_symbol();
    const char other = (mine == 'X') ? 'O' : 'X';

    return count_sequences(mine) < count_sequences(other);

}

bool xo5_board::is_draw(const bgf::Player<char>&) const {
    return n_moves == TOTAL_MOVES && count_sequences('X') == count_sequences('O');
}

std::vector<bgf::Move<char>> xo5_board::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] == ' ') {
                moves.emplace_back(row, column, symbol);
            }
        }
    }

    return moves;

}