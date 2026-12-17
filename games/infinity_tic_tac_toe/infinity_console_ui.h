#ifndef INFINITY_CONSOLE_UI
#define INFINITY_CONSOLE_UI

#include <array>
#include <memory>
#include <optional>
#include <string>

#include "BoardGame_Framework.h"

class infinity_console_ui : public bgf::ConsoleUI<char> {

    private:
        bgf::PlayerType prompt_infinity_player_type(const std::string& label);

    public:
        infinity_console_ui();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

};

#endif