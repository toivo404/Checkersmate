#include <iostream>
#include <iomanip>
#include "PokerState.h"
#include "PokerRules.h"
#include "..\Core\Rng.h"
#include "..\Core\FlatMC.h"

// Random bot - just picks random legal move
struct MonkeyBot {
    PokerRules::Move pick_move(const PokerRules& rules, const PokerState& state, int player, Rng& rng) {
        PokerRules::MoveBuffer moves;
        rules.generate_moves(state, player, moves);
        if (moves.size == 0) return PokerRules::Move{0};
        int idx = rng.uniform((int)moves.size);
        return moves[idx];
    }
};

// FlatMC bot wrapper
struct FlatMCBot {
    int rolloutsPerMove;
    int maxPlies;
    
    FlatMCBot(int rollouts = 50, int plies = 20) : rolloutsPerMove(rollouts), maxPlies(plies) {}
    
    PokerRules::Move pick_move(const PokerRules& rules, const PokerState& state, int player, Rng& rng) {
        return FlatMC<PokerRules, PokerState>::pick_best_move_flat_mc(
            rules, state, player, rolloutsPerMove, maxPlies, rng
        );
    }
};

struct GameStats {
    int player1Wins = 0;
    int player2Wins = 0;
    int draws = 0;
    
    void record_result(float reward) {
        if (reward > 0.5f) player1Wins++;
        else if (reward < -0.5f) player2Wins++;
        else draws++;
    }
    
    void print(const std::string& p1Name, const std::string& p2Name, int totalGames) {
        std::cout << "\n=== RESULTS AFTER " << totalGames << " GAMES ===\n";
        std::cout << p1Name << " wins: " << player1Wins 
                  << " (" << std::fixed << std::setprecision(1) 
                  << (100.0 * player1Wins / totalGames) << "%)\n";
        std::cout << p2Name << " wins: " << player2Wins 
                  << " (" << (100.0 * player2Wins / totalGames) << "%)\n";
        std::cout << "Draws: " << draws 
                  << " (" << (100.0 * draws / totalGames) << "%)\n";
        std::cout << "\nWin rate difference: " 
                  << std::showpos << (100.0 * (player1Wins - player2Wins) / totalGames) 
                  << std::noshowpos << " percentage points\n";
    }
};

template<typename Bot1, typename Bot2>
float play_game(const PokerRules& rules, Bot1& bot1, Bot2& bot2, uint64_t seed) {
    PokerState state;
    Rng rng(seed);
    
    while (!rules.is_terminal(state)) {
        int player = rules.current_player(state);
        PokerRules::Move move;
        
        if (player == 0) {
            move = bot1.pick_move(rules, state, player, rng);
        } else {
            move = bot2.pick_move(rules, state, player, rng);
        }
        
        rules.apply_move(state, move, rng);
    }
    
    return rules.reward(state, 0); // from player 0's perspective
}

int main(int argc, char* argv[]) {
    int numGames = 1000;
    if (argc > 1) {
        numGames = std::atoi(argv[1]);
    }
    
    std::cout << "=== Texas Hold'em AI Battle ===\n";
    std::cout << "Player 1: FlatMC (50 rollouts per move)\n";
    std::cout << "Player 2: Monkey (random moves)\n";
    std::cout << "Playing " << numGames << " games...\n\n";
    
    PokerRules rules;
    FlatMCBot flatmc(50, 20);
    MonkeyBot monkey;
    GameStats stats;
    
    // Progress reporting every 100 games
    for (int i = 0; i < numGames; ++i) {
        float result = play_game(rules, flatmc, monkey, i * 12345);
        stats.record_result(result);
        
        if ((i + 1) % 100 == 0) {
            std::cout << "Games completed: " << (i + 1) << " / " << numGames 
                      << " (FlatMC: " << stats.player1Wins 
                      << " wins, Monkey: " << stats.player2Wins 
                      << " wins, Draws: " << stats.draws << ")\n";
        }
    }
    
    stats.print("FlatMC", "Monkey", numGames);
    
    // Verification
    std::cout << "\n=== VERIFICATION ===\n";
    if (stats.player1Wins > stats.player2Wins) {
        float advantage = (float)(stats.player1Wins - stats.player2Wins) / numGames;
        std::cout << "✓ FlatMC is better than random by " 
                  << std::fixed << std::setprecision(1) << (advantage * 100) << " percentage points\n";
        std::cout << "✓ Test PASSED!\n";
        return 0;
    } else {
        std::cout << "✗ FlatMC did not outperform random\n";
        std::cout << "✗ Test FAILED!\n";
        return 1;
    }
}
