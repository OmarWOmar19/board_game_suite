#ifndef XO5_MINIMAX_PLAYER
#define XO5_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "xo5_board.h"

class xo5_minimax_player : public bgf::Player<char> {

    public:
        xo5_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        // The full game is too big to search, so only a few moves ahead are checked.
        static const int MAX_DEPTH = 4;
        static const int TOTAL_MOVES = 24;

        char opponent_symbol;

        // Score = my sequences - opponent sequences.
        int evaluate(const xo5_board& b, char me, char opp) const;
        int search(const xo5_board& b, char me, char opp, int depth, int alpha, int beta) const;

};

#endif