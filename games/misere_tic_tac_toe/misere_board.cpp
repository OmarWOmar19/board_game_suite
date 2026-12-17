#include "misere_board.h"

misere_board::misere_board() : bgf::Board<char>(3, 3, ' ') {}

bool misere_board::update_board(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(row, column)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[row][column] != ' ') return false;

    board[row][column] = symbol;

    ++n_moves;

    return true;

}

bool misere_board::undo_move(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();

    if (!in_bounds(row, column) || board[row][column] == ' ') return false;

    board[row][column] = ' ';

    --n_moves;

    return true;

}

bool misere_board::has_line(char symbol) const {

    // Check rows and columns.
    for (int i = 0; i < 3; ++i) {

        const bool row_line =
            board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol;

        const bool column_line =
            board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol;

        if (row_line || column_line) return true;

    }

    // Check both diagonals.
    const bool main_diagonal =
        board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol;

    const bool other_diagonal =
        board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol;

    return main_diagonal || other_diagonal;

}

bool misere_board::is_win(const bgf::Player<char>&) const {
    // Nobody wins by making a line. A player can only win when the opponent loses.
    return false;
}

bool misere_board::is_lose(const bgf::Player<char>& player) const {
    // The player who completes a line of their own marks loses.
    return has_line(player.get_symbol());
}

bool misere_board::is_draw(const bgf::Player<char>&) const {
    // GameEngine checks is_lose() before is_draw().
    return n_moves == 9;
}

std::vector<bgf::Move<char>> misere_board::get_valid_moves(char symbol) const {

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
