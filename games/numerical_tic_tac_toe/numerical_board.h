#ifndef NUMERICAL_BOARD
#define NUMERICAL_BOARD

#include <memory>
#include <vector>
#include "BoardGame_Framework.h"

class numerical_board : public bgf::Board<char> {
    public:
        static const char EMPTY       = ' ';
        static const char ODD_SYMBOL  = 'O';   // Player 1
        static const char EVEN_SYMBOL = 'E';   // Player 2
        static const int  TARGET_SUM  = 15;

        numerical_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

        bool undo_move(const bgf::Move<char>& move) override;
        std::unique_ptr<bgf::Board<char>> clone() const override;

        // True if any complete line currently sums to TARGET_SUM.
        bool line_sums_to_15() const;

    private:
        bool is_used(int number) const;
        int  line_sum(int x, int y, int dx, int dy) const;  // -1 if the line has an empty cell

};

#endif