#ifndef MOVEGEN_H
#define MOVEGEN_H

#include <stdint.h>
#include "types.h"

typedef uint16_t Move;
#define MOVE(from, to, flags) ((Move)((from) | ((to) << 6) | ((flags) << 12)))
#define FROM(m) ((m) & 63)
#define TO(m) (((m) >> 6) & 63)
#define FLAGS(m) ((m) >> 12)

#define NO_EP 64

enum { WK = 1, WQ = 2, BK = 4, BQ = 8 };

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

typedef struct {
	Bitboard pieces[2][6];
	Bitboard occupied[2];
	Bitboard all;
	uint8_t side;
	uint8_t en_passant_square;
	uint8_t castle;
	int halfmove, fullmove;
} Boardstate;

/** Update castling rights after a move from one square to another. */
uint8_t castle_rights_after_move(uint8_t rights, int from, int to);

/** Generate pseudo-legal moves for the side to move. */
void generate_moves(const Boardstate *pos, MoveList *list);

#endif