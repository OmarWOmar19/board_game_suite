#ifndef FOUR_BOARD
#define FOUR_BOARD

#include <vector>

#include "BoardGame_Framework.h"

// Connect Four: 6 rows x 7 columns. Marks fall to the lowest free cell of a column.
class four_board : public bgf::Board<char> {

    public:
        four_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        bool undo_move(const bgf::Move<char>& move) override;

        // True if this symbol has four marks in a row, column or diagonal.
        bool has_line(char symbol) const;

        // Number of 4-cell lines that hold exactly 'marks' of this symbol and
        // no mark of the opponent (the rest are empty). Used by the AI.
        int count_open_windows(char symbol, int marks) const;

};

#endif
