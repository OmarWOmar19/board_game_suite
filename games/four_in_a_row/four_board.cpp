#include "four_board.h"

four_board::four_board() : bgf::Board<char>(6, 7, ' ') {}

bool four_board::update_board(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(row, column)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[row][column] != ' ') return false;

    // The mark must land on the lowest free cell: the cell below must be taken.
    if (row < rows - 1 && board[row + 1][column] == ' ') return false;

    board[row][column] = symbol;

    ++n_moves;

    return true;

}

bool four_board::undo_move(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();

    if (!in_bounds(row, column)) return false;
    if (board[row][column] != 'X' && board[row][column] != 'O') return false;

    board[row][column] = ' ';

    --n_moves;

    return true;

}

int four_board::count_open_windows(char symbol, int marks) const {

    // Directions: right, down, down-right, down-left.
    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    int count = 0;

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            for (int d = 0; d < 4; ++d) {

                // The last cell of the 4-cell line starting here.
                const int end_row = row + 3 * dx[d];
                const int end_column = column + 3 * dy[d];

                if (!in_bounds(end_row, end_column)) continue;

                int mine = 0;
                int empty = 0;

                for (int k = 0; k < 4; ++k) {

                    const char c = board[row + k * dx[d]][column + k * dy[d]];

                    if (c == symbol) ++mine;
                    else if (c == ' ') ++empty;

                }

                if (mine == marks && mine + empty == 4) ++count;

            }
        }
    }

    return count;

}

bool four_board::has_line(char symbol) const {
    return count_open_windows(symbol, 4) > 0;
}

bool four_board::is_win(const bgf::Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool four_board::is_draw(const bgf::Player<char>&) const {
    // GameEngine checks is_win() before is_draw().
    return n_moves == rows * columns;
}

std::vector<bgf::Move<char>> four_board::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    // Center columns first: they are usually the best, which also speeds up the AI.
    const int order[7] = {3, 2, 4, 1, 5, 0, 6};

    for (int column : order) {

        // Find the lowest free cell of this column.
        for (int row = rows - 1; row >= 0; --row) {
            if (board[row][column] == ' ') {
                moves.emplace_back(row, column, symbol);
                break;
            }
        }

    }

    return moves;

}
