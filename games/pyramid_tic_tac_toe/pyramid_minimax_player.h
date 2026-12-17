#ifndef PYRAMID_MINIMAX_PLAYER
#define PYRAMID_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "pyramid_board.h"

class pyramid_minimax_player : public bgf::Player<char> {

    public:
        pyramid_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        // Searches the whole game (at most 9 moves), so it plays perfectly.
        int search(pyramid_board& b, char me, char opp, int depth, int alpha, int beta) const;

        char opponent_symbol;

};

#endif
