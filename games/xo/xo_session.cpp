#include "xo_session.h"

bool xo_game_session::setup() {

    last_error.clear();

    board = std::make_shared<xo_board>();

    ui = std::make_shared<xo_console_ui>();

    players = ui->setup_players();

    if (!players[0] || !players[1]) {
        last_error = "Could not create both players.";
        return false;
    }

    engine = std::make_unique<bgf::GameEngine<char>>(
        board,
        players,
        ui
    );

    return true;

}

bool xo_game_session::run() {

    if (!engine) {
        last_error = "The XO session has not been set up.";
        return false;
    }

    engine->run();

    return true;

}