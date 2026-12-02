#ifndef ATTACKS_H
#define ATTACKS_H

// this header is here to allow other c files to touch the functions in
// attacks.c
#include <stdint.h>

typedef uint64_t Bitboard; // done for readability

enum { WHITE, BLACK };

#define COLUMN_A 0x0101010101010101ULL
#define COLUMN_B (COLUMN_A << 1)
#define COLUMN_G (COLUMN_A << 6)
#define COLUMN_H (COLUMN_A << 7)
#define ROW_3 (0xFFULL << 16)
#define ROW_6 (0xFFULL << 40)

// excessive for small personal projects but i started early and im not stopping


/**
 * Returns a bitboard containing all possible pawn attacks.
 * Does not check whether move is valid, only include bounds checking
 *
 * @param b The bitboard of pawns
 * @param colour The colour of the pieces being calculated
 */
Bitboard pawn_attacks(Bitboard pawns, int colour);

/**
 * Returns a bitboard containing all possible pawn advances.
 * Does not check whether move is valid, only include bounds checking
 *
 * @param b The bitboard of pawns
 * @param empty Every empty square on the board (empty is true)
 * @param colour The colour of the pieces being moved
 */
Bitboard pawn_pushes(Bitboard pawns, Bitboard empty, int colour);
#endif
