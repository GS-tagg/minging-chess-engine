#include "attacks.h"
#include "board.h"
#include "types.h"
#include <stdbool.h>
#include <stdint.h>

// maximum moves (that i found on google) is 218 so this is a buffer more than
// that
typedef struct {
  uint16_t moves[256];
  /*
    this uint16 is broken up into the following:
    bit 1-6: piece origin
    bit 7-12: piece goal
    bit 13-16: is castle or promotion
   */
  int count;
} MoveList;

typedef struct {
  Bitboard pieces[2][6];    // every bitboard
  Bitboard occupied[2];     // all white pieces, and all place pieces
  Bitboard all;             // global occupancy
  bool side;                // the side moving
  int8_t en_passant_square; // pretty descriptive
  enum { WK = 1, WQ = 2, BK = 4, BQ = 8 }; // queenside or kingside rook
  uint8_t castle; // could be squished smaller but that would overcomplicate
  int halfmove, fullmove; // halfmove is one thing, 'e5pe6' but a fullmove is
                          // both sides moves together, stupid distinction
} Boardstate;

typedef uint16_t Move;
#define MOVE(from, to, flags) ((Move)((from) | ((to) << 6) | ((flags) << 12)))
#define FROM(m) ((m) & 63)
#define TO(m) (((m) >> 6) & 63)
#define FLAGS(m) ((m) >> 12)

/* int is_square_attacked(int sq, Bitboard occ){ */
/*     // attacked if any of these overlap with real enemy pieces */
/*     rook_from(sq, occ) & (enemy_rooks | enemy_queens) bishop_from(sq, occ) &
 */
/*     (enemy_bishops | enemy_queens) knight_from(sq) & */
/*     enemy_knights king_from(sq) & enemy_king pawn_attacks(1ULL << sq, us) &
 */
/*     enemy_pawns} */
