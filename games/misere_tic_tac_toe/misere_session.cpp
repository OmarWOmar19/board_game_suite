#include "misere_session.h"

bool misere_session::setup() {

    last_error.clear();

    board = std::make_shared<misere_board>();
    ui = std::make_shared<misere_console_ui>();

    players = ui->setup_players();

    for (auto& p : players) {
        if (!p) { last_error = "Failed to create players."; return false; }
    }

    engine = std::make_unique<bgf::GameEngine<char>>(board, players, ui);

    return true;

}

bool misere_session::run() {

    if (!engine) {
        last_error = "Session not set up."; return false;
    }

    engine->run();

    return true;

}
