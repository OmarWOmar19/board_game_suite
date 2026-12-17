#ifndef MEMORY_CONSOLE_UI
#define MEMORY_CONSOLE_UI

#include "../../framework/BoardGame_Framework.h"

class memory_console_ui : public bgf::ConsoleUI<char> {
    
    private:
        bgf::PlayerType prompt_memory_player_type(const std::string& label);

    public:
        memory_console_ui();

        std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;

};

#endif