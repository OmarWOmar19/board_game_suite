#ifndef INFINITY_MINIMAX_PLAYER
#define INFINITY_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "infinity_board.h"

class infinity_minimax_player : public bgf::Player<char> {

    public:
        infinity_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        // The game is infinite, so the search only looks a few moves ahead.
        static const int MAX_DEPTH = 6;

        char opponent_symbol;
        int search(const infinity_board& b, char me, char opp, int depth, int alpha, int beta) const;

};

#endif