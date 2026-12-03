#ifndef ATTACKS_H
#define ATTACKS_H

// this header is here to allow other c files to touch the functions in
// attacks.c
#include <stdint.h>
#include "types.h"


// excessive commenting for small personal projects but i started early and im not stopping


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

/** Fills the knight and king lookup tables. Call once at startup. */
void init_attacks(void);

/**
 * Returns the squares a knight on `sq` attacks.
 *
 * @param sq Square index (a1 = 0 .. h8 = 63)
 * @return   Bitboard of attacked squares (includes squares holding your own pieces)
 */
Bitboard knight_from(int sq);

/**
 * Returns the squares a king on `sq` attacks.
 *
 * @param sq Square index (a1 = 0 .. h8 = 63)
 * @return   Bitboard of attacked squares (includes squares holding your own pieces)
 */
Bitboard king_from(int sq);

/**
 * Returns the squares attacked by a single piece
 *
 * @param sq  Square index (a1 = 0 .. h8 = 63)
 * @param occ Bitboard of all occupied squares (blockers)
 * @return    Bitboard of attacked squares, including the first blocker in each
 * direction
 */
Bitboard rook_from(int sq, Bitboard occ);

/** @copydoc rook_from */
Bitboard bishop_from(int sq, Bitboard occ);

/** @copydoc rook_from */
Bitboard queen_from(int sq, Bitboard occ);

/** Returns the index of the lowest bit and removes it, does not test for nonzero bitboards */
static inline int pop_lsb(Bitboard *b) {
  int sq = __builtin_ctzll(*b);
  *b &= *b - 1;
  return sq;
}

#endif
