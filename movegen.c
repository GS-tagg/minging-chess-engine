#include "attacks.h"
#include "board.h"
#include "types.h"
#include <filesystem>
#include <stdbool.h>
#include <stdint.h>

typedef uint16_t Move;
#define MOVE(from, to, flags) ((Move)((from) | ((to) << 6) | ((flags) << 12)))
#define FROM(m) ((m) & 63)
#define TO(m) (((m) >> 6) & 63)
#define FLAGS(m) ((m) >> 12)

// VVV flags

enum {
  QUIET = 0,
  DOUBLE_PUSH = 1,
  KING_CASTLE = 2,
  QUEEN_CASTLE = 3,
  CAPTURE = 4,
  EP_CAPTURE = 5,
  PROMO_N = 8,
  PROMO_B = 9,
  PROMO_R = 10,
  PROMO_Q = 11, // + 4 for capture
};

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
// inline for performance, doesnt check for out of bounds
static inline void add_move(MoveList *list, int from, int to, int flags) {
  list->moves[list->count++] = MOVE(from, to, flags);
}

// TODO: migrate multiple uint8_t together. side 1b, ep_sq 6b
typedef struct {
  Bitboard pieces[2][6];    // every bitboard
  Bitboard occupied[2];     // all white pieces, and all place pieces
  Bitboard all;             // global occupancy
  int8_t side;              // the side moving
  int8_t en_passant_square; // pretty descriptive
  enum { WK = 1, WQ = 2, BK = 4, BQ = 8 }; // queenside or kingside rook
  uint8_t castle; // could be squished smaller but that would overcomplicate
  int halfmove, fullmove; // halfmove is one thing, 'e5pe6' but a fullmove is
                          // both sides moves together, stupid distinction
} Boardstate;

// turns the attacked pieces into a series of moves to go into movelist
static void emit(const Boardstate *pos, MoveList *list, int from,
                 Bitboard targets) {
  Bitboard enemy =
      pos->occupied[!pos->side]; // -> accesses a member variable from a struct
                                 // instead of doing (*pos).side, different
                                 // syntax to other languages bc i like this
  while (targets) {
    int to = pop_lsb(&targets);
    add_move(list, from, to, ((1ULL << to) & enemy) ? CAPTURE : QUIET);
  }
}

int generate_moves(const Boardstate *pos, MoveList *list) {}
