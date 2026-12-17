#include "numerical_session.h"

bool numerical_session::setup() {
    
    board = std::make_shared<numerical_board>();
    ui = std::make_shared<numerical_console_ui>();

    players = ui->setup_players();

    for (auto& p : players) {
        if (!p) { last_error = "Failed to create players."; return false; }
    }

    engine = std::make_unique<bgf::GameEngine<char>>(board, players, ui);

    return true;

}

bool numerical_session::run() {

    if (!engine) { 
        last_error = "Session not set up."; return false; 
    }
    
    engine->run();
    
    return true;

}