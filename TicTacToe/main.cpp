#include <iostream>
#include <string>
#include "TTTState.h"
#include "TTTRules.h"
#include "..\Core\Rng.h"
#include "..\Core\Logging.h"
#include "..\Core\Replay.h"
#include "..\Core\FlatMC.h"

void play_game_and_log(const std::string& logPath, uint64_t seed) {
    TTTRules rules;
    TTTState state;
    Rng rng(seed);
    GameLog log;
    log.seed = seed;
    
    std::cout << "=== Playing new game (seed=" << seed << ") ===\n";
    while (!rules.is_terminal(state)) {
        int player = rules.current_player(state);
        TTTRules::MoveBuffer moves;
        rules.generate_moves(state, player, moves);
        std::cout << rules.state_to_string(state, player) << std::endl;
        for (size_t i = 0; i < moves.size; ++i) {
            std::cout << "[" << i << "] " << rules.describe_move(state, moves[i], player) << std::endl;
        }
        int idx = -1;
        std::cout << "Select move index: ";
        std::cin >> idx;
        if (!std::cin) break;
        if (idx < 0 || idx >= (int)moves.size) { std::cout << "Invalid" << std::endl; continue; }
        log.append(player, idx, moves.size);
        rules.apply_move(state, moves[idx], rng);
    }
    std::cout << "Game over. Reward for player1: " << rules.reward(state,1) << std::endl;
    if (log.write_to_file(logPath)) {
        std::cout << "Log saved to " << logPath << std::endl;
    } else {
        std::cout << "Failed to save log!" << std::endl;
    }
}

void replay_from_log(const std::string& logPath) {
    TTTRules rules;
    TTTState initState;
    GameLog log;
    
    if (!log.read_from_file(logPath)) {
        std::cout << "Failed to read log from " << logPath << std::endl;
        return;
    }
    
    std::cout << "=== Replaying game from log (seed=" << log.seed << ") ===\n";
    TTTState finalState;
    if (!replay_game(rules, initState, log, finalState)) {
        std::cout << "Replay FAILED - mismatch detected!" << std::endl;
        return;
    }
    
    std::cout << "Final state:\n" << rules.state_to_string(finalState, 1) << std::endl;
    std::cout << "Replay SUCCESS - Reward for player1: " << rules.reward(finalState, 1) << std::endl;
}

void play_vs_ai(int humanPlayerIndex, int aiRollouts, uint64_t seed) {
    TTTRules rules;
    TTTState state;
    Rng rng(seed);
    // TTTState uses 1-based indexing (1=X, 2=O)
    // humanPlayerIndex is 0 or 1 (0=first/X, 1=second/O)
    int humanPlayerNum = humanPlayerIndex + 1; // convert to 1 or 2
    int aiPlayerNum = 3 - humanPlayerNum; // the other player (1->2, 2->1)
    
    std::cout << "=== Tic-Tac-Toe: Human vs AI ===\n";
    std::cout << "You are Player " << humanPlayerNum << " (" << (humanPlayerNum == 1 ? "X" : "O") << ")\n";
    std::cout << "AI is Player " << aiPlayerNum << " (" << (aiPlayerNum == 1 ? "X" : "O") << ")\n";
    std::cout << "AI uses " << aiRollouts << " rollouts per move\n\n";
    
    while (!rules.is_terminal(state)) {
        int player = rules.current_player(state);
        TTTRules::MoveBuffer moves;
        rules.generate_moves(state, player, moves);
        
        std::cout << rules.state_to_string(state, player) << std::endl;
        
        if (player == humanPlayerNum) {
            // Human turn
            for (size_t i = 0; i < moves.size; ++i) {
                std::cout << "[" << i << "] " << rules.describe_move(state, moves[i], player) << std::endl;
            }
            int idx = -1;
            std::cout << "Your move: ";
            std::cin >> idx;
            if (!std::cin) break;
            if (idx < 0 || idx >= (int)moves.size) { 
                std::cout << "Invalid move!" << std::endl; 
                continue; 
            }
            rules.apply_move(state, moves[idx], rng);
        } else {
            // AI turn
            std::cout << "AI is thinking...\n";
            auto aiMove = FlatMC<TTTRules, TTTState>::pick_best_move_flat_mc(
                rules, state, aiPlayerNum, aiRollouts, 10, rng
            );
            std::cout << "AI plays: " << rules.describe_move(state, aiMove, player) << "\n\n";
            rules.apply_move(state, aiMove, rng);
        }
    }
    
    std::cout << "\n=== GAME OVER ===\n";
    std::cout << rules.state_to_string(state, humanPlayerNum) << std::endl;
    float result = rules.reward(state, humanPlayerNum);
    if (result > 0.5f) {
        std::cout << "🎉 YOU WIN! 🎉\n";
    } else if (result < -0.5f) {
        std::cout << "😔 AI WINS! Better luck next time.\n";
    } else {
        std::cout << "🤝 DRAW! Well played.\n";
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "replay") {
        std::string logPath = argc > 2 ? argv[2] : "ttt_game.log";
        replay_from_log(logPath);
    } else if (argc > 1 && std::string(argv[1]) == "play") {
        std::string logPath = argc > 2 ? argv[2] : "ttt_game.log";
        uint64_t seed = argc > 3 ? std::stoull(argv[3]) : 1234;
        play_game_and_log(logPath, seed);
    } else if (argc > 1 && std::string(argv[1]) == "ai") {
        // Human vs AI mode
        int humanPlayer = 0; // default: human is Player 1 (X), goes first
        int aiRollouts = 200; // default AI strength
        uint64_t seed = 1234;
        
        // Parse arguments more flexibly
        if (argc > 2) {
            std::string arg2 = argv[2];
            if (arg2 == "second" || arg2 == "2") {
                humanPlayer = 1; // human is Player 2 (O), AI goes first
            } else if (arg2 == "first" || arg2 == "1") {
                humanPlayer = 0; // human is Player 1 (X), goes first
            } else {
                // Assume it's a number for AI strength
                aiRollouts = std::atoi(argv[2]);
            }
        }
        if (argc > 3) {
            aiRollouts = std::atoi(argv[3]);
        }
        if (argc > 4) {
            seed = std::stoull(argv[4]);
        }
        
        play_vs_ai(humanPlayer, aiRollouts, seed);
    } else {
        std::cout << "=== Tic-Tac-Toe ===\n\n";
        std::cout << "Usage:\n";
        std::cout << "  ttt.exe                          - Human vs Human\n";
        std::cout << "  ttt.exe ai [order] [strength]    - Human vs AI\n";
        std::cout << "      order: first (you play X, default) or second (AI plays X)\n";
        std::cout << "      strength: AI rollouts per move (default: 200)\n";
        std::cout << "  ttt.exe play [logfile] [seed]    - Play and log game\n";
        std::cout << "  ttt.exe replay [logfile]         - Replay logged game\n\n";
        std::cout << "Examples:\n";
        std::cout << "  ttt.exe ai                 - You play as X (first), AI uses 200 rollouts\n";
        std::cout << "  ttt.exe ai second          - AI plays as X (first), you play as O\n";
        std::cout << "  ttt.exe ai first 500       - You go first, AI uses 500 rollouts (very hard)\n";
        std::cout << "  ttt.exe ai first 50        - You go first, AI uses 50 rollouts (easy)\n";
        std::cout << "  ttt.exe ai 100             - You go first, AI uses 100 rollouts\n\n";
        
        std::cout << "Starting Human vs Human mode...\n\n";
        
        TTTRules rules;
        TTTState state;
        Rng rng(1234);
        while (!rules.is_terminal(state)) {
            int player = rules.current_player(state);
            TTTRules::MoveBuffer moves;
            rules.generate_moves(state, player, moves);
            std::cout << rules.state_to_string(state, player) << std::endl;
            for (size_t i = 0; i < moves.size; ++i) {
                std::cout << "[" << i << "] " << rules.describe_move(state, moves[i], player) << std::endl;
            }
            int idx = -1;
            std::cout << "Select move index: ";
            std::cin >> idx;
            if (!std::cin) break;
            if (idx < 0 || idx >= (int)moves.size) { std::cout << "Invalid" << std::endl; continue; }
            rules.apply_move(state, moves[idx], rng);
        }
        std::cout << "Game over. Reward for player1: " << rules.reward(state,1) << std::endl;
    }
    return 0;
}
