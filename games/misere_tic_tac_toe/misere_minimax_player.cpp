#include <algorithm>

#include "misere_minimax_player.h"

misere_minimax_player::misere_minimax_player(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'X' ? 'O' : 'X') {}

int misere_minimax_player::search(misere_board& b, char me, char opp, int depth, int alpha, int beta) const {

    const auto moves = b.get_valid_moves(me);

    if (moves.empty()) return 0;   // board full -> draw

    int best = -1000;

    for (const auto& m : moves) {

        b.update_board(m);

        // Completing my own line is a loss. An earlier loss (bigger depth) is worse.
        const int score = b.has_line(me) ? -(10 + depth) : -search(b, opp, me, depth - 1, -beta, -alpha);

        b.undo_move(m);

        best  = std::max(best, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta) break;

    }

    return best;

}

std::optional<bgf::Move<char>> misere_minimax_player::choose_move() {

    if (!boardPtr) return std::nullopt;

    const misere_board* original = dynamic_cast<const misere_board*>(boardPtr);

    if (!original) return std::nullopt;

    // Work on a copy so the real board is never changed.
    misere_board b = *original;

    std::optional<bgf::Move<char>> best_move;

    int best = -1000;

    for (const auto& m : b.get_valid_moves(symbol)) {

        b.update_board(m);

        const int score = b.has_line(symbol) ? -19 : -search(b, opponent_symbol, symbol, 8, -1000, 1000);

        b.undo_move(m);

        if (score > best) { best = score; best_move = m; }

    }

    return best_move;

}
