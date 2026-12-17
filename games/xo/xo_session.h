#pragma once

#include "game_session.h"

#include "xo_board.h"
#include "xo_console_ui.h"

class xo_game_session : public game_session {
    
    private:
        std::shared_ptr<xo_board> board;
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        std::shared_ptr<xo_console_ui> ui;
        std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};