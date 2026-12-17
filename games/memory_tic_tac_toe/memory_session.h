#ifndef MEMORY_SESSION
#define MEMORY_SESSION

#include "game_session.h"

#include "memory_board.h"
#include "memory_console_ui.h"

class memory_session : public game_session {

    private:
        std::shared_ptr<memory_board> board;
        std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
        std::shared_ptr<memory_console_ui> ui;
        std::unique_ptr<bgf::GameEngine<char>> engine;

    public:
        bool setup() override;
        bool run() override;

};

#endif