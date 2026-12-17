#ifndef INFINITY_BOARD
#define INFINITY_BOARD

#include <queue>
#include <utility>
#include <vector>

#include "BoardGame_Framework.h"

class infinity_board : public bgf::Board<char> {

    public:
        infinity_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

        // True if this symbol has three in a row right now.
        bool has_line(char symbol) const;

    private:
        // Positions (row, column) of the marks on the board, oldest first.
        std::queue<std::pair<int, int>> history;

};

#endif