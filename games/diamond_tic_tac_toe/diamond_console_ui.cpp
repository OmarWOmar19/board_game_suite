#include <iostream>
#include <limits>
#include <string>

#include "diamond_console_ui.h"
#include "diamond_minimax_player.h"

diamond_console_ui::diamond_console_ui() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> diamond_console_ui::setup_players() {

    display_message("\n=== Diamond Tic-Tac-Toe ===");
    display_message("Cells marked # are not part of the diamond.");
    display_message("Win by having a line of 4 AND a line of 3 in different directions.");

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
            players[i] = std::make_shared<diamond_minimax_player>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }

    }

    return players;

}

std::optional<bgf::Move<char>> diamond_console_ui::get_human_move(const bgf::Player<char>& player) {

    int row = 0;
    int column = 0;

    std::cout
        << player.get_name()
        << " (" << player.get_symbol() << ")"
        << ", enter row and column (0-4), e.g. 2 2: ";

    if (!(std::cin >> row >> column)) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        return std::nullopt;

    }

    return bgf::Move<char>(row, column, player.get_symbol());

}