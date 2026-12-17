#include <iostream>
#include <limits>
#include <string>

#include "xo4_console_ui.h"
#include "xo4_minimax_player.h"

xo4_console_ui::xo4_console_ui() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> xo4_console_ui::setup_players() {

    display_message("\n=== 4 x 4 Tic-Tac-Toe ===");
    display_message("Move one of your tokens one step (up, down, left or right) to an empty cell.");
    display_message("Align three of your tokens to win!");

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = {'X', 'O'};
    const char* labels[2] = {"Player 1", "Player 2"};

    for (int i = 0; i < 2; ++i) {

        const std::string name = prompt_player_name(labels[i]);
        const bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<xo4_minimax_player>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }

    }

    return players;

}

std::optional<bgf::Move<char>> xo4_console_ui::get_human_move(const bgf::Player<char>& player) {

    int from_row = 0;
    int from_column = 0;
    int to_row = 0;
    int to_column = 0;

    std::cout
        << player.get_name()
        << " (" << player.get_symbol() << ")"
        << ", enter the token's row and column, then the new row and column (0-3), e.g. 0 1 1 1: ";

    if (!(std::cin >> from_row >> from_column >> to_row >> to_column)) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        return std::nullopt;

    }

    return bgf::Move<char>(to_row, to_column, player.get_symbol(), from_row, from_column);

}
