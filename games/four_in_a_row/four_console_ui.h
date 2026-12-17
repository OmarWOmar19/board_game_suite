#ifndef FOUR_CONSOLE_UI
#define FOUR_CONSOLE_UI

#include <array>
#include <memory>
#include <optional>

#include "BoardGame_Framework.h"

class four_console_ui : public bgf::ConsoleUI<char> {

    public:
        four_console_ui();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

};

#endif
