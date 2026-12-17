#include <algorithm>

#include "infinity_minimax_player.h"

infinity_minimax_player::infinity_minimax_player(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'X' ? 'O' : 'X') {}

int infinity_minimax_player::search(const infinity_board& b, char me, char opp, int depth, int alpha, int beta) const {

    if (depth == 0) return 0;

    const auto moves = b.get_valid_moves(me);

    if (moves.empty()) return 0;

    int best = -1000;

    for (const auto& m : moves) {

        // Marks vanish, so it is easier to play on a copy than to undo a move.
        infinity_board next = b;
        next.update_board(m);

        const int score = next.has_line(me) ? 100 + depth : -search(next, opp, me, depth - 1, -beta, -alpha);

        best  = std::max(best, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta) break;

    }

    return best;

}

std::optional<bgf::Move<char>> infinity_minimax_player::choose_move() {

    if (!boardPtr) return std::nullopt;

    const infinity_board* b = dynamic_cast<const infinity_board*>(boardPtr);

    if (!b) return std::nullopt;

    std::optional<bgf::Move<char>> best_move;

    int best = -1000;

    for (const auto& m : b->get_valid_moves(symbol)) {

        infinity_board next = *b;
        next.update_board(m);

        const int score = next.has_line(symbol) ? 100 + MAX_DEPTH
            : -search(next, opponent_symbol, symbol, MAX_DEPTH - 1, -1000, 1000);

        if (score > best) { best = score; best_move = m; }

    }

    return best_move;

}