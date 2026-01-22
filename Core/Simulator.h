#pragma once
#include "Rng.h"

// Minimal simulator stubs
struct Simulator {
    template<typename Rules, typename State>
    static float rollout(const Rules& rules, State stateCopy, int perspective, Rng& rng, int maxPlies = 100) {
        // naive: play random moves until terminal or maxPlies
        for (int ply = 0; ply < maxPlies; ++ply) {
            if (rules.is_terminal(stateCopy)) break;
            int player = rules.current_player(stateCopy);
            using MoveBuffer = typename Rules::MoveBuffer;
            MoveBuffer moves;
            rules.generate_moves(stateCopy, player, moves);
            if (moves.size == 0) break;
            // pick random
            int idx = rng.uniform((int)moves.size);
            rules.apply_move(stateCopy, moves[idx], rng);
        }
        return rules.reward(stateCopy, perspective);
    }
};
