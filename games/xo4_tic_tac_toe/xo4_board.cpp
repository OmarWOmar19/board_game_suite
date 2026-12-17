#include <cstdlib>

#include "xo4_board.h"

xo4_board::xo4_board() : bgf::Board<char>(4, 4, ' ') {

    // Top row: O X O X
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    // Bottom row: X O X O
    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';

}

bool xo4_board::update_board(const bgf::Move<char>& move) {

    // A move must say which token is moving.
    if (!move.has_origin()) return false;

    const int to_row = move.get_x();
    const int to_column = move.get_y();
    const int from_row = *move.get_from_x();
    const int from_column = *move.get_from_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(to_row, to_column) || !in_bounds(from_row, from_column)) return false;
    if (symbol != 'X' && symbol != 'O') return false;

    // The token must be yours, and the destination must be empty.
    if (board[from_row][from_column] != symbol) return false;
    if (board[to_row][to_column] != ' ') return false;

    // Exactly one step, horizontal or vertical.
    if (std::abs(to_row - from_row) + std::abs(to_column - from_column) != 1) return false;

    board[from_row][from_column] = ' ';
    board[to_row][to_column] = symbol;

    ++n_moves;

    return true;

}

bool xo4_board::undo_move(const bgf::Move<char>& move) {

    if (!move.has_origin()) return false;

    const int to_row = move.get_x();
    const int to_column = move.get_y();
    const int from_row = *move.get_from_x();
    const int from_column = *move.get_from_y();

    if (board[to_row][to_column] != move.get_symbol()) return false;

    // Put the token back where it came from.
    board[to_row][to_column] = ' ';
    board[from_row][from_column] = move.get_symbol();

    --n_moves;

    return true;

}

bool xo4_board::has_line(char symbol) const {

    // Directions: right, down, down-right, down-left.
    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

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
                    return true;
                }

            }
        }
    }

    return false;

}

bool xo4_board::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool xo4_board::is_draw(const bgf::Player<char>&) const {
    // Tokens keep moving, so the game only ends with a win.
    return false;
}

std::vector<bgf::Move<char>> xo4_board::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    // Up, down, left, right.
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {

            if (board[row][column] != symbol) continue;

            for (int d = 0; d < 4; ++d) {

                const int new_row = row + dx[d];
                const int new_column = column + dy[d];

                if (in_bounds(new_row, new_column) && board[new_row][new_column] == ' ') {
                    moves.emplace_back(new_row, new_column, symbol, row, column);
                }

            }
        }
    }

    return moves;

}
