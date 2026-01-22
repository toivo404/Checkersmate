# Checkersmate - Game AI Framework

A deterministic C++ harness for prototyping board and card games with AI opponents.

## Features

✅ **Deterministic gameplay** - Same seed = same game  
✅ **Monte Carlo AI** - Smart opponents using Flat MC search  
✅ **Logging & Replay** - Record and replay games exactly  
✅ **Hidden information** - Support for card games with private knowledge  
✅ **CLI playable** - All games have human-playable interfaces  

## Built-In Games

### 🎯 Tic-Tac-Toe
Classic 3x3 grid game. Perfect for testing AI correctness.

**Play against AI:**
```bash
.\bin\Debug\x64\ttt.exe ai               # You go first (X)
.\bin\Debug\x64\ttt.exe ai second        # AI goes first (X)
.\bin\Debug\x64\ttt.exe ai first 50      # Easy AI
.\bin\Debug\x64\ttt.exe ai first 500     # Hard AI
```

See **[TTT_AI_GUIDE.md](TTT_AI_GUIDE.md)** for detailed instructions.

### 🃏 Texas Hold'em Poker
Minimal poker implementation (fold/call only) demonstrating hidden information.

**Play poker:**
```bash
.\bin\Debug\x64\poker.exe                      # Human vs Human
.\bin\Debug\x64\poker.exe play game.log 999   # Play and log
.\bin\Debug\x64\poker.exe replay game.log     # Replay game
```

**AI Battle (1000 games):**
```bash
.\bin\Debug\x64\poker_ai_battle.exe 1000
```

See **[POKER_AI_RESULTS.md](POKER_AI_RESULTS.md)** for AI performance analysis.

## Building

### Requirements
- Visual Studio 2022 (Community Edition works)
- Python 3.x (for build script)
- Windows x64

### Build & Test
```bash
python build_and_test.py
```

This will:
1. Clean previous builds
2. Compile all projects
3. Run all unit tests
4. Run AI battle tests

### Manual Build
```bash
# Setup VS environment
"C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"

# Build all
build.bat
```

## Project Structure

```
Checkersmate/
├── Core/                    # Shared game infrastructure
│   ├── Rng.h               # Deterministic RNG
│   ├── StaticVector.h      # Fixed-size containers
│   ├── Simulator.h         # Rollout engine
│   ├── FlatMC.h            # Monte Carlo AI
│   ├── Logging.h           # Game logging
│   └── Replay.h            # Deterministic replay
│
├── TicTacToe/              # Tic-Tac-Toe game
│   ├── TTTState.h          # Game state
│   ├── TTTRules.h          # Game logic
│   ├── main.cpp            # CLI with AI support
│   ├── TTTTests.cpp        # Unit tests
│   └── TTT_MC_Tests.cpp    # AI correctness tests
│
├── TexasHoldEm/            # Poker game
│   ├── PokerState.h        # Game state with hidden info
│   ├── PokerRules.h        # Poker logic
│   ├── main.cpp            # CLI
│   └── PokerAIBattle.cpp   # AI tournament
│
├── bin/Debug/x64/          # Compiled executables
│   ├── ttt.exe             # Tic-Tac-Toe
│   ├── ttt_tests.exe       # TTT unit tests
│   ├── ttt_mc_tests.exe    # TTT AI tests
│   ├── poker.exe           # Texas Hold'em
│   └── poker_ai_battle.exe # Poker AI tournament
│
├── build.bat               # Build script
├── build_and_test.py       # Automated build & test
├── spec.md                 # Full specification
└── TTT_AI_GUIDE.md         # How to play against AI
```

## Quick Start - Play Against AI

### Tic-Tac-Toe (Recommended to start)
```bash
.\bin\Debug\x64\ttt.exe ai
```

You'll see:
```
=== Tic-Tac-Toe: Human vs AI ===
You are Player 1 (X)
AI is Player 2 (O)

. . .
. . .
. . .

[0] Place at 0
[1] Place at 1
...
Your move: 4    # Pick center
```

The AI will think and respond. Try to beat it!

## AI Performance

### Tic-Tac-Toe AI
- **Immediate win detection**: 100% ✓
- **Immediate loss blocking**: 100% ✓
- **Near-optimal play** with 200+ rollouts

### Poker AI vs Random Bot (1000 games)
- **FlatMC**: 584 wins (58.4%)
- **Random**: 88 wins (8.8%)
- **Draws**: 328 (32.8%)
- **Advantage**: +49.6 percentage points

The Monte Carlo AI significantly outperforms random play!

## Core Concepts

### Deterministic Design
- All randomness comes from explicit `Rng` objects
- Same seed + same moves = same outcome
- Perfect for debugging and replay

### Monte Carlo AI
- Simulates many random games from each possible move
- Chooses move with best average outcome
- More rollouts = stronger play (but slower)

### Universal API
All games implement:
- `generate_moves()` - List all legal moves
- `apply_move()` - Execute a move
- `is_terminal()` - Check if game is over
- `reward()` - Evaluate outcome
- `state_to_string()` - Display with hidden info support

## Creating New Games

1. Define your `State` struct
2. Implement `Rules` with required methods
3. The existing Core infrastructure handles AI and logging automatically!

See **[ADDING_NEW_GAMES.md](ADDING_NEW_GAMES.md)** for a complete step-by-step guide with examples.

Quick overview:
- Your game just needs to implement the standard interface (`generate_moves`, `apply_move`, etc.)
- Core provides Monte Carlo AI, logging, and replay for free
- Complete Connect Four example included in the guide

## Testing

```bash
# Run all tests
python build_and_test.py

# Run specific tests
.\bin\Debug\x64\ttt_tests.exe          # TTT rules tests
.\bin\Debug\x64\ttt_mc_tests.exe       # TTT AI golden tests
.\bin\Debug\x64\poker_ai_battle.exe 100  # Quick poker test
```

All tests pass = ✓ Everything works!

## Documentation

- **[ADDING_NEW_GAMES.md](ADDING_NEW_GAMES.md)** - Step-by-step guide to implementing new games
- **[spec.md](spec.md)** - Complete technical specification
- **[TTT_AI_GUIDE.md](TTT_AI_GUIDE.md)** - How to play Tic-Tac-Toe vs AI
- **[POKER_AI_RESULTS.md](POKER_AI_RESULTS.md)** - AI performance analysis

## License

Educational/research project. See code for details.

