#include <ctype.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// board initialisation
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

/**
 * Removes a piece from a given bitboard

 * @param color Player colour (WHITE or BLACK).
 * @param piece Piece type (PAWN through KING).
 * @param sq    Board square (0-63).
 */
int remove_piece(int colour, int piece, int sq) {
  return pieces[colour][piece] &= (1ULL << sq);
}

/**
 * Converts a FEN notation string to a board state
 *
 * @param fenboard The imported Fen string.
 */
int from_fen(const char *fenboard) {
  int sq = 0;                  // square number, zero based
  uint64_t pieces[2][6] = {0}; // clears board
  int temp = strlen(fenboard);
  for (int i = 0; i < temp; i++) {
    // uppercase white else black
    char c = fenboard[i];

    if (c == ' ')
      break; // end of the piece placement in fen
    if (c == '/')
      continue; // dont need so iterate any more

    if (c >= '1' && c <= '8') {
      sq += c - '0';
      if (sq > 64)
        return 1;
      continue;
    }

    if (!isalpha((unsigned char)c))
      return 1; // unknown character

    int colour = isupper((unsigned char)c) ? WHITE : BLACK;
    int piece;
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
    // ^56 places it where fen expects bc fen is a8 based(fuck you)
    if (sq > 63)
      return 1;
    add_piece(colour, piece, sq ^ 56);
    sq++;
  }

  return sq == 64 ? 0 : 1; // are all squares done?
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
  pieces = {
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
  printf("%s\n", to_fen(pieces));
  // END OF TESTING
  return 0;
}
