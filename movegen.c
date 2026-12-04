#include "movegen.h"
#include "attacks.h"
#include "board.h"
#include "types.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// inline for performance, doesnt check for out of bounds
static inline void add_move(MoveList *list, int from, int to, int flags) {
  list->moves[list->count++] = MOVE(from, to, flags);
}

// turns the attacked pieces into a series of moves to go into movelist
static void emit(const Boardstate *pos, MoveList *list, int from,
                 Bitboard targets) {
  Bitboard enemy = pos->occupied[!pos->side];
  targets &= ~pos->pieces[!pos->side][KING];
  while (targets) {
    int to = pop_lsb(&targets);
    add_move(list, from, to, ((1ULL << to) & enemy) ? CAPTURE : QUIET);
  }
}

static void add_promotions(MoveList *list, int from, int to, int capture) {
  for (int f = PROMO_N; f <= PROMO_Q; f++)
    add_move(list, from, to, f + (capture ? 4 : 0));
}

int is_square_attacked(const Boardstate *pos, int sq, int by) {
  Bitboard bit = 1ULL << sq;
  const Bitboard *p = pos->pieces[by];
  // checks through every bitboatd
  return (pawn_attacks(bit, !by) & p[PAWN]) || (knight_from(sq) & p[KNIGHT]) ||
         (king_from(sq) & p[KING]) ||
         (rook_from(sq, pos->all) & (p[ROOK] | p[QUEEN])) ||
         (bishop_from(sq, pos->all) & (p[BISHOP] | p[QUEEN]));
}

static uint8_t castle_mask[64];
static bool castle_mask_initialized;

void init_castle_mask(void) {
  for (int i = 0; i < 64; i++)
    castle_mask[i] = 15;
  castle_mask[0] = 15 & ~WQ;         // a1
  castle_mask[7] = 15 & ~WK;         // h1
  castle_mask[4] = 15 & ~(WK | WQ);  // e1
  castle_mask[56] = 15 & ~BQ;        // a8
  castle_mask[63] = 15 & ~BK;        // h8
  castle_mask[60] = 15 & ~(BK | BQ); // e8
  castle_mask_initialized = true;
}

uint8_t castle_rights_after_move(uint8_t rights, int from, int to) {
  if (!castle_mask_initialized)
    init_castle_mask();
  return rights & castle_mask[from] & castle_mask[to];
}

// generates all moves, regardless of legality
void generate_moves(const Boardstate *pos, MoveList *list) {
  list->count = 0;
  int us = pos->side; // WHITE (0) or BLACK (1)
  int them = !us;     // the opponent

  // might be overly verbose, or not follow dry principles but it works

  // kings
  Bitboard king = pos->pieces[us][KING];
  while (king) {
    int from = pop_lsb(&king);
    emit(pos, list, from, king_from(from) & ~pos->occupied[us]);
  }
  // knights
  Bitboard knights = pos->pieces[us][KNIGHT];
  while (knights) {
    int from = pop_lsb(&knights);
    emit(pos, list, from, knight_from(from) & ~pos->occupied[us]);
  }
  // rooks
  Bitboard rooks = pos->pieces[us][ROOK];
  while (rooks) {
    int from = pop_lsb(&rooks);
    emit(pos, list, from, rook_from(from, pos->all) & ~pos->occupied[us]);
  }
  // bishops
  Bitboard bishops = pos->pieces[us][BISHOP];
  while (bishops) {
    int from = pop_lsb(&bishops);
    emit(pos, list, from, bishop_from(from, pos->all) & ~pos->occupied[us]);
  }
  // queens
  Bitboard queens = pos->pieces[us][QUEEN];
  while (queens) {
    int from = pop_lsb(&queens);
    emit(pos, list, from, queen_from(from, pos->all) & ~pos->occupied[us]);
  }
  // pawns

  Bitboard pawns = pos->pieces[us][PAWN];
  Bitboard empty = ~pos->all;
  Bitboard promo_rank = (us == WHITE) ? ROW_8 : ROW_1;
  int up = (us == WHITE) ? 8 : -8;

  Bitboard single, dbl;

  if (us == WHITE) {
    single = (pawns << 8) & empty;
    dbl = ((single & ROW_3) << 8) & empty; // computed before popping
    up = 8;
    promo_rank = ROW_8;
  } else {
    single = (pawns >> 8) & empty;
    dbl = ((single & ROW_6) >> 8) & empty;
    up = -8;
    promo_rank = ROW_1;
  }
  while (single) {
    int to = pop_lsb(&single), from = to - up;
    if ((1ULL << to) & promo_rank)
      add_promotions(list, from, to, 0);
    else
      add_move(list, from, to, QUIET);
  }
  while (dbl) {
    int to = pop_lsb(&dbl);
    add_move(list, to - 2 * up, to, DOUBLE_PUSH);
  }
  while (pawns) {
    int from = pop_lsb(&pawns);
    Bitboard atk = pawn_attacks(1ULL << from, us);
    Bitboard caps = atk & pos->occupied[them] & ~pos->pieces[them][KING];
    while (caps) {
      int to = pop_lsb(&caps);
      if ((1ULL << to) & promo_rank)
        add_promotions(list, from, to, 1);
      else
        add_move(list, from, to, CAPTURE);
    }
    // en passant this is ugly
    if (pos->ep_square != NO_EP && (atk & (1ULL << pos->ep_square)))
      add_move(list, from, pos->ep_square, EP_CAPTURE);
  }
  if (us == WHITE) {
    if ((pos->castling & WK) && !(pos->all & ((1ULL << 5) | (1ULL << 6))) &&
        !is_square_attacked(pos, 4, BLACK) &&
        !is_square_attacked(pos, 5, BLACK) &&
        !is_square_attacked(pos, 6, BLACK))
      add_move(list, 4, 6, KING_CASTLE);

    if ((pos->castling & WQ) &&
        !(pos->all & ((1ULL << 1) | (1ULL << 2) | (1ULL << 3))) &&
        !is_square_attacked(pos, 4, BLACK) &&
        !is_square_attacked(pos, 3, BLACK) &&
        !is_square_attacked(pos, 2, BLACK))
      add_move(list, 4, 2, QUEEN_CASTLE);
  } else {
    if ((pos->castling & BK) && !(pos->all & ((1ULL << 61) | (1ULL << 62))) &&
        !is_square_attacked(pos, 60, WHITE) &&
        !is_square_attacked(pos, 61, WHITE) &&
        !is_square_attacked(pos, 62, WHITE))
      add_move(list, 60, 62, KING_CASTLE);

    if ((pos->castling & BQ) &&
        !(pos->all & ((1ULL << 57) | (1ULL << 58) | (1ULL << 59))) &&
        !is_square_attacked(pos, 60, WHITE) &&
        !is_square_attacked(pos, 59, WHITE) &&
        !is_square_attacked(pos, 58, WHITE))
      add_move(list, 60, 58, QUEEN_CASTLE);
  }
}

void make_move(Boardstate *pos, Move m) {
  int from = FROM(m), to = TO(m), flags = FLAGS(m);
  int us = pos->side, them = !us;
  int piece = piece_on(pos, from);
  if (piece == -1) {
    fprintf(stderr, "no piece on from: %s move %d->%d flags %d\n", to_fen(pos),
            from, to, flags);
    abort();
  }
  if (flags == EP_CAPTURE)
    remove_piece(pos, them, PAWN, us == WHITE ? to - 8 : to + 8);
  else if (flags & 4)
    remove_piece(pos, them, piece_on(pos, to), to);

  remove_piece(pos, us, piece, from);
  if (flags & 8) // promotion: N,B,R,Q = flags & 3
    add_piece(pos, us, (flags & 3) + KNIGHT, to);
  else
    add_piece(pos, us, piece, to);

  if (flags == KING_CASTLE) {
    remove_piece(pos, us, ROOK, to + 1);
    add_piece(pos, us, ROOK, to - 1);
  }
  if (flags == QUEEN_CASTLE) {
    remove_piece(pos, us, ROOK, to - 2);
    add_piece(pos, us, ROOK, to + 1);
  }

  pos->ep_square = (flags == DOUBLE_PUSH) ? (from + to) / 2 : NO_EP;
  pos->castling &= castle_mask[from] & castle_mask[to];

  pos->ep_square = (flags == DOUBLE_PUSH) ? (from + to) / 2 : NO_EP;
  pos->castling &= castle_mask[from] & castle_mask[to];

  pos->halfmove = (piece == PAWN || (flags & 4)) ? 0 : pos->halfmove + 1;
  if (us == BLACK)
    pos->fullmove++;
  pos->side = them;

  // resync stored occupancy
  pos->occupied[WHITE] = pos->occupied[BLACK] = 0;
  for (int p = 0; p < 6; p++) {
    pos->occupied[WHITE] |= pos->pieces[WHITE][p];
    pos->occupied[BLACK] |= pos->pieces[BLACK][p];
  }
  pos->all = pos->occupied[WHITE] | pos->occupied[BLACK];
}

void generate_legal(const Boardstate *pos, MoveList *out) {
  MoveList pseudo_legal;
  generate_moves(pos, &pseudo_legal);
  out->count = 0;
  for (int i = 0; i < pseudo_legal.count; i++) {
    Boardstate next = *pos;
    make_move(&next, pseudo_legal.moves[i]);
    int ksq = __builtin_ctzll(next.pieces[pos->side][KING]);
    if (!is_square_attacked(&next, ksq, !pos->side))
      out->moves[out->count++] = pseudo_legal.moves[i];
  }
}
