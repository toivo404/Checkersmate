#pragma once
#include "Rng.h"
#include "Simulator.h"
#include <limits>

template<typename Rules, typename State>
struct FlatMC {
    using Move = typename Rules::Move;
    static Move pick_best_move_flat_mc(const Rules& rules, const State& rootState, int perspective, int rolloutsPerMove, int maxPlies, Rng& rng) {
        using MoveBuffer = typename Rules::MoveBuffer;
        MoveBuffer moves;
        rules.generate_moves(rootState, perspective, moves);
        if (moves.size == 0) return Move{-1};
        Rng rng_local = rng;
        int bestIndex = 0;
        double bestAvg = -std::numeric_limits<double>::infinity();
        for (size_t i = 0; i < moves.size; ++i) {
            double total = 0.0;
            for (int r = 0; r < rolloutsPerMove; ++r) {
                State s = rootState;
                rules.apply_move(s, moves[i], rng_local);
                float res = Simulator::rollout(rules, s, perspective, rng_local, maxPlies);
                total += res;
            }
            double avg = total / (double)rolloutsPerMove;
            if (avg > bestAvg) {
                bestAvg = avg;
                bestIndex = (int)i;
            }
        }
        rng = rng_local;
        return moves[bestIndex];
    }
};
