#ifndef XO4_BOARD
#define XO4_BOARD

#include <vector>

#include "BoardGame_Framework.h"

// 4x4 board where each player has 4 tokens and moves them one step at a time.
//
//   Start position:      O X O X
//                        . . . .
//                        . . . .
//                        X O X O
class xo4_board : public bgf::Board<char> {

    public:
        xo4_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        bool undo_move(const bgf::Move<char>& move) override;

        // True if this symbol has three tokens in a row, column or diagonal.
        bool has_line(char symbol) const;

};

#endif
