#pragma once
#include <cstdint>
#include <array>

// Minimal Texas Hold'em state
// Card encoding: 0-51 (13 ranks * 4 suits), 255 = unknown/not dealt
struct PokerState {
    std::array<uint8_t, 2> holeCards[2];     // 2 players, 2 cards each
    std::array<uint8_t, 5> communityCards;   // flop(3) + turn(1) + river(1)
    std::array<bool, 52> inDeck;             // tracks which cards are still in deck
    int currentPlayer = 0;                   // 0 or 1
    bool playerFolded[2] = {false, false};
    bool gameOver = false;
    int pot = 0;
    int playerBets[2] = {0, 0};
    
    PokerState() {
        for (int i = 0; i < 2; ++i) {
            holeCards[i][0] = 255;
            holeCards[i][1] = 255;
        }
        for (int i = 0; i < 5; ++i) {
            communityCards[i] = 255;
        }
        for (int i = 0; i < 52; ++i) {
            inDeck[i] = true;
        }
    }
};
