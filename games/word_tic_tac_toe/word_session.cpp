#include <filesystem>
#include <iostream>

#include "word_session.h"

bool word_session::setup() {

    last_error.clear();

    board = std::make_shared<word_board>();

    if (!board->dictionary_loaded()) {
        last_error = "Could not read dic.txt (it must be next to the program).";
        std::cout << last_error << "\n";
        std::cout << "The program is looking in: " << std::filesystem::current_path().string() << "\n";
        return false;
    }

    ui = std::make_shared<word_console_ui>();

    players = ui->setup_players();

    for (auto& p : players) {
        if (!p) { last_error = "Failed to create players."; return false; }
    }

    engine = std::make_unique<bgf::GameEngine<char>>(board, players, ui);

    return true;

}

bool word_session::run() {

    if (!engine) {
        last_error = "Session not set up."; return false;
    }

    engine->run();

    return true;

}