#include "TTTState.h"
#include "TTTRules.h"
#include "..\Core\FlatMC.h"
#include "..\Core\Rng.h"
#include <cassert>

void test_immediate_win() {
    TTTRules rules;
    TTTState s;
    s.board = {1,1,0,0,0,0,0,0,0};
    s.current_player = 1;
    Rng rng(12345);
    auto m = FlatMC<TTTRules, TTTState>::pick_best_move_flat_mc(rules, s, 1, 200, 10, rng);
    assert(m.pos == 2);
}

void test_block_immediate_loss() {
    TTTRules rules;
    TTTState s;
    s.board = {2,2,0,0,0,0,0,0,0};
    s.current_player = 1;
    Rng rng(12345);
    auto m = FlatMC<TTTRules, TTTState>::pick_best_move_flat_mc(rules, s, 1, 200, 10, rng);
    assert(m.pos == 2);
}

int main() {
    test_immediate_win();
    test_block_immediate_loss();
    return 0;
}
