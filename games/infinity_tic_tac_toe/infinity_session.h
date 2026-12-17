#ifndef INFINITY_SESSION
#define INFINITY_SESSION

#include <array>
#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "infinity_board.h"
#include "infinity_console_ui.h"

class infinity_session : public game_session {

    std::shared_ptr<infinity_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<infinity_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif