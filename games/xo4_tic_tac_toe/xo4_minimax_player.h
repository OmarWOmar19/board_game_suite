#ifndef XO4_MINIMAX_PLAYER
#define XO4_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "xo4_board.h"

class xo4_minimax_player : public bgf::Player<char> {

    public:
        xo4_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        // The game can go on forever, so only a few moves ahead are checked.
        static const int MAX_DEPTH = 6;

        char opponent_symbol;
        int search(xo4_board& b, char me, char opp, int depth, int alpha, int beta) const;

};

#endif
