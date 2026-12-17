#include <algorithm>
#include "numerical_minimax_player.h"

numerical_minimax_player::numerical_minimax_player(const std::string& name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
opponent_symbol(symbol == numerical_board::ODD_SYMBOL ? numerical_board::EVEN_SYMBOL : numerical_board::ODD_SYMBOL) {}

int numerical_minimax_player::search(numerical_board& b, char me, char opp, int depth, int alpha, int beta) const {
    
    if (depth == 0) return 0;
    
    auto moves = b.get_valid_moves(me);
    
    if (moves.empty()) return 0;  // board full -> draw

    int best = -1000;
    
    for (const auto& m : moves) {
        
        b.update_board(m);
        const int score = b.line_sums_to_15() ? 100 + depth : -search(b, opp, me, depth - 1, -beta, -alpha);
        b.undo_move(m);
        
        best  = std::max(best, score);
        alpha = std::max(alpha, score);
        
        if (alpha >= beta) break;
    
    }

    return best;

}

std::optional<bgf::Move<char>> numerical_minimax_player::choose_move() {
    
    if (!boardPtr) return std::nullopt;
    
    auto copy = boardPtr->clone();
    auto* b = dynamic_cast<numerical_board*>(copy.get());
    
    if (!b) return std::nullopt;

    std::optional<bgf::Move<char>> best_move;
    
    int best = -1000;
    
    for (const auto& m : b->get_valid_moves(symbol)) {
        b->update_board(m);
        const int score = b->line_sums_to_15() ? 100 + MAX_DEPTH
            : -search(*b, opponent_symbol, symbol, MAX_DEPTH - 1, -1000, 1000);
        
        b->undo_move(m);
        
        if (score > best) { best = score; best_move = m; }
    
    }
    
    return best_move;

}