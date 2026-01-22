```markdown
# Checkersmate Spec

## Goal

Build a deterministic C++ harness for prototyping board/deckbuilding-style games, supporting:

- Human-playable CLI games
- Deterministic simulation and Monte Carlo rollouts (Flat MC first, MCTS later)
- Logging + deterministic replay
- Hidden-information testing via a simple Texas Hold’em project
- A tiny “golden” correctness target (Tic-Tac-Toe) that must pass sanity tests

Core idea: **one authoritative game core** that humans and AI both drive through the exact same `generate_moves` + `apply_move` API.

---

## Solution structure

A single Visual Studio solution with separate projects:

- `Core.vcxproj` (Static Library)
- `TicTacToe.vcxproj` (Console App)
- `TexasHoldEm.vcxproj` (Console App, minimal for hidden-info tests)

Folder layout:

```

/Checkersmate
├─ /Core
│  ├─ Core.vcxproj
│  ├─ Rng.h
│  ├─ StaticVector.h
│  ├─ Simulator.h
│  ├─ FlatMC.h
│  ├─ Logging.h
│  ├─ Replay.h
│  └─ (Later) MCTS.h / ISMCTS.h
│
├─ /TicTacToe
│  ├─ TicTacToe.vcxproj
│  ├─ TTTState.h
│  ├─ TTTRules.h
│  ├─ TTTView.h
│  ├─ TTTTests.cpp
│  └─ main.cpp
│
├─ /TexasHoldEm
│  ├─ TexasHoldEm.vcxproj
│  ├─ PokerState.h
│  ├─ PokerRules.h
│  ├─ PokerView.h
│  ├─ PokerDeterminization.h
│  └─ main.cpp
│
└─ Checkersmate.sln

```

**Core must not depend on any game project.**  
Games depend on Core.

---

## Core responsibilities

Core provides generic, game-agnostic infrastructure:

- Deterministic RNG (explicitly passed; no globals)
- Fixed-size containers (no heap allocations in hot paths)
- Simulation utilities (rollouts)
- Flat Monte Carlo (root-only) move selection
- Logging and replay infrastructure
- (Later) MCTS / ISMCTS implementations

Core must not contain:
- Game-specific rules
- Card definitions
- Board layouts
- UI code

---

## Game project responsibilities

Each game project must:

- Define game-specific `State`, `Move`, and `Rules`
- Implement all game logic inside `Rules`
- Provide a fully human-playable CLI executable (`main.cpp`)
- Provide deterministic state rendering and move descriptions
- Use only Core utilities (no duplicate MC / logging code in the game)

---

## Determinism requirements (non-negotiable)

The harness must be deterministic given:

- identical initial state
- identical RNG seed
- identical sequence of logged move indices

Rules for determinism:

- All randomness must come from an explicit RNG object passed in
- No global RNG usage
- Avoid `unordered_map` / unordered iteration in rules
- Move ordering must be deterministic (stable)
- `apply_move` must consume RNG in a deterministic way
- Debug printing must not affect RNG consumption or state

---

## Authoritative API contracts

### State

- `State` is a plain data struct (no UI logic, no hidden side effects)
- Copy-based simulation is acceptable initially (undo can be added later)

### Move

- `Move` must be:
  - fixed-size POD
  - trivially copyable
  - fully specifies a transition
- UI and AI do not interpret move contents; only `Rules` does

### Move generation

**Mandatory contract**: the harness must be able to retrieve all legal moves as a simple array/buffer.

```

void generate_moves(const State& s, int player, MoveBuffer& out) const;

```

- Returns all legal moves in deterministic order
- If a move is illegal, it must not be generated
- Forced moves result in a single move in the list
- The same move list is used by: CLI humans, MC rollouts, replay, tests

### Apply move

```

void apply_move(State& s, const Move& m, Rng& rng) const;

```

- Only place where state mutates
- Must be deterministic given state + move + RNG stream
- Must advance turn/phase appropriately (e.g., update `current_player`)

### Current player + terminal + reward

```

int  current_player(const State& s) const;
bool is_terminal(const State& s) const;

float reward(const State& s, int perspectivePlayer) const;   // exact at terminal
float evaluate(const State& s, int perspectivePlayer) const; // heuristic for cutoff

```

- `reward` must be from the given perspective (win = +1, loss = -1, draw = 0 recommended)
- `evaluate` can be 0 for simple games; used only when rollout is cut off

### Rollout policy hook (optional but recommended)

```

Move select_rollout_move(const State&, int player, const MoveBuffer& moves, Rng& rng) const;

````

- Default implementation should choose uniformly random legal move

---

## CLI playability (mandatory for each game)

Each game project must be fully human-playable via CLI. This is a correctness and debugging tool.

### Strict CLI rules

- CLI must never construct a `Move`
- CLI must never validate a move
- CLI must only select an index from the generated move list

### Turn loop flow

1. Determine current player:

```cpp
int player = rules.current_player(state);
````

2. Generate legal moves:

```cpp
Rules::MoveBuffer moves;
rules.generate_moves(state, player, moves);
```

3. Render state from the player’s perspective:

```cpp
std::string view = rules.state_to_string(state, player);
```

4. Print indexed move list (deterministic order):

```cpp
for (int i = 0; i < moves.size; ++i)
    print("[%d] %s", i, rules.describe_move(state, moves[i], player));
```

5. Read a numeric index and apply:

```cpp
rules.apply_move(state, moves[index], rng);
```

### State rendering requirements

Each game must provide:

```
std::string state_to_string(const State& s, int viewerPlayer) const;
```

* Shows public info
* Shows viewer’s private info
* Hides opponent private info (counts are fine)
* Deterministic, no side effects

### Move description requirements

Each game must provide:

```
std::string describe_move(const State& s, const Move& m, int viewerPlayer) const;
```

* Deterministic
* Suitable for CLI output and logs

---

## Logging and replay (mandatory)

### Log format

A game log must include:

* `seed` (uint64)
* a sequence of decisions

Recommended decision entry (redundancy for verification):

* `player` (uint8) — redundant checksum only
* `moveIndex` (uint16) — authoritative
* `legalMoveCount` (uint16) — optional but strongly recommended

### Replay rules

Replay must be driven by the state:

* Determine expected player via `rules.current_player(state)`
* Assert logged `player` matches expected player (if stored)
* Generate moves; assert `moves.size == legalMoveCount` (if stored)
* Apply `moves[moveIndex]`

Replay must fail fast on any mismatch.

---

## Monte Carlo (Flat MC) (mandatory)

Core must provide Flat Monte Carlo selection usable by any game:

* For each root legal move:

  * apply it to a copied state
  * run N rollouts until terminal (or depth limit)
  * average rewards
* Choose best average reward move

Rollouts must use:

* `generate_moves`
* `apply_move`
* explicit RNG

---

## Hidden information (Texas Hold’em testbed)

Texas Hold’em exists primarily to stress-test:

* determinization driven by RNG
* player-perspective state rendering
* replay determinism with chance events

Requirements for Texas Hold’em project:

* Must hide opponent hole cards in `state_to_string(viewer)`
* Must support determinization of unknown cards via RNG
* Minimal rule set is acceptable (e.g., fixed blinds, single betting round, fold/call only)

---

## Validation: Tic-Tac-Toe must pass sanity tests

Tic-Tac-Toe is the golden reference for correctness.

Mandatory tests:

* **Immediate loss block**: in a state where the opponent can win next turn unless blocked, Monte Carlo must reliably pick the blocking move.
* **Immediate win**: in a state where current player can win immediately, Monte Carlo must pick the winning move.

If these fail, do not proceed to bigger games.

---

# Stepping stones (must be completed in order)

The coding agent must implement and verify each step before moving to the next.
Each step must be validated by running tests/executables and confirming expected outputs.

## Step 1: Core scaffolding compiles

Implement in Core:

* `Rng.h` (deterministic RNG with `uniform(int)`)
* `StaticVector.h` (fixed buffer container)
* Minimal `Simulator.h` with a generic rollout function signature (can be stubbed initially)

**Verify:**

* Core builds as a static library
* No game project exists yet

## Step 2: Tic-Tac-Toe rules + CLI (no MC yet)

Implement in TicTacToe:

* `TTTState` (board + current player)
* `TTTRules`:

  * `generate_moves`
  * `apply_move`
  * `current_player`
  * `is_terminal`
  * `reward`
  * `state_to_string(viewer)`
  * `describe_move`
* `main.cpp`: CLI human vs human (both human controllers)

**Verify:**

* Human can play a full game to completion in CLI
* State printing hides nothing (TTT has no hidden info)
* Move list indices match available empty cells

## Step 3: Tic-Tac-Toe unit tests (rules correctness)

Implement `TTTTests.cpp` with assertions:

* Winner detection for all win lines
* `generate_moves` returns correct count for partially filled boards
* Applying a move updates board and toggles current player
* Terminal detection works for win and draw

**Verify:**

* Tests pass consistently

## Step 4: Core rollout + Flat MC works with Tic-Tac-Toe

Implement in Core:

* `rollout(rules, stateCopy, perspective, rng, maxPlies)`
* `pick_best_move_flat_mc(rules, rootState, perspective, rolloutsPerMove, maxPlies, rng)`

Use `generate_moves` / `apply_move` exclusively.

Wire TicTacToe CLI to allow:

* Human vs Flat MC
* Flat MC vs Flat MC

**Verify:**

* Flat MC plays legal moves only
* Flat MC can complete a game without crashes

## Step 5: Tic-Tac-Toe Monte Carlo smoke tests (golden)

Add tests:

1. **Block immediate loss**

* Create a state 1 move away from opponent win
* Confirm Flat MC chooses the blocking move (with a sufficient rollout budget)

2. **Take immediate win**

* Create a state 1 move away from current player win
* Confirm Flat MC chooses the winning move

**Verify:**

* Both tests pass reliably across multiple runs (same seed)

## Step 6: Logging + replay for Tic-Tac-Toe

Implement in Core:

* `GameLog` storing:

  * seed
  * entries: `(player, moveIndex, legalMoveCount)` (player and count optional but recommended)
* Replay runner that replays from an initial state and log

Wire TicTacToe CLI to:

* play a game and write a log
* replay a saved log deterministically

**Verify:**

* A played log replays to the exact same final state
* Replay fails fast if log is corrupted (index out of range / wrong legal count)

## Step 7: Texas Hold’em minimal CLI + determinization

Implement in TexasHoldEm:

* Minimal `PokerState` with:

  * public community cards (some unknown initially)
  * per-player hole cards (hidden from opponent)
  * deck representation suitable for sampling unknown cards
  * current player
* `PokerRules` minimal:

  * `generate_moves` for fold/call (and optionally check)
  * `apply_move` consumes RNG to deal unknown cards deterministically (as required by your chosen flow)
  * `state_to_string(viewer)` hides opponent hole cards
  * determinization support as needed for simulation

**Verify:**

* Human can play in CLI without seeing opponent hole cards
* With a fixed seed, the same play sequence yields the same dealt cards and result

## Step 8: Texas Hold’em logging + replay

Reuse Core logging/replay.

**Verify:**

* A played poker log replays deterministically to the same final revealed cards/outcome
* Player-perspective printing remains correct during replay (no hidden info leaks)

## Step 9 (optional): MCTS / ISMCTS

Only begin after all previous steps are green.

* Add MCTS to Core
* Verify on Tic-Tac-Toe first
* Only then explore ISMCTS / infoset keys for poker

---

## Non-goals (for now)

* Graphical UI
* Networking
* Undo-based simulation
* Transposition tables
* Multithreading

Keep it small and correct first. Avoid a Leaning Tower of Pisa.

```
```
