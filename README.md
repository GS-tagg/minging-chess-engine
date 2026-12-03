# chess-engine

A chess engine written in pure C.
Written according to UCI standards

## Status

- [x] Board state as bitboards (`pieces[colour][piece]`)
- [x] FEN loading (`from_fen`)
- [x] FEN output (`to_fen`)
- [x] Attack generation for all pieces (`attacks.c`)
- [x] Legal move generation
  - [x] En Passant
  - [ ] Castling
  - [x] Promotion
- [ ] UCI interface
- [ ] Search
  - [ ] search strategy
    - [ ] Alpha-beta (minimax with pruning)
    - [ ] Monte-Carlo tree search
    - Both will be implemented and tested, then compared.
  - [ ] Alpha-beta enhancements
    - [ ] Iterative deepening
    - [ ] Quiescence search
    - [ ] Move ordering (MVV-LVA, killer moves)
    - [ ] Transposition table
- [ ] Evaluation
  - [ ] Material count
  - [ ] Piece-square tables
  - [ ] King safety
  - [ ] Pawn structure
  - [ ] SPSA implementation to determine optimal Weighting
- [ ] Using premade openings
- [ ] Benchmarking/Qol tools (copying the stockfish toolset)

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
