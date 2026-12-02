#include "attacks.h"
/*
This file does not cover the individual pieces and how they attack.
Instead they aid in things like detecting vulnerabilities in a position or wtv.
This is also useful in determining things like:
'is my king under check or checkmate?'
 */

// these are never dependant on any enemy pieces so can be precomputed in
// init_attacks and applied regardless of gamestate
Bitboard KNIGHT_TABLE[64];
Bitboard KING_TABLE[64];

Bitboard knight_targets(Bitboard b) {
  // the moves represented as a series of bitshifts
  return ((b << 17) & ~COLUMN_A) | ((b << 15) & ~COLUMN_H) |
         ((b << 10) & ~(COLUMN_A | COLUMN_B)) |
         ((b << 6) & ~(COLUMN_G | COLUMN_H)) |
         ((b >> 6) & ~(COLUMN_A | COLUMN_B)) |
         ((b >> 10) & ~(COLUMN_G | COLUMN_H)) | ((b >> 15) & ~COLUMN_A) |
         ((b >> 17) & ~COLUMN_H);
}

Bitboard king_targets(Bitboard b) {
  // the moves represented as a series of bitshifts
  // kept as different bitboards to improve readability, compiler probably
  // optimises to a single variable anyway
  // TODO: CHECK THIS
  Bitboard horizontal = ((b << 1) & ~COLUMN_A) | ((b >> 1) & ~COLUMN_H);
  Bitboard verticals = (b << 8) | (b >> 8);
  Bitboard diagonals = horizontal | (horizontal << 8) | (horizontal >> 8);

  return horizontal | verticals | diagonals;
}

Bitboard pawn_attacks(Bitboard b, int colour) {
  // the moves represented as a series of bitshifts
  // TODO: implement en passant here
  if (colour == WHITE)
    return ((b << 9) & ~COLUMN_A) | ((b << 7) & ~COLUMN_H);
  return ((b >> 9) & ~COLUMN_H) | ((b >> 7) & ~COLUMN_A);
}

Bitboard pawn_pushes(Bitboard b, Bitboard empty, int colour) {
  // the moves represented as a series of bitshifts
  if (colour == WHITE) {
    Bitboard one = (b << 8) & empty;
    return one | (((one & ROW_3) << 8) & empty);
  }
  Bitboard one = (b >> 8) & empty;
  return one | (((one & ROW_6) >> 8) & empty);
}

// direction
enum { N, S, E, W, NE, NW, SE, SW };

/**
 * returns a bitboard that has bee 'slided' in one direction
 *
 * @param b The bitboard of pieces
 * @param dir The Direction to step the board in
 * @return The bitboard with every piece moved one square
 */
static Bitboard step(Bitboard b, int dir) {
  switch (dir) {
  case N:
    return b << 8;
  case S:
    return b >> 8;
  case E:
    return (b << 1) & ~COLUMN_A;
  case W:
    return (b >> 1) & ~COLUMN_H;
  case NE:
    return (b << 9) & ~COLUMN_A;
  case NW:
    return (b << 7) & ~COLUMN_H;
  case SE:
    return (b >> 7) & ~COLUMN_A;
  default:
    return (b >> 9) & ~COLUMN_H; // SW
  }
}
/**
 * Casts a ray, similar to raymarching, just in the bitboard form
 * This marches a ray from a point until it meets an occupied square, at which
 * point it stops, all steps are attacks
 * TODO: move this to a single mask made once as startup
 *
 * @param pieces The bitboard of the pieces being stepped
 * @param occupied The bitboard of all occupied squares
 * @param dir The direction the ray is being cast in (cardinal & intercardinal)
 * @return The bitboard of every square the ray reaches in `dir`, including the
 *         first occupied square it hits (a possible capture), but nothing
 *         past it. The starting squares are not included.
 */
static Bitboard ray(Bitboard pieces, Bitboard occupied, int dir) {
  Bitboard attacks = 0, wave = pieces;
  while ((wave = step(wave, dir)) != 0) {
    attacks |= wave;
    wave &= ~occupied;
  }
  return attacks;
}

Bitboard rook_targets(Bitboard b, Bitboard occ) {
  return ray(b, occ, N) | ray(b, occ, S) | ray(b, occ, E) | ray(b, occ, W);
}

Bitboard bishop_targets(Bitboard b, Bitboard occ) {
  return ray(b, occ, NE) | ray(b, occ, NW) | ray(b, occ, SE) | ray(b, occ, SW);
}

Bitboard queen_targets(Bitboard b, Bitboard occ) {
  return rook_targets(b, occ) |
         bishop_targets(b, occ); // reusing the rook & bishop
}

/**
 * Precomputes the king and knights moves, as they never change due to other
 * pieces
 */
void init_attacks(void) {
  for (int s = 0; s < 64; s++) {
    KNIGHT_TABLE[s] = knight_targets(1ULL << s);
    KING_TABLE[s] = king_targets(1ULL << s);
  }
}

Bitboard knight_from(int sq) { return KNIGHT_TABLE[sq]; }

Bitboard king_from(int sq) { return KING_TABLE[sq]; }

Bitboard rook_from(int sq, Bitboard occ) {
  return rook_targets(1ULL << sq, occ);
}

Bitboard bishop_from(int sq, Bitboard occ) {
  return bishop_targets(1ULL << sq, occ);
}

Bitboard queen_from(int sq, Bitboard occ) {
  return queen_targets(1ULL << sq, occ);
}
