#include "attacks.h"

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
 * Returns a bitboard containing all possible king moves.
 * Does not check whether move is valid, only include bounds checking
 *
 *@param b the bitboard of the king
 */

Bitboard king_targets(uint64_t b) {
  // the moves represented as a series of bitshifts
  // kept as different bitboards to improve readability, compiler probably
  // optimises to a single variable  anyway
  Bitboard horizontal = ((b << 1) & ~COLUMN_A) | ((b >> 1) & ~COLUMN_H);
  Bitboard verticals = (b << 8) | (b >> 8);
  Bitboard diagonals = horizontal | (horizontal << 8) | (horizontal >> 8);

  return horizontal | verticals | diagonals;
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
