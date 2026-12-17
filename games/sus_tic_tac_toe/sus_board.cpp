#include "sus_board.h"

sus_board::sus_board() : bgf::Board<char>(3, 3, ' '), s_score(0), u_score(0) {}

int sus_board::count_sus() const {

    int count = 0;

    // Rows and columns.
    for (int i = 0; i < 3; ++i) {

        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') ++count;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') ++count;

    }

    // Both diagonals.
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') ++count;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') ++count;

    return count;

}

void sus_board::add_score(char symbol, int points) {

    if (symbol == 'S') s_score += points;
    else u_score += points;

}

int sus_board::get_score(char symbol) const {
    return symbol == 'S' ? s_score : u_score;
}

bool sus_board::update_board(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();
    const char symbol = move.get_symbol();

    if (!in_bounds(row, column)) return false;
    if (symbol != 'S' && symbol != 'U') return false;
    if (board[row][column] != ' ') return false;

    const int before = count_sus();

    board[row][column] = symbol;

    // New S-U-S lines made by this move are points for the player who moved.
    add_score(symbol, count_sus() - before);

    ++n_moves;

    return true;

}

bool sus_board::undo_move(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();

    if (!in_bounds(row, column)) return false;

    const char symbol = board[row][column];

    if (symbol != 'S' && symbol != 'U') return false;

    const int before = count_sus();

    board[row][column] = ' ';

    // Take back the points this move had given.
    add_score(symbol, -(before - count_sus()));

    --n_moves;

    return true;

}

bool sus_board::is_win(const bgf::Player<char>& player) const {

    // The game only ends when the board is full.
    if (n_moves != 9) return false;

    const char mine = player.get_symbol();
    const char other = (mine == 'S') ? 'U' : 'S';

    return get_score(mine) > get_score(other);

}

bool sus_board::is_lose(const bgf::Player<char>& player) const {

    if (n_moves != 9) return false;

    const char mine = player.get_symbol();
    const char other = (mine == 'S') ? 'U' : 'S';

    return get_score(mine) < get_score(other);

}

bool sus_board::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && s_score == u_score;
}

std::vector<bgf::Move<char>> sus_board::get_valid_moves(char symbol) const {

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
