#include "xo_console_ui.h"

xo_console_ui::xo_console_ui()
    : bgf::ConsoleUI<char>(2)
{
}

bgf::PlayerType xo_console_ui::prompt_xo_player_type(
    const std::string& label
)
{
    int choice = 0;

    while (true)
    {
        std::cout
            << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random computer\n"
            << "> ";

        if (std::cin >> choice &&
            (choice == 1 || choice == 2))
        {
            break;
        }

        std::cout << "Invalid choice. Enter 1 or 2.\n";

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
    }

    return choice == 1
        ? bgf::PlayerType::HUMAN
        : bgf::PlayerType::RANDOM;
}

std::array<
    std::shared_ptr<bgf::Player<char>>,
    2
>
xo_console_ui::setup_players()
{
    std::array<
        std::shared_ptr<bgf::Player<char>>,
        2
    > players;

    std::cout << "\n=== XO Player Setup ===\n";

    const std::string first_name =
        prompt_player_name("Player 1");

    const bgf::PlayerType first_type =
        prompt_xo_player_type("Player 1");

    if (first_type == bgf::PlayerType::RANDOM)
    {
        players[0] =
            std::make_shared<bgf::RandomPlayer<char>>(
                first_name,
                'X'
            );
    }
    else
    {
        players[0] =
            std::make_shared<bgf::Player<char>>(
                first_name,
                'X',
                bgf::PlayerType::HUMAN
            );
    }

    const std::string second_name =
        prompt_player_name("Player 2");

    const bgf::PlayerType second_type =
        prompt_xo_player_type("Player 2");

    if (second_type == bgf::PlayerType::RANDOM)
    {
        players[1] =
            std::make_shared<bgf::RandomPlayer<char>>(
                second_name,
                'O'
            );
    }
    else
    {
        players[1] =
            std::make_shared<bgf::Player<char>>(
                second_name,
                'O',
                bgf::PlayerType::HUMAN
            );
    }

    return players;
}

std::optional<bgf::Move<char>>
xo_console_ui::get_human_move(
    const bgf::Player<char>& player
)
{
    int row = 0;
    int column = 0;

    std::cout
        << player.get_name()
        << " (" << player.get_symbol() << ")"
        << ", enter row and column (0-2), e.g. 1 2: ";

    if (!(std::cin >> row >> column))
    {
        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(
        row,
        column,
        player.get_symbol()
    );
}