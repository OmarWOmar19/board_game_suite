#ifndef DIAMOND_MINIMAX_PLAYER
#define DIAMOND_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "diamond_board.h"

class diamond_minimax_player : public bgf::Player<char> {

    public:
        diamond_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        static const int MAX_DEPTH = 6;

        char opponent_symbol;
        int search(diamond_board& b, char me, char opp, int depth, int alpha, int beta) const;

};

#endif