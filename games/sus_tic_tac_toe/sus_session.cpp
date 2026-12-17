#include <string>

#include "sus_session.h"

bool sus_session::setup() {

    last_error.clear();

    board = std::make_shared<sus_board>();
    ui = std::make_shared<sus_console_ui>();

    players = ui->setup_players();

    for (auto& p : players) {
        if (!p) { last_error = "Failed to create players."; return false; }
    }

    engine = std::make_unique<bgf::GameEngine<char>>(board, players, ui);

    return true;

}

bool sus_session::run() {

    if (!engine) {
        last_error = "Session not set up."; return false;
    }

    engine->run();

    // Show the final score of each player.
    ui->display_message(
        players[0]->get_name() + " (S): " + std::to_string(board->get_score('S')) + " points"
    );
    ui->display_message(
        players[1]->get_name() + " (U): " + std::to_string(board->get_score('U')) + " points"
    );

    return true;

}
