#ifndef WORD_MINIMAX_PLAYER
#define WORD_MINIMAX_PLAYER

#include <optional>
#include <string>

#include "BoardGame_Framework.h"
#include "word_board.h"

class word_minimax_player : public bgf::Player<char> {

    public:
        word_minimax_player(const std::string& name, char symbol);
        std::optional<bgf::Move<char>> choose_move() override;

    private:
        static const int MAX_DEPTH = 2;

        int search(word_board& b, int depth, int alpha, int beta) const;

};

#endif