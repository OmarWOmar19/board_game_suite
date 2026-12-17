#include <algorithm>

#include "xo4_minimax_player.h"

xo4_minimax_player::xo4_minimax_player(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'X' ? 'O' : 'X') {}

int xo4_minimax_player::search(xo4_board& b, char me, char opp, int depth, int alpha, int beta) const {

    if (depth == 0) return 0;

    const auto moves = b.get_valid_moves(me);

    if (moves.empty()) return 0;

    int best = -1000;

    for (const auto& m : moves) {

        b.update_board(m);

        // Winning sooner (bigger depth left) is better.
        const int score = b.has_line(me) ? 100 + depth : -search(b, opp, me, depth - 1, -beta, -alpha);

        b.undo_move(m);

        best  = std::max(best, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta) break;

    }

    return best;

}

std::optional<bgf::Move<char>> xo4_minimax_player::choose_move() {

    if (!boardPtr) return std::nullopt;

    const xo4_board* original = dynamic_cast<const xo4_board*>(boardPtr);

    if (!original) return std::nullopt;

    // Work on a copy so the real board is never changed.
    xo4_board b = *original;

    std::optional<bgf::Move<char>> best_move;

    int best = -1000;

    for (const auto& m : b.get_valid_moves(symbol)) {

        b.update_board(m);

        const int score = b.has_line(symbol) ? 100 + MAX_DEPTH
            : -search(b, opponent_symbol, symbol, MAX_DEPTH - 1, -1000, 1000);

        b.undo_move(m);

        if (score > best) { best = score; best_move = m; }

    }

    return best_move;

}
