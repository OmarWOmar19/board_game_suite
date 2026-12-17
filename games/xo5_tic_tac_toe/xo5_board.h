#ifndef XO5_BOARD
#define XO5_BOARD

#include <vector>

#include "BoardGame_Framework.h"

class xo5_board : public bgf::Board<char> {

    public:
        xo5_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_lose(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

        // Number of three-in-a-row sequences this symbol has right now.
        int count_sequences(char symbol) const;

};

#endif