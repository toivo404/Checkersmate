#pragma once
#include <array>

struct TTTState {
    std::array<int,9> board; // 0 empty, 1 X, 2 O
    int current_player; // 1 or 2
    TTTState() { board.fill(0); current_player = 1; }
};
