#include <algorithm>

#include "word_minimax_player.h"

word_minimax_player::word_minimax_player(const std::string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {}

int word_minimax_player::search(word_board& b, int depth, int alpha, int beta) const {

    if (depth == 0) return 0;

    const auto moves = b.get_valid_moves(symbol);

    if (moves.empty()) return 0;   // board full -> draw

    int best = -1000;

    for (const auto& m : moves) {

        b.update_board(m);

        // Whoever forms a word on their move wins.
        const int score = b.has_word() ? 100 + depth : -search(b, depth - 1, -beta, -alpha);

        b.undo_move(m);

        best  = std::max(best, score);
        alpha = std::max(alpha, score);

        if (alpha >= beta) break;

    }

    return best;

}

std::optional<bgf::Move<char>> word_minimax_player::choose_move() {

    if (!boardPtr) return std::nullopt;

    const word_board* original = dynamic_cast<const word_board*>(boardPtr);

    if (!original) return std::nullopt;

    // Work on a copy so the real board is never changed.
    word_board b = *original;

    std::optional<bgf::Move<char>> best_move;

    int best = -1000;

    for (const auto& m : b.get_valid_moves(symbol)) {

        b.update_board(m);

        const int score = b.has_word() ? 100 + MAX_DEPTH : -search(b, MAX_DEPTH - 1, -1000, 1000);

        b.undo_move(m);

        if (score > best) { best = score; best_move = m; }

    }

    return best_move;

}