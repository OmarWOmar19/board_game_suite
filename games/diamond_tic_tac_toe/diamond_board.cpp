#include <cstdlib>

#include "diamond_board.h"

// Number of usable cells in the diamond (1 + 3 + 5 + 3 + 1).
static const int TOTAL_CELLS = 13;

diamond_board::diamond_board() : bgf::Board<char>(5, 5, ' ') {

    // A cell belongs to the diamond if it is at most 2 steps from the center.
    for (int row = 0; row < 5; ++row) {
        for (int column = 0; column < 5; ++column) {

            const int distance = std::abs(row - 2) + std::abs(column - 2);

            if (distance > 2) board[row][column] = '#';

        }
    }

}

bool diamond_board::update_board(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(row, column)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[row][column] != ' ') return false;   // taken or not part of the diamond

    board[row][column] = symbol;

    ++n_moves;

    return true;

}

bool diamond_board::undo_move(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();

    if (!in_bounds(row, column)) return false;
    if (board[row][column] != 'X' && board[row][column] != 'O') return false;

    board[row][column] = ' ';

    --n_moves;

    return true;

}

bool diamond_board::line_exists(char symbol, int direction, int length) const {

    // Directions: right, down, down-right, down-left.
    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {

            const int end_row = row + (length - 1) * dx[direction];
            const int end_column = column + (length - 1) * dy[direction];

            if (!in_bounds(end_row, end_column)) continue;

            bool all_match = true;

            for (int k = 0; k < length; ++k) {
                if (board[row + k * dx[direction]][column + k * dy[direction]] != symbol) {
                    all_match = false;
                    break;
                }
            }

            if (all_match) return true;

        }
    }

    return false;

}

bool diamond_board::has_winning_lines(char symbol) const {

    // A line of 4 and a line of 3 in different directions.
    // Lines in different directions share at most one cell, so that is always allowed.
    for (int d4 = 0; d4 < 4; ++d4) {

        if (!line_exists(symbol, d4, 4)) continue;

        for (int d3 = 0; d3 < 4; ++d3) {
            if (d3 != d4 && line_exists(symbol, d3, 3)) return true;
        }

    }

    return false;

}

bool diamond_board::is_win(const bgf::Player<char>& player) const {
    return has_winning_lines(player.get_symbol());
}

bool diamond_board::is_draw(const bgf::Player<char>&) const {
    // GameEngine checks is_win() before is_draw().
    return n_moves == TOTAL_CELLS;
}

std::vector<bgf::Move<char>> diamond_board::get_valid_moves(char symbol) const {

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