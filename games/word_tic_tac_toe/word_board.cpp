#include <cctype>
#include <fstream>

#include "word_board.h"

word_board::word_board() : bgf::Board<char>(3, 3, ' ') {

    // Look for dic.txt in the working folder and in a few folders above it.
    const char* paths[] = {"dic.txt", "../dic.txt", "../../dic.txt", "../../../dic.txt"};

    for (const char* path : paths) {

        std::ifstream file(path);
        std::string word;

        while (file >> word) {

            if (word.size() != 3) continue;

            for (char& c : word) {
                c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }

            dictionary.insert(word);

        }

        if (!dictionary.empty()) break;

    }

}

bool word_board::dictionary_loaded() const {
    return !dictionary.empty();
}

bool word_board::update_board(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();
    const char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(row, column)) return false;
    if (letter < 'A' || letter > 'Z') return false;
    if (board[row][column] != ' ') return false;

    board[row][column] = letter;

    ++n_moves;

    return true;

}

bool word_board::undo_move(const bgf::Move<char>& move) {

    const int row = move.get_x();
    const int column = move.get_y();

    if (!in_bounds(row, column) || board[row][column] == ' ') return false;

    board[row][column] = ' ';

    --n_moves;

    return true;

}

std::string word_board::line_word(int x, int y, int dx, int dy) const {

    std::string word;

    for (int k = 0; k < 3; ++k) {

        const char c = board[x + k * dx][y + k * dy];

        if (c == ' ') return "";

        word += c;

    }

    return word;

}

bool word_board::has_word() const {

    for (int i = 0; i < 3; ++i) {
        if (dictionary.count(line_word(i, 0, 0, 1))) return true;   // row, left to right
        if (dictionary.count(line_word(0, i, 1, 0))) return true;   // column, top to bottom
    }

    return dictionary.count(line_word(0, 0, 1, 1)) > 0 ||          // diagonal
           dictionary.count(line_word(0, 2, 1, -1)) > 0;           // other diagonal

}

bool word_board::is_win(const bgf::Player<char>& player) const {

    if (!has_word()) return false;

    // The player who made the last move formed the word.
    const bool last_mover_was_player1 = ((n_moves - 1) % 2 == 0);

    return (player.get_symbol() == PLAYER1_SYMBOL) == last_mover_was_player1;

}

bool word_board::is_draw(const bgf::Player<char>&) const {
    return n_moves == 9 && !has_word();
}

std::vector<bgf::Move<char>> word_board::get_valid_moves(char) const {

    std::vector<bgf::Move<char>> moves;

    // Every empty cell with every letter.
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (board[row][column] != ' ') continue;
            for (char letter = 'A'; letter <= 'Z'; ++letter) {
                moves.emplace_back(row, column, letter);
            }
        }
    }

    return moves;

}