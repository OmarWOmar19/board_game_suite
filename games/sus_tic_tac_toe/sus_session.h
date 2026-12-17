#ifndef SUS_SESSION
#define SUS_SESSION

#include <array>
#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "sus_board.h"
#include "sus_console_ui.h"

class sus_session : public game_session {

    std::shared_ptr<sus_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<sus_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif
