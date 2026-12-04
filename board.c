#include "board.h"
#include "types.h"
#include <ctype.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// board initialisation
// im using bitboards because it means that i can do operations on the entire
// chunk of memory at once, instead of iterating through an array
Bitboard pieces[2][6] = {0};

/**
 * Adds a piece to a player's bitboard.
 *
 * @param pos   The gamestate
 * @param colour Player colour (WHITE or BLACK).
 * @param piece Piece type (PAWN through KING).
 * @param sq    Board square (0-63).
 */
void add_piece(Boardstate *pos, int colour, int piece, int sq) {
  Bitboard bit = 1ULL << sq;
  pos->pieces[colour][piece] |= bit;
  pos->occupied[colour] |= bit;
  pos->all |= bit;
}

/**
 * Removes a piece from a given bitboard
 *
 * @param pos   The gamestate
 * @param colour Player colour (WHITE or BLACK).
 * @param piece Piece type (PAWN through KING).
 * @param sq    Board square (0-63).
 */
void remove_piece(Boardstate *pos, int colour, int piece, int sq) {
  Bitboard bit = 1ULL << sq;
  pos->pieces[colour][piece] &= ~bit;
  pos->occupied[colour] &= ~bit;
  pos->all &= ~bit;
}
/**
 *Gets the piece on a given square
 * @param sq Board square (0-63)
 */
int piece_on(const Boardstate *pos, int sq) {
  Bitboard mask = 1ULL << sq;
  for (int c = 0; c < 2; c++)
    for (int p = 0; p < 6; p++)
      if (pos->pieces[c][p] & mask)
        return p;
  return -1;
}

/**
 * Converts a FEN notation string to a board state
 *
 * @param pos The board state to fill in.
 * @param fenboard The imported Fen string.
 */
int from_fen(Boardstate *pos, const char *fenboard) {
  int sq = 0;                  // square number, zero based
  memset(pos, 0, sizeof *pos); // clears board within board
  // VVVnew
  pos->ep_square = NO_EP;
  pos->side = WHITE;
  pos->fullmove = 1;
  int rest = strlen(fenboard); // index where the fields after placement start
  int temp = strlen(fenboard);
  for (int i = 0; i < temp; i++) {
    // uppercase white else black
    char c = fenboard[i];

    if (c == ' ') {
      rest = i;
      break; // end of the piece placement in fen
    }
    if (c == '/')
      continue; // dont need so iterate any more

    if (c >= '1' && c <= '8') {
      sq += c - '0';
      if (sq > 64)
        return 1;
      continue;
    }

    if (!isalpha((unsigned char)c))
      return 1; // unknown character

    int colour = isupper((unsigned char)c) ? WHITE : BLACK;
    int piece;
    switch (tolower((unsigned char)c)) {
    case 'k':
      piece = KING;
      break;
    case 'q':
      piece = QUEEN;
      break;
    case 'b':
      piece = BISHOP;
      break;
    case 'n':
      piece = KNIGHT;
      break;
    case 'r':
      piece = ROOK;
      break;
    case 'p':
      piece = PAWN;
      break;
    default:
      return 1;
    }
    // ^56 places it where fen expects bc fen is a8 based(fuck you)
    if (sq > 63)
      return 1;
    add_piece(pos, colour, piece, sq ^ 56);
    sq++;
  }

  if (sq != 64) // are all squares done?
    return 1;

  // exactly one king per side, movegen pops the king once
  if (__builtin_popcountll(pos->pieces[WHITE][KING]) != 1 ||
      __builtin_popcountll(pos->pieces[BLACK][KING]) != 1)
    return 1;
  // side to move, castling rights, en passant square, move counters.
  // these are optional so a placement-only fen still loads
  if (rest < (int)strlen(fenboard)) {
    char side[2], castle[5], ep[3];
    int half = 0, full = 1;
    int n = sscanf(fenboard + rest, " %1s %4s %2s %d %d", side, castle, ep,
                   &half, &full); // sscanf reads a formatted piece string
    if (n < 3)
      return 1;

    if (side[0] == 'w')
      pos->side = WHITE;
    else if (side[0] == 'b')
      pos->side = BLACK;
    else
      return 1;

    for (const char *k = castle; *k; k++) {
      switch (*k) {
      case 'K':
        pos->castling |= WK;
        break;
      case 'Q':
        pos->castling |= WQ;
        break;
      case 'k':
        pos->castling |= BK;
        break;
      case 'q':
        pos->castling |= BQ;
        break;
      case '-':
        break;
      default:
        return 1;
      }
    }

    if (ep[0] != '-') {
      int file = ep[0] - 'a', rank = ep[1] - '1';
      if (file < 0 || file > 7 || rank < 0 || rank > 7)
        return 1;
      pos->ep_square = rank * 8 + file; // a1 = 0, so no ^56 here
    }

    if (n >= 4)
      pos->halfmove = half;
    if (n >= 5)
      pos->fullmove = full;
  }

  // fill the cached occupancy bitboards
  for (int p = 0; p < 6; p++) {
    pos->occupied[WHITE] |= pos->pieces[WHITE][p];
    pos->occupied[BLACK] |= pos->pieces[BLACK][p];
  }
  pos->all = pos->occupied[WHITE] | pos->occupied[BLACK];

  return 0;
}
/**
 * Returns the board state using FEN notation
 *
 * @param pos The board state to convert.
 */
const char *to_fen(const Boardstate *pos) {
  int pointer = 0;
  const char piece_chars[] = "pnbrqk"; // pieces
  static char fen[128]; // 128 is larger than the max fen size, i sstatic to
                        // make compiler stfu
  for (int row = 7; row >= 0; row--) { // column
    int empty = 0;

    for (int col = 0; col < 8; col++) {
      int sq = row * 8 + col;
      // feel like this should be its own function
      int piece = piece_on(pos, sq);

      if (piece == -1) {
        empty++;
        continue;
      }
      int colour = ((pos->pieces[WHITE][piece] >> sq) & 1) ? WHITE : BLACK;

      if (empty) {
        fen[pointer++] = '0' + empty;
        empty = 0;
      }
      char c = piece_chars[piece];
      fen[pointer++] = colour == WHITE ? toupper(c) : c;
    }
    if (empty)
      fen[pointer++] = '0' + empty;

    if (row > 0)
      fen[pointer++] = '/';
  }

  // side to move, castling rights, en passant square, move counters, brain
  // hurty
  fen[pointer++] = ' ';
  fen[pointer++] = pos->side == WHITE ? 'w' : 'b';
  fen[pointer++] = ' ';

  if (pos->castling) {
    if (pos->castling & WK)
      fen[pointer++] = 'K';
    if (pos->castling & WQ)
      fen[pointer++] = 'Q';
    if (pos->castling & BK)
      fen[pointer++] = 'k';
    if (pos->castling & BQ)
      fen[pointer++] = 'q';
  } else {
    fen[pointer++] = '-';
  }
  fen[pointer++] = ' ';

  if (pos->ep_square == NO_EP) {
    fen[pointer++] = '-';
  } else {
    fen[pointer++] = 'a' + (pos->ep_square % 8);
    fen[pointer++] = '1' + (pos->ep_square / 8);
  }

  pointer += sprintf(fen + pointer, " %d %d", pos->halfmove, pos->fullmove);

  fen[pointer] = '\0';
  return fen;
}
