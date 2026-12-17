#ifndef NUMERICAL_SESSION
#define NUMERICAL_SESSION

#include <memory>

#include "game_session.h"
#include "BoardGame_Framework.h"
#include "numerical_board.h"
#include "numerical_console_ui.h"

class numerical_session : public game_session {

    std::shared_ptr<numerical_board> board;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::shared_ptr<numerical_console_ui> ui;
    std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif