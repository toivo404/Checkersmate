#include "TTTState.h"
#include "TTTRules.h"
#include "..\Core\Rng.h"
#include <cassert>

void test_winner_lines() {
    TTTRules rules;
    TTTState s;
    // X wins on top row
    s.board = {1,1,1,0,0,0,0,0,0};
    assert(rules.is_terminal(s));
    assert(rules.reward(s,1) == 1.0f);
    assert(rules.reward(s,2) == -1.0f);
}

void test_generate_moves_count() {
    TTTRules rules;
    TTTState s;
    s.board = {1,2,0,0,1,0,2,0,0};
    TTTRules::MoveBuffer moves;
    rules.generate_moves(s,1,moves);
    assert(moves.size == 5);
}

void test_apply_move_toggles() {
    TTTRules rules;
    TTTState s;
    s.current_player = 1;
    TTTRules::Move m{4};
    Rng rng(1);
    rules.apply_move(s,m,rng);
    assert(s.board[4] == 1);
    assert(s.current_player == 2);
}

int main() {
    test_winner_lines();
    test_generate_moves_count();
    test_apply_move_toggles();
    return 0;
}
