#ifndef MISERE_BOARD
#define MISERE_BOARD

#include <vector>

#include "BoardGame_Framework.h"

class misere_board : public bgf::Board<char> {

    public:
        misere_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_lose(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        bool undo_move(const bgf::Move<char>& move) override;

        // True if this symbol has three in a row right now.
        bool has_line(char symbol) const;

};

#endif
