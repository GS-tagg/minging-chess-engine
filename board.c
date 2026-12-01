#include <ctype.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// board initialisation
// im using bitboards because it means that i can do operations on the entire
// chunk of memory at once, instead of iterating through an array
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
 *Gets the piece on a given square
 * @param sq Board square (0-63)
 */
int getpiece(int sq, int *colour) {
  uint64_t mask = 1ULL << sq;

  for (int c = 0; c < 2; c++) {
    for (int p = 0; p < 6; p++) {
      if (pieces[c][p] & mask) {
        *colour = c;
        return p;
      }
    }
  }
  return -1;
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
const char *to_fen(void) {
  int pointer = 0;
  const char piece_chars[] = "pnbrqk"; // pieces
  static char fen[128]; // 128 is larger than the max fen size, i sstatic to
                        // make compiler stfu
  for (int row = 7; row >= 0; row--) { // column
    int empty = 0;

    for (int col = 0; col < 8; col++) {
      int sq = row * 8 + col;
      int colour;
      int piece = getpiece(sq, &colour);

      if (piece == -1) {
        empty++;
        continue;
      }

      if (empty) {
        fen[pointer++] = '0' + empty;
        empty = 0;
      }
      char c = piece_chars[piece];
      fen[pointer++] = colour == WHITE ? toupper(c) : c;
    }
    if (empty)
      fen[pointer++] = '0' + empty;

    if (row > 0)
      fen[pointer++] = '/';
  }
  fen[pointer] = '\0';
  return fen;
}

// essentially an out of bounds check, i dont know if shifting it like this is
// more efficient but it took less time to write
#define COLUMN_A 0x0101010101010101ULL
#define COLUMN_B (COLUMN_A << 1)
#define COLUMN_G (COLUMN_A << 6)
#define COLUMN_H (COLUMN_A << 7)

/**
 * Returns a bitboard containing all possible knight moves.
 * Does not check whether move is valid, only include bounds checking
 *
 *@param b the bitboard of knights
 */

uint64_t knight_targets(uint64_t b) {
  // the moves represented as a series of bitshifts
  return ((b << 17) & ~COLUMN_A) | ((b << 15) & ~COLUMN_H) |
         ((b << 10) & ~(COLUMN_A | COLUMN_B)) |
         ((b << 6) & ~(COLUMN_G | COLUMN_H)) |
         ((b >> 6) & ~(COLUMN_A | COLUMN_B)) |
         ((b >> 10) & ~(COLUMN_G | COLUMN_H)) | ((b >> 15) & ~COLUMN_A) |
         ((b >> 17) & ~COLUMN_H);
}
/* uint64_t moves = knight_targets(pieces[WHITE][KNIGHT]) & ~own_occupied; */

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
  // prix64 is a platform specific formatting macro

  printf("%s\n", to_fen());
  return 0;
}
