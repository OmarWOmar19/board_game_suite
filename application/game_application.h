#ifndef GAME_APPLICATION
#define GAME_APPLICATION

#include <memory>

#include "BoardGame_Framework.h"
#include "game_session.h"
#include "game_type.h"

class game_application {

    private:
        std::unique_ptr<game_session> current_session;

    public:
        void run();

    private:
        void display_main_menu();

        game_type get_user_choice();
        bool start_game(game_type type);

};

#endif
