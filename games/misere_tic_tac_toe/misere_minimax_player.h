#ifndef MISERE_MINIMAX_PLAYER
#define MISERE_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "misere_board.h"

class misere_minimax_player : public bgf::Player<char> {

    public:
        misere_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        char opponent_symbol;

        // Searches the whole game (at most 9 moves), so it never makes a mistake.
        int search(misere_board& b, char me, char opp, int depth, int alpha, int beta) const;

};

#endif
