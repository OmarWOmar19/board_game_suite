#ifndef MISERE_SESSION
#define MISERE_SESSION

#include <array>
#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "misere_board.h"
#include "misere_console_ui.h"

class misere_session : public game_session {

    std::shared_ptr<misere_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<misere_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif
