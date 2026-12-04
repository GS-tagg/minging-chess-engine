#ifndef BOARD_H
#define BOARD_H

#include "types.h" // Bitboard typedef, WHITE/BLACK, PAWN..KING, COLUMN_* (see below)

extern Bitboard pieces[2][6];

// castling right bits
enum { WK = 1, WQ = 2, BK = 4, BQ = 8 };

#define NO_EP 64 // no en passant square (valid squares are 0-63)

typedef struct {
  Bitboard pieces[2][6];
  Bitboard occupied[2]; // all white pieces, all black pieces
  Bitboard all;         // occupied[WHITE] | occupied[BLACK]
  uint8_t side;         // WHITE or BLACK
  uint8_t castling;     // WK | WQ | BK | BQ bits
  uint8_t ep_square;    // NO_EP when unavailable
  int8_t board[64];     // piece type on each square, -1 if empty
  int halfmove, fullmove;
} Boardstate;

/**
 * Adds a piece to a player's bitboard.
 *
 * @param *pos   The State of the Board
 * @param colour Player colour (WHITE or BLACK).
 * @param piece  Piece type (PAWN through KING).
 * @param sq     Board square (0-63).
 */
void add_piece(Boardstate *pos, int colour, int piece, int sq);

/**
 * Removes a piece from a player's bitboard.
 *
 * @param *pos   The State of the Board
 * @param colour Player colour (WHITE or BLACK).
 * @param piece  Piece type (PAWN through KING).
 * @param sq     Board square (0-63).
 */
void remove_piece(Boardstate *pos, int colour, int piece, int sq);

/**
 * Gets the piece on a given square.
 *
 * @param *pos   The State of the Board
 * @param sq     Board square (0-63).
 * @param colour Out parameter, set to the piece's colour if one is found.
 * @return       The piece type, or -1 if the square is empty.
 */
int piece_on(const Boardstate *pos, int sq); // piece type on sq

/**
 * Converts a FEN string to a board state.
 *
 * @param *pos   The State of the Board
 * @param fenboard The FEN string (only the piece placement field is read).
 * @return         0 on success, 1 if the FEN is invalid.
 */
int from_fen(Boardstate *pos, const char *fen);

/** Returns the board state as a FEN piece placement string (static buffer). */
const char *to_fen(const Boardstate *pos);

int getpiece(const Boardstate *pos, int sq, int *colour);

#endif
