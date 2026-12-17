#include <iostream>
#include <limits>
#include <string>

#include "word_console_ui.h"
#include "word_board.h"
#include "word_minimax_player.h"

word_console_ui::word_console_ui() : bgf::ConsoleUI<char>(2) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> word_console_ui::setup_players() {

    display_message("\n=== Word Tic-Tac-Toe ===");
    display_message("Place one letter per turn. The first player to form a valid 3-letter word wins!");
    display_message("Words are read left to right and top to bottom.");

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    const char symbols[2] = {word_board::PLAYER1_SYMBOL, word_board::PLAYER2_SYMBOL};
    const char* labels[2] = {"Player 1", "Player 2"};

    for (int i = 0; i < 2; ++i) {

        const std::string name = prompt_player_name(labels[i]);
        const bgf::PlayerType type = prompt_player_type(labels[i]);

        if (type == bgf::PlayerType::RANDOM) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
        else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<word_minimax_player>(name, symbols[i]);
        }
        else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }

    }

    return players;

}

std::optional<bgf::Move<char>> word_console_ui::get_human_move(const bgf::Player<char>& player) {

    int row = 0;
    int column = 0;
    char letter = ' ';

    std::cout << player.get_name() << ", enter row, column and a letter, e.g. 1 2 A: ";

    if (!(std::cin >> row >> column >> letter)) {

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        return std::nullopt;

    }

    return bgf::Move<char>(row, column, letter);

}