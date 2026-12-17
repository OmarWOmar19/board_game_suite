#ifndef XO4_SESSION
#define XO4_SESSION

#include <array>
#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "xo4_board.h"
#include "xo4_console_ui.h"

class xo4_session : public game_session {

    std::shared_ptr<xo4_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<xo4_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif
