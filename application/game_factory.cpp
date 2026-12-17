#include "game_factory.h"
#include "../games/xo/xo_session.h"
#include "../games/numerical_tic_tac_toe/numerical_session.h"
#include "../games/memory_tic_tac_toe/memory_session.h"
#include "../games/infinity_tic_tac_toe/infinity_session.h"

std::unique_ptr<game_session> game_factory::create_session(game_type type) {

    switch (type) {

        case game_type::XO:
            return std::make_unique<xo_game_session>();

        case game_type::NUMERICAL:
            return std::make_unique<numerical_session>();

        case game_type::MEMORY:
            return std::make_unique<memory_session>();

        case game_type::INFINITY_XO:
            return std::make_unique<infinity_session>();

        case game_type::EXIT:
        default:
            return nullptr;

    }

}