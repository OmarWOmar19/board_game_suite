#include "game_application.h"
#include "game_type.h"
#include "game_factory.h"

#include "../utility/int_handling.h"

void game_application::display_main_menu() {

    std::cout << "========================================================\n";
    std::cout << "\t\t\tBOARD GAME SUITE\n";
    std::cout << "========================================================\n";
    std::cout << " 1. XO" << std::endl;
    std::cout << " 2. Numerical Tic-Tac-Toe" << std::endl;
    std::cout << " 3. Memory Tic-Tac-Toe" << std::endl;
    std::cout << " 4. Infinity Tic-Tac-Toe" << std::endl;
    std::cout << " 5. 5x5 Tic-Tac-Toe" << std::endl;
    std::cout << " 6. Word Tic-Tac-Toe" << std::endl;
    std::cout << " 7. Misere Tic-Tac-Toe" << std::endl;
    std::cout << " 8. Diamond Tic-Tac-Toe" << std::endl;
    std::cout << " 9. 4x4 Tic-Tac-Toe" << std::endl;
    std::cout << " 10. Pyramid Tic-Tac-Toe" << std::endl;
    std::cout << " 11. SUS" << std::endl;
    std::cout << " 12. Four-in-a-row" << std::endl;
    std::cout << "========================================================\n";

}

game_type game_application::get_user_choice() {

    int choice = read_choice("Enter a choice: ", "Invalid Option!", 1, 12);
    return static_cast<game_type>(choice);

}

bool game_application::start_game(game_type type) {

    current_session = game_factory::create_session(type);

    if (current_session == nullptr) {
        return false;
    }

    if (!current_session->setup()) {
        return false;
    }

    return current_session->run();

}

void game_application::run() {

    game_type choice;

    do {

        std::system("cls");     // Reset the screen
        display_main_menu();

        choice = get_user_choice();

        std::system("cls");
        start_game(choice);
        std::system("pause");

    } while (choice != game_type::EXIT);

}