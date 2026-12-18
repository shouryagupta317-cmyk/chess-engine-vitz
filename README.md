# Vitz — C++20 Chess Engine with Neural Network Evaluation

A UCI-compatible chess engine written from scratch in modern C++20, featuring bit-free OOP board representation, legal move generation, alpha-beta search with quiescence, Zobrist repetition detection, and a PyTorch-trained neural network evaluator.

---

## Features

- **Board Representation (`Board`)**
  - FEN parsing & serialization (`loadFromFEN`, `ToFEN`)
  - Fast `makeMove` / `undoMove` with full state restoration (castling rights, en passant, halfmove/fullmove clocks)
  - Incremental 64-bit Zobrist hashing and repetition detection (`isRepetition`)
- **Move Generation (`MoveGen`)**
  - Legal move generation covering castling, en passant, and promotions
  - Verified with Perft suites (StartPos, Kiwipete, Position 3, Position 5)
- **Search (`AlphaBetaSearcher`, `MinimaxSearcher`)**
  - Negamax with alpha-beta pruning
  - MVV-LVA capture ordering and promotion ordering
  - Quiescence search to eliminate horizon blunders
  - Mate-distance scoring and repetition/draw awareness
- **Evaluation (`IEvaluator`)**
  - `MaterialEvaluator` — piece material balance
  - `PsqtEvaluator` — material + piece-square tables
  - `NeuralEvaluator` — `768 -> 128 -> 32 -> 1` MLP with Clipped ReLU (`clamp(0, 1)`) activations and sparse first-layer inference
- **UCI Protocol (`Uci`)**
  - Supports `uci`, `isready`, `ucinewgame`, `position startpos|fen ... moves ...`, `go [depth N]` (defaults to `depth 5`), and `quit`
  - Works with chess GUIs such as En Croissant, CuteChess, and Arena

---

## Project Structure

```text
.
├── CMakeLists.txt
├── include/
│   ├── Board.hpp
│   ├── Evaluator.hpp
│   ├── MoveGen.hpp
│   ├── Searcher.hpp
│   ├── Types.hpp
│   └── Uci.hpp
├── src/
│   ├── Board.cpp
│   ├── Evaluator.cpp
│   ├── MoveGen.cpp
│   ├── Searcher.cpp
│   ├── Types.cpp
│   ├── Uci.cpp
│   └── main.cpp
└── training/
    ├── generate_data.py   # Generates quiet Stockfish-scored positions
    ├── train.py           # Trains the 768->128->32->1 PyTorch model
    └── weights.bin        # Exported float32 network weights
```

---

## Building

Requires CMake 3.20+ and a C++20 compiler (tested with GCC / MinGW).

```powershell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

This outputs the UCI executable at `build/chess_engine.exe` (or `build/chess_engine` on Linux/macOS).

> **Note:** `src/main.cpp` loads `training/weights.bin` from a local path. Update the path passed to `NeuralEvaluator(...)` in `src/main.cpp` if you move or clone the repository to a different directory.

---

## Training the Neural Network

1. Install Python dependencies:
   ```powershell
   pip install numpy torch python-chess
   ```
2. Update the Stockfish executable path in `training/generate_data.py` and generate training data (from the repo root):
   ```powershell
   python training/generate_data.py
   ```
3. Train and export `weights.bin` (from inside `training/`):
   ```powershell
   cd training
   python train.py
   ```

The network encodes piece-square occupancy from the side-to-move's perspective (`768` binary inputs), maps through `128` and `32` hidden units with `[0, 1]` clamping, and predicts win probability via `BCEWithLogitsLoss` on `sigmoid(cp / 400)`.
