#ifndef DIAMOND_SESSION
#define DIAMOND_SESSION

#include <array>
#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "diamond_board.h"
#include "diamond_console_ui.h"

class diamond_session : public game_session {

    std::shared_ptr<diamond_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<diamond_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif