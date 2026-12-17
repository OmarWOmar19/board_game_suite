#ifndef DIAMOND_BOARD
#define DIAMOND_BOARD

#include <vector>

#include "BoardGame_Framework.h"

class diamond_board : public bgf::Board<char> {

    public:
        diamond_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        bool undo_move(const bgf::Move<char>& move) override;

        // True if this symbol has a line of 4 and a line of 3 in different directions.
        bool has_winning_lines(char symbol) const;

    private:
        // True if there is a line of the given length in the given direction (0-3).
        bool line_exists(char symbol, int direction, int length) const;

};

#endif
