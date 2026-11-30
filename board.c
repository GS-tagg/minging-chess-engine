#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// board initialation
uint64_t pieces[2][6] = {0};
enum { WHITE, BLACK };
enum { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

/**
 * Adds a piece to a player's bitboard.
 *
 * @param color Player colour (WHITE or BLACK).
 * @param piece Piece type (PAWN through KING).
 * @param sq    Board square (0-63).
 */
int add_piece(int colour, int piece, int sq) {
  return pieces[colour][piece] |= 1ULL << sq;
}
int remove_piece(int colour, int piece, int sq) {
  return pieces[colour][piece] &= (1ULL << sq);
}

/**
 * Converts a FEN notation string to a board state
 *
 * @param fenboard The imported Fen string.
 */
int from_fen(const char *fenboard) {
  int counter;
  for (int i = 0; i < strlen(fenboard); i++) {
    // uppercase black else white
    int colour;
    int piece;
    char c = fenboard[i];
    if (isalpha((unsigned char)c)) {
      colour = isupper((unsigned char)c) ? BLACK : WHITE;
    }
    switch (tolower((unsigned char)c)) {
    case 'k':
      piece = KING;
      break;
    case 'q':
      piece = QUEEN;
      break;
    case 'b':
      piece = BISHOP;
      break;
    case 'n':
      piece = KNIGHT;
      break;
    case 'r':
      piece = ROOK;
      break;
    case 'p':
      piece = PAWN;
      break;
    default:
      return 1;
    }
    add_piece(colour, piece, sq);
    return 0;
  }
}
/**
 * Returns the board state using FEN notation
 */
const char *to_fen(uint64_t currentboard[2][6]) {
  int pointer = 0;
  char fen[128]; // 128 is larger than the max fen size

  return 0;
}
int main() {
  /* const char *initialstate = */
  /*     "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"; */
  // TESTING
  uint64_t pieces[2][6] = {
      [WHITE] =
          {
              [PAWN] = 0x000000001008E700ULL,
              [KNIGHT] = 0x0000000000240000ULL,
              [BISHOP] = 0x0000000004000004ULL,
              [ROOK] = 0x0000000000000021ULL,
              [QUEEN] = 0x0000000000000008ULL,
              [KING] = 0x0000000000000040ULL,
          },
      [BLACK] =
          {
              [PAWN] = 0x00E7081000000000ULL,
              [KNIGHT] = 0x0000240000000000ULL,
              [BISHOP] = 0x0400000400000000ULL,
              [ROOK] = 0x2100000000000000ULL,
              [QUEEN] = 0x0800000000000000ULL,
              [KING] = 0x4000000000000000ULL,
          },
  };
  printf(to_fen(pieces));
  // END OF TESTING
  return 0;
}
