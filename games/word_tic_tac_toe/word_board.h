#ifndef WORD_BOARD
#define WORD_BOARD

#include <set>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"

class word_board : public bgf::Board<char> {

    public:
        // The players only use these as identities, the moves themselves hold letters.
        static const char PLAYER1_SYMBOL = '1';
        static const char PLAYER2_SYMBOL = '2';

        word_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        bool undo_move(const bgf::Move<char>& move) override;

        // True if any row, column or diagonal currently spells a valid word.
        bool has_word() const;

        // False if dic.txt could not be read.
        bool dictionary_loaded() const;

    private:
        std::set<std::string> dictionary;   // valid 3-letter words in UPPERCASE

        std::string line_word(int x, int y, int dx, int dy) const;  // "" if the line has an empty cell

};

#endif