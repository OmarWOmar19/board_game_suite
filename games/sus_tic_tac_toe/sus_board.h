#ifndef SUS_BOARD
#define SUS_BOARD

#include <vector>

#include "BoardGame_Framework.h"

// Player 1 always places 'S', Player 2 always places 'U'.
// A player scores a point for every S-U-S line they create with their move.
class sus_board : public bgf::Board<char> {

    public:
        sus_board();

        bool update_board(const bgf::Move<char>& move) override;
        bool is_win(const bgf::Player<char>& player) const override;
        bool is_lose(const bgf::Player<char>& player) const override;
        bool is_draw(const bgf::Player<char>& player) const override;
        std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
        bool undo_move(const bgf::Move<char>& move) override;

        // Points scored so far by the player using this letter ('S' or 'U').
        int get_score(char symbol) const;

    private:
        int s_score;
        int u_score;

        // Number of S-U-S lines currently on the board.
        int count_sus() const;
        void add_score(char symbol, int points);

};

#endif
