# Playing Tic-Tac-Toe Against AI

## Quick Start

```bash
# Play against AI (you go first as X)
.\bin\Debug\x64\ttt.exe ai

# AI goes first (you play as O)
.\bin\Debug\x64\ttt.exe ai second

# Adjust AI difficulty
.\bin\Debug\x64\ttt.exe ai first 50    # Easy (50 rollouts)
.\bin\Debug\x64\ttt.exe ai first 200   # Normal (200 rollouts - default)
.\bin\Debug\x64\ttt.exe ai first 500   # Hard (500 rollouts)
```

## How to Play

### Starting a Game

When you run `ttt.exe ai`, you'll see:

```
=== Tic-Tac-Toe: Human vs AI ===
You are Player 1 (X)
AI is Player 2 (O)
AI uses 200 rollouts per move

. . .
. . .
. . .
Current: X

[0] Place at 0
[1] Place at 1
[2] Place at 2
[3] Place at 3
[4] Place at 4
[5] Place at 5
[6] Place at 6
[7] Place at 7
[8] Place at 8
Your move:
```

### Board Layout

The board uses positions 0-8:

```
0 1 2
3 4 5
6 7 8
```

### Making Moves

1. The game shows you all legal moves with numbers [0] through [8]
2. Type the number of your chosen position
3. Press Enter
4. The AI will respond with its move
5. Repeat until game over

### Example Game Session

```
Your move: 4                  # You pick center
. . .
. X .
. . .

AI is thinking...
AI plays: Place at 0          # AI counters

O . .
. X .
. . .

Your move: 8                  # You pick corner
O . .
. X .
. . X

AI is thinking...
AI plays: Place at 4          # Game continues...
```

### Winning

At the end of the game, you'll see one of:

```
🎉 YOU WIN! 🎉                # You beat the AI!
😔 AI WINS! Better luck next time.   # AI won
🤝 DRAW! Well played.         # Neither player won
```

## Command Reference

### Basic Usage

```bash
ttt.exe ai [order] [strength]
```

**Parameters:**
- `order` (optional): 
  - `first` or `1` - You play as X (go first) **[DEFAULT]**
  - `second` or `2` - AI plays as X (goes first)
- `strength` (optional): Number of AI rollouts per move (default: 200)
  - Lower = easier/faster (e.g., 50)
  - Higher = harder/slower (e.g., 500)

### Examples

```bash
# Simple - use all defaults (you go first, 200 rollouts)
.\bin\Debug\x64\ttt.exe ai

# Let AI go first
.\bin\Debug\x64\ttt.exe ai second

# Easy AI (only 50 rollouts - makes more mistakes)
.\bin\Debug\x64\ttt.exe ai first 50

# Very hard AI (500 rollouts - nearly optimal play)
.\bin\Debug\x64\ttt.exe ai first 500

# Just specify strength (go first, 100 rollouts)
.\bin\Debug\x64\ttt.exe ai 100
```

## AI Difficulty Guide

| Rollouts | Difficulty | Description |
|----------|------------|-------------|
| 50 | Easy | Makes occasional mistakes, beatable |
| 100 | Medium | Decent player, some errors |
| 200 | Normal | Strong player, few mistakes **[DEFAULT]** |
| 500 | Hard | Near-optimal play, very difficult to beat |
| 1000+ | Expert | Essentially perfect play (but slow) |

## Tips for Beating the AI

1. **Start in the center** (position 4) if you go first
2. **Take corners** when possible (0, 2, 6, 8)
3. **Block AI wins** immediately when you see them
4. **Create forks** - positions where you have two ways to win
5. **Use lower rollout counts** (50-100) for easier games

## Other Game Modes

### Human vs Human
```bash
.\bin\Debug\x64\ttt.exe
```
Both players input moves manually (no AI).

### Play and Log
```bash
.\bin\Debug\x64\ttt.exe play game.log 12345
```
Play a game and save it to a log file for later replay.

### Replay a Game
```bash
.\bin\Debug\x64\ttt.exe replay game.log
```
Watch a previously played game replay deterministically.

## Troubleshooting

**Q: The AI takes a long time to move**
- Lower the rollout count (e.g., `ttt.exe ai 50`)
- Higher rollouts = stronger but slower AI

**Q: I want a challenge**
- Use 500 or 1000 rollouts: `ttt.exe ai first 1000`
- Let the AI go first: `ttt.exe ai second`

**Q: Invalid move error**
- Make sure you're entering a number shown in the legal move list
- The list updates each turn as positions are taken

**Q: How does the AI work?**
- Uses Flat Monte Carlo: simulates many random games from each possible move
- Chooses the move with the best average outcome
- More rollouts = more simulations = better decisions

## Technical Details

### AI Algorithm
The AI uses **Flat Monte Carlo** search:
1. For each legal move at the current position
2. Simulate N random games (rollouts) from that move
3. Track the win/loss/draw statistics
4. Choose the move with the highest average reward

### Determinism
- Same rollout count + same seed = same AI behavior
- You can add a seed parameter: `ttt.exe ai first 200 42`
- Useful for debugging or recreating specific games

---

**Enjoy playing Tic-Tac-Toe against the AI!** 🎮
