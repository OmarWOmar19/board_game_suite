#include <string>

#include "xo5_session.h"

bool xo5_session::setup() {

    last_error.clear();

    board = std::make_shared<xo5_board>();
    ui = std::make_shared<xo5_console_ui>();

    players = ui->setup_players();

    for (auto& p : players) {
        if (!p) { last_error = "Failed to create players."; return false; }
    }

    engine = std::make_unique<bgf::GameEngine<char>>(board, players, ui);

    return true;

}

bool xo5_session::run() {

    if (!engine) {
        last_error = "Session not set up."; return false;
    }

    engine->run();

    // Show the final score of each player.
    ui->display_message(
        players[0]->get_name() + " (X): " + std::to_string(board->count_sequences('X')) + " sequences"
    );
    ui->display_message(
        players[1]->get_name() + " (O): " + std::to_string(board->count_sequences('O')) + " sequences"
    );

    return true;

}