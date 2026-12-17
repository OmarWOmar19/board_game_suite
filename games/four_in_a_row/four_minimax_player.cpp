#include <algorithm>

#include "four_minimax_player.h"

four_minimax_player::four_minimax_player(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'X' ? 'O' : 'X') {}

int four_minimax_player::evaluate(const four_board& b, char me, char opp) const {

    const int threes = b.count_open_windows(me, 3) - b.count_open_windows(opp, 3);
    const int twos   = b.count_open_windows(me, 2) - b.count_open_windows(opp, 2);

    return 5 * threes + twos;

}

int four_minimax_player::search(four_board& b, char me, char opp, int depth, int alpha, int beta) const {

    const auto moves = b.get_valid_moves(me);

    if (moves.empty()) return 0;   // board full -> draw

    if (depth == 0) return evaluate(b, me, opp);

    int best = -100000;

    for (const auto& m : moves) {

        b.update_board(m);

        // Winning sooner (bigger depth left) is better.
        const int score = b.has_line(me) ? 1000 + depth : -search(b, opp, me, depth - 1, -beta, -alpha);

        b.undo_move(m);

        best  = std::max(best, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta) break;

    }

    return best;

}

std::optional<bgf::Move<char>> four_minimax_player::choose_move() {

    if (!boardPtr) return std::nullopt;

    const four_board* original = dynamic_cast<const four_board*>(boardPtr);

    if (!original) return std::nullopt;

    // Work on a copy so the real board is never changed.
    four_board b = *original;

    std::optional<bgf::Move<char>> best_move;

    int best = -100000;

    for (const auto& m : b.get_valid_moves(symbol)) {

        b.update_board(m);

        const int score = b.has_line(symbol) ? 1000 + MAX_DEPTH
            : -search(b, opponent_symbol, symbol, MAX_DEPTH - 1, -100000, 100000);

        b.undo_move(m);

        if (score > best) { best = score; best_move = m; }

    }

    return best_move;

}
