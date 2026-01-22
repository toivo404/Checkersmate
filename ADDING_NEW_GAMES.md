# Adding a New Game to Checkersmate

This guide walks you through implementing a new game in the Checkersmate framework.

## Overview

To add a new game, you need to:

1. Define your game's **State** (board, cards, current player, etc.)
2. Define your game's **Move** (what actions players can take)
3. Implement **Rules** (game logic)
4. Create a **CLI executable** for human play
5. Write **unit tests** (optional but recommended)
6. Add to **build system**

The Core infrastructure (AI, logging, replay) works automatically once your Rules are implemented!

---

## Step 1: Create Game Directory

Create a new folder for your game:

```
Checkersmate/
├── MyGame/
│   ├── MyGameState.h
│   ├── MyGameRules.h
│   ├── main.cpp
│   └── MyGameTests.cpp (optional)
```

---

## Step 2: Define Your State

Create `MyGameState.h` with all game information.

### Requirements

- Plain data struct (no pointers to heap memory preferred)
- Contains all information needed to reconstruct the game state
- Supports copy construction (for simulation)

### Example: Simple Card Game

```cpp
#pragma once
#include <array>
#include <cstdint>

struct MyGameState {
    std::array<uint8_t, 10> hand[2];      // 2 players, 10 cards each
    std::array<uint8_t, 5> tableCards;    // 5 cards on table
    std::array<bool, 52> inDeck;          // Which cards still in deck
    
    int currentPlayer = 0;                 // 0 or 1
    int scores[2] = {0, 0};
    bool gameOver = false;
    
    // Constructor - initialize to starting state
    MyGameState() {
        for (int i = 0; i < 2; ++i) {
            hand[i].fill(255); // 255 = empty/no card
        }
        tableCards.fill(255);
        inDeck.fill(true);
    }
};
```

### State Design Tips

**DO:**
- Use fixed-size containers (arrays, `StaticVector`)
- Use integers for card indices (0-51 for standard deck)
- Track what's visible vs hidden (for poker-like games)
- Include turn/phase information

**DON'T:**
- Use `std::vector` or heap allocations in hot paths
- Use global variables
- Store UI-related information
- Include RNG state (RNG is passed separately)

---

## Step 3: Define Your Move

Moves should be small, copyable structs.

### Requirements

- Fixed-size POD (Plain Old Data)
- Trivially copyable
- Fully specifies a single action

### Examples

```cpp
// Positional move (Tic-Tac-Toe, Chess)
struct MyMove {
    int position;  // where to place piece
};

// Card move
struct MyMove {
    uint8_t cardIndex;  // which card to play
    uint8_t target;     // where/who to target (if needed)
};

// Complex move with multiple components
struct MyMove {
    enum Type { PLAY_CARD, DRAW_CARD, END_TURN };
    Type type;
    uint8_t param1;  // card index, pile number, etc.
    uint8_t param2;  // target player, position, etc.
};
```

### Move Design Tips

- Keep it simple - just enough to specify the action
- UI and AI don't interpret move contents, only Rules does
- Use enums for different action types if needed
- Document what each field means

---

## Step 4: Implement Rules

Create `MyGameRules.h` - this is the heart of your game!

### Mandatory Interface

```cpp
#pragma once
#include "MyGameState.h"
#include "..\Core\Rng.h"
#include "..\Core\StaticVector.h"
#include <string>

struct MyGameRules {
    // Type aliases
    using State = MyGameState;
    using Move = MyMove;
    using MoveBuffer = StaticVector<Move, 64>;  // Max 64 legal moves
    
    // ==== MANDATORY METHODS ====
    
    // Who plays next?
    int current_player(const State& s) const {
        return s.currentPlayer;
    }
    
    // Is game over?
    bool is_terminal(const State& s) const {
        return s.gameOver;
    }
    
    // Generate all legal moves for player
    void generate_moves(const State& s, int player, MoveBuffer& out) const {
        out.clear();
        
        // TODO: Add all legal moves to 'out'
        // Example:
        // for (int i = 0; i < 10; ++i) {
        //     if (is_legal(s, player, i)) {
        //         out.push_back(Move{i});
        //     }
        // }
    }
    
    // Apply move to state (mutates state!)
    void apply_move(State& s, const Move& m, Rng& rng) const {
        // TODO: Execute the move
        // - Update game state
        // - Use rng for any randomness (card draws, dice, etc.)
        // - Advance turn/phase
        // - Check for game over conditions
        
        // Example:
        // s.hand[s.currentPlayer][m.cardIndex] = 255;  // remove card
        // s.tableCards[...] = ...;                     // place card
        // s.currentPlayer = 1 - s.currentPlayer;       // switch player
    }
    
    // Exact reward at terminal state (from perspective of perspectivePlayer)
    float reward(const State& s, int perspectivePlayer) const {
        if (!s.gameOver) return 0.0f;
        
        // Return from perspectivePlayer's view:
        //   +1.0 = win
        //   -1.0 = loss
        //    0.0 = draw
        
        // TODO: Determine winner and return appropriate value
        // Example:
        // if (s.scores[perspectivePlayer] > s.scores[1 - perspectivePlayer])
        //     return 1.0f;
        // else if (s.scores[perspectivePlayer] < s.scores[1 - perspectivePlayer])
        //     return -1.0f;
        // return 0.0f;
    }
    
    // Heuristic evaluation for non-terminal (used if rollout is cut off)
    float evaluate(const State& s, int perspectivePlayer) const {
        // Return estimated value between -1.0 and +1.0
        // For simple games, return 0.0 (no heuristic)
        return 0.0f;
    }
    
    // ==== UI SUPPORT METHODS ====
    
    // Render state for viewerPlayer (hide opponent's hidden info)
    std::string state_to_string(const State& s, int viewerPlayer) const {
        std::stringstream ss;
        
        // TODO: Format game state
        // - Show viewer's private information
        // - Hide opponent's private information
        // - Show public information
        
        return ss.str();
    }
    
    // Describe move in human-readable form
    std::string describe_move(const State& s, const Move& m, int viewerPlayer) const {
        // TODO: Return string like "Play card 5" or "Move from A1 to B3"
        return "Move description";
    }
};
```

### Rules Implementation Tips

#### generate_moves()
- Must return ALL legal moves in deterministic order
- If no legal moves exist, return empty buffer
- Forced moves result in single-move buffer
- This same list is used by humans, AI, and replay

#### apply_move()
- **Only place where state mutates**
- Must be deterministic given same state + move + RNG stream
- Update `currentPlayer` to next player
- Set `gameOver = true` when game ends
- Use `rng.uniform(n)` for random numbers in range [0, n)

#### reward()
- Must return exact result at terminal states
- Always from perspectivePlayer's viewpoint
- Standard: +1 (win), -1 (loss), 0 (draw)
- Can use different scales if desired

#### Hidden Information
- `state_to_string()` must hide opponent's private info
- Track what each player knows vs doesn't know
- When dealing hidden cards, use RNG deterministically

---

## Step 5: Create CLI Executable

Create `main.cpp` for human play.

### Basic Template

```cpp
#include <iostream>
#include <string>
#include "MyGameState.h"
#include "MyGameRules.h"
#include "..\Core\Rng.h"

int main() {
    MyGameRules rules;
    MyGameState state;
    Rng rng(1234);  // Fixed seed for reproducibility
    
    std::cout << "=== My Game ===\n\n";
    
    // Game loop
    while (!rules.is_terminal(state)) {
        int player = rules.current_player(state);
        MyGameRules::MoveBuffer moves;
        rules.generate_moves(state, player, moves);
        
        // Show state
        std::cout << rules.state_to_string(state, player) << "\n";
        
        // Show moves
        for (size_t i = 0; i < moves.size; ++i) {
            std::cout << "[" << i << "] " 
                      << rules.describe_move(state, moves[i], player) << "\n";
        }
        
        // Get player input
        int idx = -1;
        std::cout << "Player " << (player + 1) << ", select move: ";
        std::cin >> idx;
        
        if (!std::cin) break;
        if (idx < 0 || idx >= (int)moves.size) {
            std::cout << "Invalid move!\n";
            continue;
        }
        
        // Apply move
        rules.apply_move(state, moves[idx], rng);
    }
    
    // Game over
    std::cout << "\n=== GAME OVER ===\n";
    std::cout << rules.state_to_string(state, 0) << "\n";
    std::cout << "Result for Player 1: " << rules.reward(state, 0) << "\n";
    std::cout << "Result for Player 2: " << rules.reward(state, 1) << "\n";
    
    return 0;
}
```

### Enhanced CLI Features

For a better experience, add:

**1. AI Opponent Support** (like Tic-Tac-Toe)
```cpp
#include "..\Core\FlatMC.h"

// In game loop:
if (player == AI_PLAYER) {
    auto aiMove = FlatMC<MyGameRules, MyGameState>::pick_best_move_flat_mc(
        rules, state, player, 200, 20, rng
    );
    std::cout << "AI plays: " << rules.describe_move(state, aiMove, player) << "\n";
    rules.apply_move(state, aiMove, rng);
}
```

**2. Logging & Replay**
```cpp
#include "..\Core\Logging.h"
#include "..\Core\Replay.h"

GameLog log;
log.seed = seed;

// During game:
log.append(player, moveIndex, moves.size);

// After game:
log.write_to_file("game.log");
```

**3. Command-line Arguments**
```cpp
int main(int argc, char* argv[]) {
    if (argc > 1 && std::string(argv[1]) == "ai") {
        // Play vs AI
    } else if (argc > 1 && std::string(argv[1]) == "replay") {
        // Replay mode
    } else {
        // Human vs Human
    }
}
```

---

## Step 6: Write Tests (Recommended)

Create `MyGameTests.cpp` for correctness tests.

### Basic Test Template

```cpp
#include "MyGameState.h"
#include "MyGameRules.h"
#include "..\Core\Rng.h"
#include <cassert>
#include <iostream>

void test_initial_state() {
    MyGameRules rules;
    MyGameState state;
    
    assert(!rules.is_terminal(state));
    assert(rules.current_player(state) == 0);
    
    MyGameRules::MoveBuffer moves;
    rules.generate_moves(state, 0, moves);
    assert(moves.size > 0);  // Should have legal moves
    
    std::cout << "✓ Initial state test passed\n";
}

void test_move_application() {
    MyGameRules rules;
    MyGameState state;
    Rng rng(42);
    
    MyGameRules::MoveBuffer moves;
    rules.generate_moves(state, 0, moves);
    
    // Apply first legal move
    rules.apply_move(state, moves[0], rng);
    
    // Verify state changed appropriately
    // assert(...your game-specific checks...);
    
    std::cout << "✓ Move application test passed\n";
}

void test_win_detection() {
    MyGameRules rules;
    MyGameState state;
    
    // TODO: Set up state where player 0 has won
    // state.gameOver = true;
    // state.scores[0] = 10;
    // state.scores[1] = 5;
    
    assert(rules.is_terminal(state));
    assert(rules.reward(state, 0) > 0.5f);  // Player 0 wins
    assert(rules.reward(state, 1) < -0.5f); // Player 1 loses
    
    std::cout << "✓ Win detection test passed\n";
}

int main() {
    std::cout << "Running MyGame tests...\n";
    test_initial_state();
    test_move_application();
    test_win_detection();
    std::cout << "All tests passed!\n";
    return 0;
}
```

### Important Tests to Include

1. **Initial state** - Verify starting conditions
2. **Move generation** - Legal moves are correct
3. **Move application** - State updates correctly
4. **Turn switching** - Players alternate properly
5. **Win conditions** - All win scenarios detected
6. **Draw conditions** - Draws detected correctly
7. **Terminal states** - Game ends appropriately
8. **Determinism** - Same seed = same outcome

---

## Step 7: Add to Build System

### Update `build.bat`

Add compilation commands for your game:

```bat
cl /EHsc /std:c++17 /I Core /I MyGame ^
    /Fe%OUTDIR%\mygame.exe ^
    MyGame\main.cpp Core\Core.cpp

cl /EHsc /std:c++17 /I Core /I MyGame ^
    /Fe%OUTDIR%\mygame_tests.exe ^
    MyGame\MyGameTests.cpp Core\Core.cpp
```

### Update `build_and_test.py`

Add your test executable to the test list:

```python
TEST_EXECUTABLES = [
    BIN_DIR / "ttt_tests.exe",
    BIN_DIR / "ttt_mc_tests.exe",
    BIN_DIR / "poker_ai_battle.exe",
    BIN_DIR / "mygame_tests.exe",  # Add your test
]
```

---

## Step 8: Test and Iterate

### Build and Run

```bash
# Build everything
python build_and_test.py

# Play your game
.\bin\Debug\x64\mygame.exe

# Run tests
.\bin\Debug\x64\mygame_tests.exe
```

### Verification Checklist

- [ ] Game compiles without errors
- [ ] Can play a complete game in CLI
- [ ] All unit tests pass
- [ ] Moves are deterministic (same seed = same game)
- [ ] Hidden information properly concealed (if applicable)
- [ ] AI can play without crashes
- [ ] Replay works correctly

---

## Complete Example: Connect Four

Here's a condensed example for Connect Four:

### ConnectFourState.h
```cpp
#pragma once
#include <array>

struct ConnectFourState {
    std::array<int, 42> board;  // 6 rows × 7 cols = 42 cells
    int currentPlayer = 1;       // 1 or 2
    int moveCount = 0;
    
    ConnectFourState() { board.fill(0); }
};
```

### ConnectFourRules.h
```cpp
#pragma once
#include "ConnectFourState.h"
#include "..\Core\StaticVector.h"
#include <string>

struct ConnectFourMove { int column; };

struct ConnectFourRules {
    using State = ConnectFourState;
    using Move = ConnectFourMove;
    using MoveBuffer = StaticVector<Move, 7>;
    
    int current_player(const State& s) const { return s.currentPlayer; }
    
    bool is_terminal(const State& s) const {
        return s.moveCount == 42 || check_winner(s) != 0;
    }
    
    void generate_moves(const State& s, int player, MoveBuffer& out) const {
        out.clear();
        if (is_terminal(s)) return;
        
        for (int col = 0; col < 7; ++col) {
            if (s.board[col] == 0) {  // Top row empty
                out.push_back({col});
            }
        }
    }
    
    void apply_move(State& s, const Move& m, Rng& rng) const {
        // Find lowest empty row in column
        for (int row = 5; row >= 0; --row) {
            int idx = row * 7 + m.column;
            if (s.board[idx] == 0) {
                s.board[idx] = s.currentPlayer;
                break;
            }
        }
        s.moveCount++;
        s.currentPlayer = 3 - s.currentPlayer;  // 1->2, 2->1
    }
    
    float reward(const State& s, int perspectivePlayer) const {
        int winner = check_winner(s);
        if (winner == perspectivePlayer) return 1.0f;
        if (winner != 0) return -1.0f;
        return 0.0f;
    }
    
    float evaluate(const State& s, int perspectivePlayer) const {
        return 0.0f;
    }
    
    std::string state_to_string(const State& s, int viewerPlayer) const {
        std::string result = "Connect Four\n";
        for (int row = 0; row < 6; ++row) {
            for (int col = 0; col < 7; ++col) {
                int cell = s.board[row * 7 + col];
                result += (cell == 0) ? ". " : (cell == 1 ? "X " : "O ");
            }
            result += "\n";
        }
        result += "0 1 2 3 4 5 6\n";
        return result;
    }
    
    std::string describe_move(const State& s, const Move& m, int viewerPlayer) const {
        return "Drop in column " + std::to_string(m.column);
    }
    
private:
    int check_winner(const State& s) const {
        // TODO: Check for 4-in-a-row (horizontal, vertical, diagonal)
        // Return 1 or 2 for winner, 0 for no winner
        return 0;
    }
};
```

---

## Best Practices

### Performance
- Use fixed-size containers in hot paths
- Avoid allocations during gameplay
- Keep State small and copyable

### Determinism
- All randomness through `Rng& rng` parameter
- Never use `rand()`, `std::random`, or system time
- Same seed + same moves = same outcome

### Hidden Information
- Track what each player can see
- `state_to_string(viewer)` must hide opponent secrets
- Deal hidden cards using RNG deterministically

### Move Ordering
- Keep move order deterministic
- Avoid hash maps or unordered iteration
- Use stable sorting if needed

### Testing
- Test edge cases (empty board, full board, etc.)
- Test all win conditions
- Verify determinism with multiple runs using same seed
- Check that AI doesn't crash

---

## Getting Help

- **Check existing games**: TicTacToe (simple), TexasHoldEm (hidden info)
- **Read spec.md**: Full technical specification
- **Core utilities**: See Core/*.h for available tools
- **Run tests frequently**: `python build_and_test.py`

---

## Summary Checklist

Before considering your game complete:

- [ ] State defined with all necessary information
- [ ] Move defined as small, copyable struct
- [ ] All mandatory Rules methods implemented
- [ ] CLI executable works for human play
- [ ] Unit tests pass
- [ ] Added to build system
- [ ] Game is deterministic
- [ ] Hidden information properly handled (if applicable)
- [ ] AI can play without crashes
- [ ] Logging and replay work
- [ ] Documentation written

**Congratulations!** You've added a new game to Checkersmate! 🎉

The Core infrastructure now provides:
- ✅ Monte Carlo AI
- ✅ Logging and replay
- ✅ Deterministic simulation
- ✅ Rollout support

All for free, just by implementing the Rules interface!
