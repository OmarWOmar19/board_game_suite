#ifndef XO5_SESSION
#define XO5_SESSION

#include <array>
#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "xo5_board.h"
#include "xo5_console_ui.h"

class xo5_session : public game_session {

    std::shared_ptr<xo5_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<xo5_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif