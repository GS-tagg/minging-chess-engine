#include "attacks.h"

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

/**
 * Returns a bitboard containing all possible knight moves.
 * Does not check whether move is valid, only include bounds checking
 *
 *@param b the bitboard of knights
 */

Bitboard knight_targets(uint64_t b) {
  // the moves represented as a series of bitshifts
  return ((b << 17) & ~COLUMN_A) | ((b << 15) & ~COLUMN_H) |
         ((b << 10) & ~(COLUMN_A | COLUMN_B)) |
         ((b << 6) & ~(COLUMN_G | COLUMN_H)) |
         ((b >> 6) & ~(COLUMN_A | COLUMN_B)) |
         ((b >> 10) & ~(COLUMN_G | COLUMN_H)) | ((b >> 15) & ~COLUMN_A) |
         ((b >> 17) & ~COLUMN_H);
}

/**
 * Returns a bitboard containing all possible knight moves.
 * Does not check whether move is valid, only include bounds checking
 *
 *@param b the bitboard of knights
 */

Bitboard knight_targets(uint64_t b) {
  // the moves represented as a series of bitshifts
  return ((b << 17) & ~COLUMN_A) | ((b << 15) & ~COLUMN_H) |
         ((b << 10) & ~(COLUMN_A | COLUMN_B)) |
         ((b << 6) & ~(COLUMN_G | COLUMN_H)) |
         ((b >> 6) & ~(COLUMN_A | COLUMN_B)) |
         ((b >> 10) & ~(COLUMN_G | COLUMN_H)) | ((b >> 15) & ~COLUMN_A) |
         ((b >> 17) & ~COLUMN_H);
}

/**
 * Returns a bitboard containing all possible knight moves.
 * Does not check whether move is valid, only include bounds checking
 *
 *@param b the bitboard of knights
 */

Bitboard knight_targets(uint64_t b) {
  // the moves represented as a series of bitshifts
  return ((b << 17) & ~COLUMN_A) | ((b << 15) & ~COLUMN_H) |
         ((b << 10) & ~(COLUMN_A | COLUMN_B)) |
         ((b << 6) & ~(COLUMN_G | COLUMN_H)) |
         ((b >> 6) & ~(COLUMN_A | COLUMN_B)) |
         ((b >> 10) & ~(COLUMN_G | COLUMN_H)) | ((b >> 15) & ~COLUMN_A) |
         ((b >> 17) & ~COLUMN_H);
}
