# chess-engine

A chess engine written in pure C.
Written according to UCI standards

## Status
All listed below are planned additions to the engine.

- [x] Board state as bitboards (`pieces[colour][piece]`)

- [x] FEN loading (`from_fen`)

- [x] FEN output (`to_fen`)

- [x] Attack generation for all pieces (`attacks.c`)

- [x] Legal move generation
(`movegen.c`)

  - [x] En Passant

  - [x] Castling

  - [x] Promotion

- [ ] UCI interface

- [x] Search

  - [ ] Search strategies

    - [ ] Alpha-beta (minimax with pruning)

    - [ ] Monte Carlo Tree Search (MCTS)

      - [ ] UCT selection

      - [ ] Progressive bias

      - [ ] RAVE

    - [ ] Hybrid alpha-beta and MCTS

    - [ ] Compare search strategies

  - [ ] Alpha-beta enhancements

    - [ ] Iterative deepening

    - [ ] Quiescence search

    - [ ] Move ordering

      - [ ] MVV-LVA

      - [ ] Killer moves

      - [ ] History heuristic

      - [ ] Countermove heuristic

    - [ ] Transposition table

    - [ ] Principal Variation Search (PVS)

    - [ ] Aspiration windows

    - [ ] Null-move pruning

    - [ ] Late Move Reductions (LMR)

    - [ ] Check extensions

    - [ ] Time management

  - [ ] Search diagnostics

    - [x] Nodes searched

    - [ ] Nodes per second

    - [ ] Effective branching factor

    - [ ] Transposition table hit rate

    - [ ] Principal variation output
	
- [ ] Evaluation

  - [ ] Material count

  - [ ] Piece-square tables

  - [ ] King safety

  - [ ] Pawn structure

    - [ ] Doubled pawns

    - [ ] Isolated pawns

    - [ ] Backward pawns

    - [ ] Passed pawns

  - [ ] Piece activity

    - [ ] Mobility

    - [ ] Open and semi-open files

    - [ ] Bishop pair

    - [ ] Trapped pieces

  - [ ] King attack evaluation

  - [ ] Endgame-specific evaluation

    - [ ] King activity

    - [ ] Passed pawn advancement

    - [ ] Opposition

  - [ ] Tapered evaluation

  - [ ] SPSA implementation to determine optimal weighting

  - [ ] Automated evaluation tuning using self-play

- [ ] Move generation and correctness

  - [ ] Perft testing

  - [ ] Divide output for perft

  - [ ] Move generation regression tests

  - [ ] Make/unmake move system

  - [ ] Zobrist hashing

  - [ ] Repetition detection

  - [ ] Fifty-move rule

  - [ ] Insufficient material detection

- [ ] Opening book

  - [ ] Load premade openings

  - [ ] Opening book move selection

  - [ ] Generate opening book from self-play

- [ ] Endgame tablebases

  - [ ] Basic endgame tablebase support

  - [ ] Retrograde analysis

  - [ ] Tablebase probing during search

- [ ] Benchmarking, testing and Qol

  - [ ] Perft benchmarks

  - [ ] Fixed-node benchmarks

  - [ ] Fixed-time benchmarks

  - [ ] Self-play tournaments(fastchess)

  - [ ] Elo estimation

  - [ ] Compare search optimizations

  - [ ] Compare evaluation improvements

  - [ ] Automated parameter tuning

  - [ ] UCI analysis output

  - [ ] Search tree visualization(likely unnecessary)

  - [ ] Position analysis tool

  - [ ] Engine configuration options

  - [ ] Save and load engine settings(likely unnecessary)
  
  - [ ] Search diagnostics

    - [ ] Nodes searched

    - [ ] Nodes per second

    - [ ] Effective branching factor

    - [ ] Transposition table hit rate

    - [ ] Principal variation output

## Build
 
Requires a c compiler, if you dont have one, why are you on github look in the releases tab
```sh
./build.sh
```
builds the program to a /testing/ directory
this will change when a proper release version of this project is ready.

## Notes

This engine was written primarily as a challenge to myself to code lower level programs and as a learning process.
In an attempt to make the code of the engine easily readable and maintainable almost all functions are extensively commented in the [Doxygen](https://en.wikipedia.org/wiki/Doxygen) style.
This means that when in most modern code editors, simply hovering over the fucntion should give a proper description of the function.
The code is also written in such a way as to be understandable to people with little understanding of low-level code, despite utilising lower level features such as bitwise logic and bitboards
This chess engine will likely continue to be a project that i come back to change and optimise over time.


## Layout

| File | Purpose |
| --- | --- |
| `board.c/.h` | Board state, FEN loading |
| `attacks.c/.h` | Attack bitboards for each piece type |
| `build.sh` | Build script |
\

## Thanks

In the process of making this engine the following sources have been indispensable:
- [Sebastian Lague](https://www.youtube.com/@SebastianLague)'s series on making and refining chess engines.
- The [Chess Programming wiki](https://www.chessprogramming.org) for their amazing documentation and helpful tutorials.
- [Bartek Spitza](https://www.youtube.com/@BartekSpitza)'s video on the mechanics and lower level concepts of building a chess engine.
- [Code Monkey King](https://www.youtube.com/@chessprogramming591)'s videos on chess programming
