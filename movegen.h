#ifndef MOVEGEN_H
#define MOVEGEN_H

#include "board.h"
#include "types.h"
#include <stdint.h>

typedef uint16_t Move;
#define MOVE(from, to, flags) ((Move)((from) | ((to) << 6) | ((flags) << 12)))
#define FROM(m) ((m) & 63)
#define TO(m) (((m) >> 6) & 63)
#define FLAGS(m) ((m) >> 12)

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

typedef struct {
  Move moves[256];
  int count;
} MoveList;

/** Update castling rights after a move from one square to another. */
uint8_t castle_rights_after_move(uint8_t rights, int from, int to);

/** Generate pseudo-legal moves for the side to move. */
void generate_moves(const Boardstate *pos, MoveList *list);

void generate_legal(const Boardstate *pos, MoveList *out);

void make_move(Boardstate *pos, Move m);

void init_castle_mask(void);

int is_square_attacked(const Boardstate *pos, int sq,
                       int by); // might be unneeded
#endif
