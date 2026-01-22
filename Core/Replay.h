#pragma once
#include "Logging.h"
#include "Rng.h"

template<typename Rules, typename State>
bool replay_game(const Rules& rules, State initState, const GameLog& log, State& outFinalState) {
    State s = initState;
    Rng rng(log.seed);
    using MoveBuffer = typename Rules::MoveBuffer;
    for (size_t i = 0; i < log.entries.size(); ++i) {
        const auto& e = log.entries[i];
        int expectedPlayer = rules.current_player(s);
        if (e.player != expectedPlayer) return false;
        MoveBuffer moves;
        rules.generate_moves(s, expectedPlayer, moves);
        if ((uint16_t)moves.size != e.legalMoveCount) return false;
        if (e.moveIndex >= moves.size) return false;
        rules.apply_move(s, moves[e.moveIndex], rng);
    }
    outFinalState = s;
    return true;
}
