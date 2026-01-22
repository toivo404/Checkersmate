#pragma once
#include "PokerState.h"
#include "..\Core\Rng.h"
#include "..\Core\StaticVector.h"
#include <string>
#include <sstream>

// Minimal poker move: 0=fold, 1=call
struct PokerMove {
    int action = 0; // 0=fold, 1=call
};

struct PokerRules {
    using State = PokerState;
    using Move = PokerMove;
    using MoveBuffer = StaticVector<Move, 2>;
    
    int current_player(const State& s) const {
        return s.currentPlayer;
    }
    
    bool is_terminal(const State& s) const {
        return s.gameOver;
    }
    
    void generate_moves(const State& s, int player, MoveBuffer& out) const {
        out.clear();
        if (s.gameOver) return;
        out.push_back({0}); // fold
        out.push_back({1}); // call
    }
    
    void deal_initial_cards(State& s, Rng& rng) const {
        // Deal 2 hole cards to each player
        for (int p = 0; p < 2; ++p) {
            for (int c = 0; c < 2; ++c) {
                // Find a random card still in deck
                int remaining = 0;
                for (int i = 0; i < 52; ++i) {
                    if (s.inDeck[i]) remaining++;
                }
                int idx = rng.uniform(remaining);
                int card = -1;
                for (int i = 0; i < 52; ++i) {
                    if (s.inDeck[i]) {
                        if (idx == 0) {
                            card = i;
                            break;
                        }
                        idx--;
                    }
                }
                s.holeCards[p][c] = card;
                s.inDeck[card] = false;
            }
        }
    }
    
    void deal_community_cards(State& s, Rng& rng) const {
        // Deal all 5 community cards
        for (int c = 0; c < 5; ++c) {
            int remaining = 0;
            for (int i = 0; i < 52; ++i) {
                if (s.inDeck[i]) remaining++;
            }
            int idx = rng.uniform(remaining);
            int card = -1;
            for (int i = 0; i < 52; ++i) {
                if (s.inDeck[i]) {
                    if (idx == 0) {
                        card = i;
                        break;
                    }
                    idx--;
                }
            }
            s.communityCards[c] = card;
            s.inDeck[card] = false;
        }
    }
    
    // Simple hand evaluation (high card only for minimal version)
    int evaluate_hand(const State& s, int player) const {
        int best = 0;
        // Check hole cards
        if (s.holeCards[player][0] != 255) {
            int rank0 = s.holeCards[player][0] % 13;
            if (rank0 > best) best = rank0;
        }
        if (s.holeCards[player][1] != 255) {
            int rank1 = s.holeCards[player][1] % 13;
            if (rank1 > best) best = rank1;
        }
        // Check community cards
        for (int i = 0; i < 5; ++i) {
            if (s.communityCards[i] != 255) {
                int rank = s.communityCards[i] % 13;
                if (rank > best) best = rank;
            }
        }
        return best;
    }
    
    void apply_move(State& s, const Move& m, Rng& rng) const {
        if (s.gameOver) return;
        
        // Check if we need to deal initial cards
        if (s.holeCards[0][0] == 255) {
            deal_initial_cards(s, rng);
        }
        
        if (m.action == 0) { // fold
            s.playerFolded[s.currentPlayer] = true;
            s.gameOver = true;
        } else { // call
            // If both players called once, deal community and end
            if (s.currentPlayer == 1) {
                deal_community_cards(s, rng);
                s.gameOver = true;
            } else {
                s.currentPlayer = 1 - s.currentPlayer;
            }
        }
    }
    
    float reward(const State& s, int perspectivePlayer) const {
        if (!s.gameOver) return 0.0f;
        
        int opponent = 1 - perspectivePlayer;
        
        // If opponent folded, we win
        if (s.playerFolded[opponent]) return 1.0f;
        
        // If we folded, we lose
        if (s.playerFolded[perspectivePlayer]) return -1.0f;
        
        // Compare hands
        int myHand = evaluate_hand(s, perspectivePlayer);
        int oppHand = evaluate_hand(s, opponent);
        
        if (myHand > oppHand) return 1.0f;
        if (myHand < oppHand) return -1.0f;
        return 0.0f; // tie
    }
    
    float evaluate(const State& s, int perspectivePlayer) const {
        return 0.0f; // no heuristic for non-terminal
    }
    
    std::string card_to_string(uint8_t card) const {
        if (card == 255) return "??";
        const char* ranks = "23456789TJQKA";
        const char* suits = "cdhs"; // clubs, diamonds, hearts, spades
        int rank = card % 13;
        int suit = card / 13;
        std::string s;
        s += ranks[rank];
        s += suits[suit];
        return s;
    }
    
    std::string state_to_string(const State& s, int viewerPlayer) const {
        std::stringstream ss;
        ss << "=== Texas Hold'em ===\n";
        
        // Show viewer's hole cards
        ss << "Your hole cards: ";
        ss << card_to_string(s.holeCards[viewerPlayer][0]) << " ";
        ss << card_to_string(s.holeCards[viewerPlayer][1]) << "\n";
        
        // Show opponent's hole cards (hidden if not dealt or not game over)
        int opp = 1 - viewerPlayer;
        ss << "Opponent cards: ";
        if (s.gameOver && !s.playerFolded[opp] && !s.playerFolded[viewerPlayer]) {
            ss << card_to_string(s.holeCards[opp][0]) << " ";
            ss << card_to_string(s.holeCards[opp][1]) << "\n";
        } else {
            ss << "?? ??\n";
        }
        
        // Show community cards
        ss << "Community: ";
        for (int i = 0; i < 5; ++i) {
            ss << card_to_string(s.communityCards[i]) << " ";
        }
        ss << "\n";
        
        if (!s.gameOver) {
            ss << "Current: Player" << (s.currentPlayer + 1) << "\n";
        } else {
            ss << "Game Over\n";
        }
        
        return ss.str();
    }
    
    std::string describe_move(const State& s, const Move& m, int viewerPlayer) const {
        if (m.action == 0) return "Fold";
        return "Call";
    }
};
