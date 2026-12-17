#include <algorithm>

#include "xo5_minimax_player.h"

xo5_minimax_player::xo5_minimax_player(const std::string& name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
    opponent_symbol(symbol == 'X' ? 'O' : 'X') {}

int xo5_minimax_player::evaluate(const xo5_board& b, char me, char opp) const {
    return b.count_sequences(me) - b.count_sequences(opp);
}

int xo5_minimax_player::search(const xo5_board& b, char me, char opp, int depth, int alpha, int beta) const {

    if (depth == 0 || b.get_n_moves() >= TOTAL_MOVES) {
        return evaluate(b, me, opp);
    }

    int best = -1000;

    for (const auto& m : b.get_valid_moves(me)) {

        xo5_board next = b;
        next.update_board(m);

        const int score = -search(next, opp, me, depth - 1, -beta, -alpha);

        best  = std::max(best, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta) break;

    }

    return best;

}

std::optional<bgf::Move<char>> xo5_minimax_player::choose_move() {

    if (!boardPtr) return std::nullopt;

    const xo5_board* b = dynamic_cast<const xo5_board*>(boardPtr);

    if (!b) return std::nullopt;

    std::optional<bgf::Move<char>> best_move;

    int best = -1000;

    for (const auto& m : b->get_valid_moves(symbol)) {

        xo5_board next = *b;
        next.update_board(m);

        const int score = -search(next, opponent_symbol, symbol, MAX_DEPTH - 1, -1000, 1000);

        if (score > best) { best = score; best_move = m; }

    }

    return best_move;

}