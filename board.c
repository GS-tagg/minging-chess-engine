#include <ctype.h>
#include <inttypes.h>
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
  int sq = 0;                       // square number, zero based
  memset(pieces, 0, sizeof pieces); // clears board within boards bounds2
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
/* const char *to_fen(uint64_t currentboard[2][6]) { */
/*   int pointer = 0; */
/*   char fen[128]; // 128 is larger than the max fen size */

/*   return 0; */
/* } */
int main(void) {
  const char *fen =
      "r1bq1rk1/ppp2ppp/2np1n2/2b1p3/2B1P3/2NP1N2/PPP2PPP/R1BQ1RK1 w - - 0 7";

  if (from_fen(fen) != 0) {
    fprintf(stderr, "invalid FEN\n");
    return 1;
  }

  for (int c = 0; c < 2; c++)   // colours
    for (int p = 0; p < 6; p++) // pieces
      printf("pieces[%d][%d] = 0x%016" PRIX64 "\n", c, p, pieces[c][p]);
  // prix64 is a platform specific formatting macro,
  return 0;
}
