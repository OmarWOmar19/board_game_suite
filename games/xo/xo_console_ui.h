#pragma once

#include "../../framework/BoardGame_Framework.h"

class xo_console_ui : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_xo_player_type(
        const std::string& label
    );

public:
    xo_console_ui();

    std::array<
        std::shared_ptr<bgf::Player<char>>,
        2
    > setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;
};