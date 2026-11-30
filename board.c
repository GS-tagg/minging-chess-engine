#include <stdint.h>
#include <stdio.h>
#include <string.h>

// in this program all functions that return an int of 0 or 1 to as fail/pass
// translates and adopts a fen tring to local board format

uint64_t pieces[2][6] = {0};
enum { WHITE, BLACK };
enum { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };
pieces[WHITE][KNIGHT] |= 1ULL << sq;

int initialise_board() {

  // the board states are done using bitmaps so that thepieces can be moved in.
  // these bitmaps are stored as 64b integers for simplicity

  return 0;
}

int from_fen(const char *fenboard) {
  for (int i = 0; i < strlen(fenboard); i++)

    return 0;
}
// returns the board, convered from the internal format to standard FEN
// notation
const char *to_fen() {
  int pointer = 0;
  uint64_t currentboard = Wkingboard + Bkingboard +

                          return fenout;
}
int main() {

  const char *initialstate =
      "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

  return 0;
}
