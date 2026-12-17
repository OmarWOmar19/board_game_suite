#ifndef SUS_MINIMAX_PLAYER
#define SUS_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "sus_board.h"

class sus_minimax_player : public bgf::Player<char> {

    public:
        sus_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        char opponent_symbol;

        // Searches the whole game (at most 9 moves). Returns the best final
        // score difference (my points - opponent points) for the player to move.
        int search(sus_board& b, char me, char opp, int alpha, int beta) const;

};

#endif
