#include <iostream>
#include <string>
#include "PokerState.h"
#include "PokerRules.h"
#include "..\Core\Rng.h"
#include "..\Core\Logging.h"
#include "..\Core\Replay.h"

void play_poker_game_and_log(const std::string& logPath, uint64_t seed) {
    PokerRules rules;
    PokerState state;
    Rng rng(seed);
    GameLog log;
    log.seed = seed;
    
    std::cout << "=== Playing Texas Hold'em (seed=" << seed << ") ===\n";
    while (!rules.is_terminal(state)) {
        int player = rules.current_player(state);
        PokerRules::MoveBuffer moves;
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
    
    std::cout << "\n=== GAME OVER ===\n";
    std::cout << rules.state_to_string(state, 0) << std::endl;
    std::cout << "Reward for Player1: " << rules.reward(state, 0) << std::endl;
    std::cout << "Reward for Player2: " << rules.reward(state, 1) << std::endl;
    
    if (log.write_to_file(logPath)) {
        std::cout << "Log saved to " << logPath << std::endl;
    } else {
        std::cout << "Failed to save log!" << std::endl;
    }
}

void replay_poker_from_log(const std::string& logPath) {
    PokerRules rules;
    PokerState initState;
    GameLog log;
    
    if (!log.read_from_file(logPath)) {
        std::cout << "Failed to read log from " << logPath << std::endl;
        return;
    }
    
    std::cout << "=== Replaying poker game from log (seed=" << log.seed << ") ===\n";
    PokerState finalState;
    if (!replay_game(rules, initState, log, finalState)) {
        std::cout << "Replay FAILED - mismatch detected!" << std::endl;
        return;
    }
    
    std::cout << "Final state:\n" << rules.state_to_string(finalState, 0) << std::endl;
    std::cout << "Replay SUCCESS - Reward for Player1: " << rules.reward(finalState, 0) << std::endl;
}

int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "replay") {
        std::string logPath = argc > 2 ? argv[2] : "poker_game.log";
        replay_poker_from_log(logPath);
    } else if (argc > 1 && std::string(argv[1]) == "play") {
        std::string logPath = argc > 2 ? argv[2] : "poker_game.log";
        uint64_t seed = argc > 3 ? std::stoull(argv[3]) : 12345;
        play_poker_game_and_log(logPath, seed);
    } else {
        std::cout << "Usage:\n";
        std::cout << "  poker.exe play [logfile] [seed] - Play and log game\n";
        std::cout << "  poker.exe replay [logfile]      - Replay logged game\n";
        std::cout << "\nDefault mode: human vs human (no log)\n\n";
        
        PokerRules rules;
        PokerState state;
        Rng rng(12345);
        while (!rules.is_terminal(state)) {
            int player = rules.current_player(state);
            PokerRules::MoveBuffer moves;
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
        
        std::cout << "\n=== GAME OVER ===\n";
        std::cout << rules.state_to_string(state, 0) << std::endl;
        std::cout << "Reward for Player1: " << rules.reward(state, 0) << std::endl;
        std::cout << "Reward for Player2: " << rules.reward(state, 1) << std::endl;
    }
    return 0;
}
