#ifndef FOUR_SESSION
#define FOUR_SESSION

#include <array>
#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "four_board.h"
#include "four_console_ui.h"

class four_session : public game_session {

    std::shared_ptr<four_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<four_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif
