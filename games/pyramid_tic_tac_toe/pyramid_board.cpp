#include <cstdlib>

#include "pyramid_board.h"

// Number of usable cells in the pyramid (1 + 3 + 5).
static const int TOTAL_CELLS = 9;

pyramid_board::pyramid_board() : bgf::Board<char>(3, 5, ' ') {

    // Row 0 uses 1 cell, row 1 uses 3 cells, row 2 uses 5 cells (all around column 2).
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 5; ++column) {

            if (std::abs(column - 2) > row) board[row][column] = '#';

        }
    }

}

bool pyramid_board::update_board(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(row, column)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[row][column] != ' ') return false;   // taken or not part of the pyramid

    board[row][column] = symbol;

    ++n_moves;

    return true;

}

bool pyramid_board::undo_move(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();

    if (!in_bounds(row, column)) return false;
    if (board[row][column] != 'X' && board[row][column] != 'O') return false;

    board[row][column] = ' ';

    --n_moves;

    return true;

}

bool pyramid_board::has_line(char symbol) const {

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

bool pyramid_board::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool pyramid_board::is_draw(const bgf::Player<char>&) const {
    // GameEngine checks is_win() before is_draw().
    return n_moves == TOTAL_CELLS;
}

std::vector<bgf::Move<char>> pyramid_board::get_valid_moves(char symbol) const {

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
