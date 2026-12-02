#ifndef BOARD_H
#define BOARD_H

#include "types.h" // Bitboard typedef, WHITE/BLACK, PAWN..KING, COLUMN_* (see below)

extern Bitboard pieces[2][6];

/**
 * Adds a piece to a player's bitboard.
 *
 * @param colour Player colour (WHITE or BLACK).
 * @param piece  Piece type (PAWN through KING).
 * @param sq     Board square (0-63).
 */
void add_piece(int colour, int piece, int sq);

/**
 * Removes a piece from a player's bitboard.
 *
 * @param colour Player colour (WHITE or BLACK).
 * @param piece  Piece type (PAWN through KING).
 * @param sq     Board square (0-63).
 */
void remove_piece(int colour, int piece, int sq);

/**
 * Gets the piece on a given square.
 *
 * @param sq     Board square (0-63).
 * @param colour Out parameter, set to the piece's colour if one is found.
 * @return       The piece type, or -1 if the square is empty.
 */
int getpiece(int sq, int *colour);

/**
 * Converts a FEN string to a board state.
 *
 * @param fenboard The FEN string (only the piece placement field is read).
 * @return         0 on success, 1 if the FEN is invalid.
 */
int from_fen(const char *fenboard);

/** Returns the board state as a FEN piece placement string (static buffer). */
const char *to_fen(void);

#endif
