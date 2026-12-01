#include "attacks.h"
/*
This file does not cover the individual pieces and how they attack.
Instead they aid in things like detecting vulnerabilities in a position or wtv.
This is also useful in determining things like:
'is my king under check or checkmate?'


 */

/**
 * Returns a bitboard containing all possible knight moves.
 * Does not check whether move is valid, only include bounds checking
 *
 *@param b The bitboard of knights
 */

Bitboard knight_targets(Bitboard b) {
  // the moves represented as a series of bitshifts
  return ((b << 17) & ~COLUMN_A) | ((b << 15) & ~COLUMN_H) |
         ((b << 10) & ~(COLUMN_A | COLUMN_B)) |
         ((b << 6) & ~(COLUMN_G | COLUMN_H)) |
         ((b >> 6) & ~(COLUMN_A | COLUMN_B)) |
         ((b >> 10) & ~(COLUMN_G | COLUMN_H)) | ((b >> 15) & ~COLUMN_A) |
         ((b >> 17) & ~COLUMN_H);
}

/**
 * Returns a bitboard containing all possible king moves.
 * Does not check whether move is valid, only include bounds checking
 *
 * @param b The bitboard of the king
 */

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

/**
 * Returns a bitboard containing all possible pawn attacks.
 * Does not check whether move is valid, only include bounds checking
 *
 * @param b The bitboard of pawns
 * @param colour The colour of the pieces being calculated
 */

Bitboard pawn_attacks(Bitboard b, int colour) {
  // the moves represented as a series of bitshifts
  // TODO: implement en passant here
  if (colour == WHITE)
    return ((b << 9) & ~COLUMN_A) | ((b << 7) & ~COLUMN_A);
  return ((b >> 9) & ~COLUMN_A) | ((b >> 7) & ~COLUMN_A);
}

/**
 * Returns a bitboard containing all possible pawn advances.
 * Does not check whether move is valid, only include bounds checking
 *
 * @param b The bitboard of pawns
 * @param empty Every empty square on the board (empty is true)
 * @param colour The colour of the pieces being moved
 */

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
 *
 * @param pieces The bitboard of the pieces being stepped
 * @param occupied The bitboard of all occupied squares
 * @param dir The direction the ray is being cast in (cardinal & intercardinal)
 */
static Bitboard ray(Bitboard pieces, Bitboard occupied, int dir) {
  Bitboard attacks = 0, wave = pieces;
  while ((wave = step(wave, dir)) != 0) {
    attacks |= wave;
    wave &= ~occupied;
  }
  return attacks;
}

/**
 * returns a bitboard that has all rook moves highlighted
 *
 * @param b The bitboard of pieces
 * @param occ The bitboard of occupied spots
 */
Bitboard rook_targets(Bitboard b, Bitboard occ) {
  return ray(b, occ, N) | ray(b, occ, S) | ray(b, occ, E) | ray(b, occ, W);
}

/**
 * returns a bitboard that has all bishop moves highlighted
 *
 * @param b The bitboard of pieces
 * @param occ The bitboard of occupied spots
 */
Bitboard bishop_targets(Bitboard b, Bitboard occ) {
  return ray(b, occ, NE) | ray(b, occ, NW) | ray(b, occ, SE) | ray(b, occ, SW);
}

/**
 * returns a bitboard that has all queen moves highlighted
 *
 * @param b The bitboard of pieces
 * @param occ The bitboard of occupied spots
 */
Bitboard queen_targets(Bitboard b, Bitboard occ) {
  return rook_targets(b, occ) |
         bishop_targets(b, occ); // reusing the rook & bishop
}
