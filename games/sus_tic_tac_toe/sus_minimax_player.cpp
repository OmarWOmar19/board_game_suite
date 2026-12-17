#include <algorithm>

#include "sus_minimax_player.h"

sus_minimax_player::sus_minimax_player(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'S' ? 'U' : 'S') {}

int sus_minimax_player::search(sus_board& b, char me, char opp, int alpha, int beta) const {

    const auto moves = b.get_valid_moves(me);

    // Board is full: the game is over, compare the points.
    if (moves.empty()) return b.get_score(me) - b.get_score(opp);

    int best = -1000;

    for (const auto& m : moves) {

        b.update_board(m);
        const int score = -search(b, opp, me, -beta, -alpha);
        b.undo_move(m);

        best  = std::max(best, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta) break;

    }

    return best;

}

std::optional<bgf::Move<char>> sus_minimax_player::choose_move() {

    if (!boardPtr) return std::nullopt;

    const sus_board* original = dynamic_cast<const sus_board*>(boardPtr);

    if (!original) return std::nullopt;

    // Work on a copy so the real board is never changed.
    sus_board b = *original;

    std::optional<bgf::Move<char>> best_move;

    int best = -1000;

    for (const auto& m : b.get_valid_moves(symbol)) {

        b.update_board(m);
        const int score = -search(b, opponent_symbol, symbol, -1000, 1000);
        b.undo_move(m);

        if (score > best) { best = score; best_move = m; }

    }

    return best_move;

}
