#ifndef NUMERICAL_MINIMAX_PLAYER
#define NUMERICAL_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "numerical_board.h"

class numerical_minimax_player : public bgf::Player<char> {

    public:
        numerical_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        static const int MAX_DEPTH = 4;
        
        char opponent_symbol;
        int search(numerical_board& b, char me, char opp, int depth, int alpha, int beta) const;

    };

#endif