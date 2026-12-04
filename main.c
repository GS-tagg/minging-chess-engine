#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "attacks.h"
#include "board.h"
#include "movegen.h"
#include "types.h"

// usage: ./engine [fen] [depth]
// with no arguments it runs the start position to depth 4

static const char *START_FEN =
    "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

// prints a move as e2e4, with a promotion letter on the end if there is one
static void print_move(Move m) {
  int from = FROM(m), to = TO(m), flags = FLAGS(m);
  printf("%c%c%c%c", 'a' + (from % 8), '1' + (from / 8), 'a' + (to % 8),
         '1' + (to / 8));
  if (flags & 8)
    putchar("nbrq"[flags & 3]);
}

static uint64_t perft(const Boardstate *pos, int depth) {
  if (depth == 0)
    return 1;

  MoveList list;
  generate_legal(pos, &list);
  if (depth == 1)
    return list.count; // no need to make the moves just to count them

  uint64_t nodes = 0;
  for (int i = 0; i < list.count; i++) {
    Boardstate next = *pos;
    make_move(&next, list.moves[i]);
    nodes += perft(&next, depth - 1);
  }
  return nodes;
}

// perft, but prints the node count under each root move, so the list can be
// diffed against stockfish's `go perft N` to find which move is wrong
static uint64_t perft_divide(const Boardstate *pos, int depth) {
  MoveList list;
  generate_legal(pos, &list);

  uint64_t total = 0;
  for (int i = 0; i < list.count; i++) {
    Boardstate next = *pos;
    make_move(&next, list.moves[i]);
    uint64_t n = perft(&next, depth - 1);
    print_move(list.moves[i]);
    printf(": %" PRIu64 "\n", n);
    total += n;
  }
  return total;
}

int main(int argc, char **argv) {
  const char *fen = argc > 1 ? argv[1] : START_FEN;
  int depth = argc > 2 ? atoi(argv[2]) : 4;

  // these have to run before any move generation
  init_attacks();
  init_castle_mask();

  Boardstate pos;
  if (from_fen(&pos, fen) != 0) {
    fprintf(stderr, "invalid FEN\n");
    return 1;
  }

  // round trip, these should be identical
  const char *back = to_fen(&pos);
  printf("in : %s\nout: %s\n", fen, back);
  if (strcmp(fen, back) != 0)
    printf("(differs, fine if the input left off the move counters)\n");

  printf("\nperft %d\n", depth);
  uint64_t total = perft_divide(&pos, depth);
  printf("\nnodes: %" PRIu64 "\n", total);
  return 0;
}
