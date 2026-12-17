#include "memory_session.h"

bool memory_session::setup() {

    last_error.clear();

    board = std::make_shared<memory_board>();
    ui = std::make_shared<memory_console_ui>();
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

bool memory_session::run() {

    if (!engine) {
        last_error = "The Memory XO session has not been set up.";
        return false;
    }

    engine->run();

    ui->display_message("Final board (all marks revealed):");
    ui->display_board_matrix(board->get_board_matrix());

    return true;

}