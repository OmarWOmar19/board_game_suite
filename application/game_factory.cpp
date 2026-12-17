#include "game_factory.h"
#include "../games/xo/xo_session.h"
#include "../games/numerical_tic_tac_toe/numerical_session.h"
#include "../games/memory_tic_tac_toe/memory_session.h"
#include "../games/infinity_tic_tac_toe/infinity_session.h"
#include "../games/xo5_tic_tac_toe/xo5_session.h"
#include "../games/word_tic_tac_toe/word_session.h"
#include "../games/misere_tic_tac_toe/misere_session.h"
#include "../games/diamond_tic_tac_toe/diamond_session.h"
#include "../games/xo4_tic_tac_toe/xo4_session.h"
#include "../games/pyramid_tic_tac_toe/pyramid_session.h"
#include "../games/sus_tic_tac_toe/sus_session.h"
#include "../games/four_in_a_row/four_session.h"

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

        case game_type::XO_5X5:
            return std::make_unique<xo5_session>();

        case game_type::WORD:
            return std::make_unique<word_session>();

        case game_type::MISERE:
            return std::make_unique<misere_session>();

        case game_type::DIAMOND:
            return std::make_unique<diamond_session>();

        case game_type::XO_4X4:
            return std::make_unique<xo4_session>();

        case game_type::PYRAMID:
            return std::make_unique<pyramid_session>();

        case game_type::SUS:
            return std::make_unique<sus_session>();

        case game_type::FOUR_IN_ROW:
            return std::make_unique<four_session>();

        case game_type::EXIT:
        default:
            return nullptr;

    }

}