#include <iostream>
#include <limits>

#include "infinity_console_ui.h"
#include "infinity_minimax_player.h"

infinity_console_ui::infinity_console_ui() : bgf::ConsoleUI<char>(2) {}

bgf::PlayerType infinity_console_ui::prompt_infinity_player_type(const std::string& label) {

    int choice = 0;

    while (true) {

        std::cout
            << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random computer\n"
            << "3. Smart AI\n"
            << "> ";

        if (std::cin >> choice && choice >= 1 && choice <= 3) {
            break;
        }

        std::cout << "Invalid choice. Enter 1, 2 or 3.\n";

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    }

    if (choice == 2) return bgf::PlayerType::RANDOM;
    if (choice == 3) return bgf::PlayerType::AI;

    return bgf::PlayerType::HUMAN;

}

std::array<std::shared_ptr<bgf::Player<char>>, 2> infinity_console_ui::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    const char symbols[2] = {'X', 'O'};
    const char* labels[2] = {"Player 1", "Player 2"};

    display_message("\n=== Infinity Tic-Tac-Toe ===");
    display_message("After 6 moves, the oldest mark vanishes on every turn.");
    display_message("Each player has 3 marks on the board at most. Align 3 to win!");

    for (int i = 0; i < 2; ++i) {

        const std::string name = prompt_player_name(labels[i]);
        const bgf::PlayerType type = prompt_infinity_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<infinity_minimax_player>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }

    }

    return players;

}

std::optional<bgf::Move<char>> infinity_console_ui::get_human_move(const bgf::Player<char>& player) {

    int row = 0;
    int column = 0;

    std::cout
        << player.get_name()
        << " (" << player.get_symbol() << ")"
        << ", enter row and column (0-2), e.g. 1 2: ";

    if (!(std::cin >> row >> column)) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        return std::nullopt;

    }

    return bgf::Move<char>(row, column, player.get_symbol());

}