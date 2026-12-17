#ifndef NUMERICAL_CONSOLE_UI
#define NUMERICAL_CONSOLE_UI

#include <array>
#include <memory>
#include <optional>

#include "BoardGame_Framework.h"

class numerical_console_ui : public bgf::ConsoleUI<char> {

    public:
        numerical_console_ui();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

};

#endif