#pragma once
#include "TTTState.h"
#include "..\Core\StaticVector.h"
#include "..\Core\Rng.h"
#include <string>
#include <sstream>

struct TTTRules {
    struct Move {
        int pos; // 0-8
    };
    using MoveBuffer = StaticVector<Move, 9>;

    void generate_moves(const TTTState& s, int player, MoveBuffer& out) const {
        out.clear();
        for (int i = 0; i < 9; ++i) if (s.board[i] == 0) out.push_back(Move{i});
    }

    void apply_move(TTTState& s, const Move& m, Rng& rng) const {
        (void)rng;
        if (s.board[m.pos] != 0) return; // ignore
        s.board[m.pos] = s.current_player;
        s.current_player = 3 - s.current_player;
    }

    int current_player(const TTTState& s) const { return s.current_player; }

    bool is_terminal(const TTTState& s) const {
        // winning lines
        const int lines[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
        for (auto &l : lines) {
            if (s.board[l[0]] != 0 && s.board[l[0]] == s.board[l[1]] && s.board[l[1]] == s.board[l[2]]) return true;
        }
        // draw
        for (int i = 0; i < 9; ++i) if (s.board[i] == 0) return false;
        return true;
    }

    float reward(const TTTState& s, int perspectivePlayer) const {
        const int lines[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
        for (auto &l : lines) {
            if (s.board[l[0]] != 0 && s.board[l[0]] == s.board[l[1]] && s.board[l[1]] == s.board[l[2]]) {
                int winner = s.board[l[0]];
                if (winner == perspectivePlayer) return 1.0f;
                else return -1.0f;
            }
        }
        return 0.0f; // draw or non-terminal
    }

    std::string state_to_string(const TTTState& s, int viewerPlayer) const {
        (void)viewerPlayer;
        std::ostringstream oss;
        for (int i = 0; i < 9; ++i) {
            char c = s.board[i] == 0 ? '.' : (s.board[i] == 1 ? 'X' : 'O');
            oss << c;
            if (i % 3 == 2) oss << "\n";
            else oss << ' ';
        }
        oss << "Current: " << (s.current_player == 1 ? 'X' : 'O') << "\n";
        return oss.str();
    }

    std::string describe_move(const TTTState& s, const Move& m, int viewerPlayer) const {
        (void)s; (void)viewerPlayer;
        std::ostringstream oss; oss << "Place at " << m.pos; return oss.str();
    }
};
