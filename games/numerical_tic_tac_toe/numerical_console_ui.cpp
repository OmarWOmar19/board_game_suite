#include <iostream>
#include <set>
#include <string>

#include "numerical_console_ui.h"
#include "numerical_board.h"
#include "numerical_minimax_player.h"

numerical_console_ui::numerical_console_ui() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> numerical_console_ui::setup_players() {

    display_message("=== Numerical Tic-Tac-Toe ===");
    display_message("Player 1 uses ODD numbers (1,3,5,7,9); Player 2 uses EVEN numbers (2,4,6,8).");
    display_message("Complete a line (row/column/diagonal) that sums to 15 to win.");

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    const char symbols[2] = {numerical_board::ODD_SYMBOL, numerical_board::EVEN_SYMBOL};
    const char* labels[2] = {"Player 1 (odd)", "Player 2 (even)"};

    for (int i = 0; i < 2; ++i) {

        const std::string name = prompt_player_name(labels[i]);
        const bgf::PlayerType type = prompt_player_type(labels[i]);

        switch (type) {

            case bgf::PlayerType::HUMAN:
                players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], type);
                break;

            case bgf::PlayerType::RANDOM:
                players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
                break;

            case bgf::PlayerType::AI:
                players[i] = std::make_shared<numerical_minimax_player>(name, symbols[i]);
                break;

            default:
                ;

        }
    }

    return players;

}

std::optional<bgf::Move<char>> numerical_console_ui::get_human_move(const bgf::Player<char>& player) {

    std::set<int> available;

    if (const auto* b = player.get_board_ptr()) {

        auto copy = b->clone();
        
        for (const auto& m : copy->get_valid_moves(player.get_symbol())) {
            available.insert(m.get_symbol() - '0');
        }
    
    }

    std::string avail = "Available numbers:";

    for (int n : available) avail += " " + std::to_string(n);
    
    display_message(player.get_name() + " - " + avail);

    while (true) {

        std::cout << "Enter row(0-2) col(0-2) number: ";
        
        int row, col, num;
        
        if (!(std::cin >> row >> col >> num)) {
            if (std::cin.eof()) return std::nullopt;
            std::cin.clear();
            std::cin.ignore(1024, '\n');
            display_message("Invalid input. Use three integers, e.g. \"1 1 5\".");
            continue;
        }
        
        if (row < 0 || row > 2 || col < 0 || col > 2) {
            display_message("Row and column must be 0-2.");
            continue;
        }
        
        if (!available.count(num)) {
            display_message("That number isn't available to you.");
            continue;
        }
        
        return bgf::Move<char>(row, col, static_cast<char>('0' + num));
    
    }

}