#ifndef FOUR_MINIMAX_PLAYER
#define FOUR_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "four_board.h"

class four_minimax_player : public bgf::Player<char> {

    public:
        four_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        // The whole game is too big to search, so only a few moves ahead are checked.
        static const int MAX_DEPTH = 6;

        char opponent_symbol;

        // Score of a position for 'me': open threes and twos, mine minus the opponent's.
        int evaluate(const four_board& b, char me, char opp) const;
        int search(four_board& b, char me, char opp, int depth, int alpha, int beta) const;

};

#endif
