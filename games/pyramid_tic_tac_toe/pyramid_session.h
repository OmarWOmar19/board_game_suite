#ifndef PYRAMID_SESSION
#define PYRAMID_SESSION

#include <array>
#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "pyramid_board.h"
#include "pyramid_console_ui.h"

class pyramid_session : public game_session {

    std::shared_ptr<pyramid_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<pyramid_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif
