#include <iostream>
#include <limits>
#include <string>

#include "four_console_ui.h"
#include "four_minimax_player.h"

four_console_ui::four_console_ui() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> four_console_ui::setup_players() {

    display_message("\n=== Four-in-a-row ===");
    display_message("Choose a column, your mark goes to the lowest free cell.");
    display_message("Get four of your marks in a row, column or diagonal to win!");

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
            players[i] = std::make_shared<four_minimax_player>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }

    }

    return players;

}

std::optional<bgf::Move<char>> four_console_ui::get_human_move(const bgf::Player<char>& player) {

    int column = 0;

    std::cout
        << player.get_name()
        << " (" << player.get_symbol() << ")"
        << ", enter a column (0-6): ";

    if (!(std::cin >> column)) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        return std::nullopt;

    }

    const bgf::Board<char>* board = player.get_board_ptr();

    if (!board || column < 0 || column >= board->get_columns()) return std::nullopt;

    // Find the lowest free cell of the chosen column.
    for (int row = board->get_rows() - 1; row >= 0; --row) {
        if (board->get_cell(row, column) == ' ') {
            return bgf::Move<char>(row, column, player.get_symbol());
        }
    }

    return std::nullopt;   // the column is full

}
