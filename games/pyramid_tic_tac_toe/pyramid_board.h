#ifndef PYRAMID_BOARD
#define PYRAMID_BOARD

#include <vector>

#include "BoardGame_Framework.h"

// A pyramid stored in a 3x5 grid (9 usable cells). Unusable cells hold '#'.
//
//        # # . # #
//        # . . . #
//        . . . . .
class pyramid_board : public bgf::Board<char> {

    public:
        pyramid_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        bool undo_move(const bgf::Move<char>& move) override;

        // True if this symbol has three marks in a row, column or diagonal.
        bool has_line(char symbol) const;

};

#endif
