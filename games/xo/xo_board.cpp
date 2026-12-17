#include "xo_board.h"

xo_board::xo_board()
    : bgf::Board<char>(3, 3, ' ')
{
}

bool xo_board::update_board(
    const bgf::Move<char>& move
)
{
    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    // Check board boundaries.
    if (!in_bounds(row, column))
        return false;

    // Only X and O are allowed.
    if (symbol != 'X' && symbol != 'O')
        return false;

    // The selected cell must be empty.
    if (board[row][column] != ' ')
        return false;

    board[row][column] = symbol;

    ++n_moves;

    return true;
}

bool xo_board::is_win(
    const bgf::Player<char>& player
) const
{
    const char symbol = player.get_symbol();

    // Check rows and columns.
    for (int i = 0; i < 3; ++i)
    {
        const bool row_win =
            board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol;

        const bool column_win =
            board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol;

        if (row_win || column_win)
            return true;
    }

    // Check the main diagonal.
    const bool main_diagonal =
        board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol;

    // Check the other diagonal.
    const bool other_diagonal =
        board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol;

    return main_diagonal || other_diagonal;
}

bool xo_board::is_draw(
    const bgf::Player<char>&
) const
{
    // GameEngine checks is_win() before is_draw().
    return n_moves == 9;
}

std::vector<bgf::Move<char>>
xo_board::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < rows; ++row)
    {
        for (int column = 0; column < columns; ++column)
        {
            if (board[row][column] == ' ')
            {
                moves.emplace_back(
                    row,
                    column,
                    symbol
                );
            }
        }
    }

    return moves;
}