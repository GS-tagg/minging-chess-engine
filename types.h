#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

/**
 * A set of squares, one bit per square.
 * Square index: a1 = 0, b1 = 1, ... h1 = 7, a2 = 8, ... h8 = 63
 */
typedef uint64_t Bitboard;

// colours, used as the first index of the pieces array
enum { WHITE, BLACK };

// piece types, used as the second index of the pieces array
enum { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING };

// columns (files). Used to mask off squares that a shift would wrap around the
// edge of the board onto.
#define COLUMN_A 0x0101010101010101ULL
#define COLUMN_B (COLUMN_A << 1)
#define COLUMN_C (COLUMN_A << 2)
#define COLUMN_D (COLUMN_A << 3)
#define COLUMN_E (COLUMN_A << 4)
#define COLUMN_F (COLUMN_A << 5)
#define COLUMN_G (COLUMN_A << 6)
#define COLUMN_H (COLUMN_A << 7)

// rows (ranks). ROW_1 is white's back rank, ROW_8 is black's.
#define ROW_1 0xFFULL
#define ROW_2 (ROW_1 << 8)
#define ROW_3 (ROW_1 << 16)
#define ROW_4 (ROW_1 << 24)
#define ROW_5 (ROW_1 << 32)
#define ROW_6 (ROW_1 << 40)
#define ROW_7 (ROW_1 << 48)
#define ROW_8 (ROW_1 << 56)

#endif
