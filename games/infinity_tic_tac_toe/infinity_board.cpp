#include "infinity_board.h"

infinity_board::infinity_board() : bgf::Board<char>(3, 3, ' ') {}

bool infinity_board::update_board(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(row, column)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[row][column] != ' ') return false;

    // 6 marks are already on the board, so the oldest one vanishes
    // before the new mark is placed (each player keeps 3 marks at most).
    if (history.size() == 6) {
        const std::pair<int, int> oldest = history.front();
        history.pop();
        board[oldest.first][oldest.second] = ' ';
    }

    board[row][column] = symbol;
    history.push(std::make_pair(row, column));

    ++n_moves;

    return true;

}

bool infinity_board::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool infinity_board::has_line(char symbol) const {

    // Check rows and columns.
    for (int i = 0; i < 3; ++i) {

        const bool row_win =
            board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol;

        const bool column_win =
            board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol;

        if (row_win || column_win) return true;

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

bool infinity_board::is_draw(const bgf::Player<char>&) const {
    // Marks vanish, so the board never fills: the game only ends with a win.
    return false;
}

std::vector<bgf::Move<char>> infinity_board::get_valid_moves(char symbol) const {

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