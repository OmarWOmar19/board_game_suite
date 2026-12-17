#pragma once

#include "../../framework/BoardGame_Framework.h"

class memory_board : public bgf::Board<char> {
    
    public:
        memory_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;

        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

        std::vector<std::vector<char>> get_display_matrix() const override;

};