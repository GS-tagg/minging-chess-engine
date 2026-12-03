#include "attacks.h"
#include "types.h"
#include <stdbool.h>
#include <stdint.h>

typedef uint16_t Move;
#define MOVE(from, to, flags) ((Move)((from) | ((to) << 6) | ((flags) << 12)))
#define FROM(m) ((m) & 63)
#define TO(m) (((m) >> 6) & 63)
#define FLAGS(m) ((m) >> 12)

#define NO_EP 64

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
  PROMO_Q = 11,
};

// maximum moves (that i found on google) is 218 so this is a buffer more than
// that
typedef struct {
  uint16_t moves[256];
  /*
    this uint16 is broken up into the following:
    bit 1-6: piece origin
    bit 7-12: piece goal
    bit 13-16: is castle or promotion enum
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

static void add_promotions(MoveList *list, int from, int to, int capture) {
  for (int f = PROMO_N; f <= PROMO_Q; f++)
    add_move(list, from, to, f + (capture ? 4 : 0));
}

int is_square_attacked(const Boardstate *pos, int sq, int by) {
  Bitboard bit = 1ULL << sq;
  const Bitboard *p = pos->pieces[by];
  // checks through every bitboatd
  return (pawn_attacks(bit, !by) & p[PAWN]) || (knight_from(sq) & p[KNIGHT]) ||
         (king_from(sq) & p[KING]) ||
         (rook_from(sq, pos->all) & (p[ROOK] | p[QUEEN])) ||
         (bishop_from(sq, pos->all) & (p[BISHOP] | p[QUEEN]));
}

void generate_moves(const Boardstate *pos, MoveList *list) {
  int us = pos->side; // WHITE (0) or BLACK (1)
  int them = !us;     // the opponent

  // might be overly verbose, or not follow dry principles but it works

  // kings
  Bitboard king = pos->pieces[us][KING];
  int from = pop_lsb(&king);
  emit(pos, list, from, king_from(from) & ~pos->occupied[us]);
  // knights
  Bitboard knights = pos->pieces[us][KNIGHT];
  while (knights) {
    int from = pop_lsb(&knights);
    emit(pos, list, from, knight_from(from) & ~pos->occupied[us]);
  }
  // rooks
  Bitboard rooks = pos->pieces[us][ROOK];
  while (rooks) {
    int from = pop_lsb(&rooks);
    emit(pos, list, from, rook_from(from, pos->all) & ~pos->occupied[us]);
  }
  // bishops
  Bitboard bishops = pos->pieces[us][BISHOP];
  while (bishops) {
    int from = pop_lsb(&bishops);
    emit(pos, list, from, bishop_from(from, pos->all) & ~pos->occupied[us]);
  }
  // queens
  Bitboard queens = pos->pieces[us][QUEEN];
  while (queens) {
    int from = pop_lsb(&queens);
    emit(pos, list, from, queen_from(from, pos->all) & ~pos->occupied[us]);
  }
  // pawns

  Bitboard pawns = pos->pieces[us][PAWN];
  Bitboard empty = ~pos->all;
  Bitboard promo_rank = (us == WHITE) ? ROW_8 : ROW_1;
  int up = (us == WHITE) ? 8 : -8;

  Bitboard single, dbl;

  if (us == WHITE) {
    single = (pawns << 8) & empty;
    dbl = ((single & ROW_3) << 8) & empty; // computed before popping
    up = 8;
    promo_rank = ROW_8;
  } else {
    single = (pawns >> 8) & empty;
    dbl = ((single & ROW_6) >> 8) & empty;
    up = -8;
    promo_rank = ROW_1;
  }
  while (single) {
    int to = pop_lsb(&single), from = to - up;
    if ((1ULL << to) & promo_rank)
      add_promotions(list, from, to, 0);
    else
      add_move(list, from, to, QUIET);
  }
  while (dbl) {
    int to = pop_lsb(&dbl);
    add_move(list, to - 2 * up, to, DOUBLE_PUSH);
  }
  while (pawns) {
    int from = pop_lsb(&pawns);
    Bitboard atk = pawn_attacks(1ULL << from, us);
    Bitboard caps = atk & pos->occupied[them];
    while (caps) {
      int to = pop_lsb(&caps);
      if ((1ULL << to) & promo_rank)
        add_promotions(list, from, to, 1);
      else
        add_move(list, from, to, CAPTURE);
    }
    // en passant this is ugly
    if (pos->en_passant_square != NO_EP &&
        (atk & (1ULL << pos->en_passant_square)))
      add_move(list, from, pos->en_passant_square, EP_CAPTURE);
  }
}
