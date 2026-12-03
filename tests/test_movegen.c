#include "../attacks.h"
#include "../movegen.h"
#include <assert.h>
#include <stdio.h>

static void put_piece(Boardstate *pos, int colour, int piece, int square) {
  Bitboard bit = 1ULL << square;
  pos->pieces[colour][piece] |= bit;
  pos->occupied[colour] |= bit;
  pos->all |= bit;
}

static Boardstate castle_position(int side) {
  Boardstate pos = {0};
  pos.side = side;
  pos.en_passant_square = NO_EP;
  pos.castle = side == WHITE ? WK | WQ : BK | BQ;

  if (side == WHITE) {
    put_piece(&pos, WHITE, KING, 4);
    put_piece(&pos, WHITE, ROOK, 0);
    put_piece(&pos, WHITE, ROOK, 7);
  } else {
    put_piece(&pos, BLACK, KING, 60);
    put_piece(&pos, BLACK, ROOK, 56);
    put_piece(&pos, BLACK, ROOK, 63);
  }
  return pos;
}

static int has_move(const MoveList *list, int from, int to, int flags) {
  Move expected = MOVE(from, to, flags);
  for (int i = 0; i < list->count; i++) {
    if (list->moves[i] == expected)
      return 1;
  }
  return 0;
}

static void test_castling_generation(void) {
  MoveList moves = {0};
  Boardstate white = castle_position(WHITE);
  generate_moves(&white, &moves);
  assert(has_move(&moves, 4, 6, KING_CASTLE));
  assert(has_move(&moves, 4, 2, QUEEN_CASTLE));

  moves.count = 0;
  Boardstate black = castle_position(BLACK);
  generate_moves(&black, &moves);
  assert(has_move(&moves, 60, 62, KING_CASTLE));
  assert(has_move(&moves, 60, 58, QUEEN_CASTLE));
}

static void test_castling_path_rules(void) {
  MoveList moves = {0};
  Boardstate blocked = castle_position(WHITE);
  put_piece(&blocked, WHITE, KNIGHT, 5);
  generate_moves(&blocked, &moves);
  assert(!has_move(&moves, 4, 6, KING_CASTLE));

  moves.count = 0;
  Boardstate attacked = castle_position(WHITE);
  put_piece(&attacked, BLACK, ROOK, 61);
  generate_moves(&attacked, &moves);
  assert(!has_move(&moves, 4, 6, KING_CASTLE));
}

static void test_castling_rights_mask(void) {
  assert(castle_rights_after_move(15, 1, 2) == 15);
  assert(castle_rights_after_move(15, 4, 5) == (BK | BQ));
  assert(castle_rights_after_move(15, 7, 15) == (WQ | BK | BQ));
  assert(castle_rights_after_move(15, 8, 63) == (WK | BQ));
}

int main(void) {
  init_attacks();
  test_castling_generation();
  test_castling_path_rules();
  test_castling_rights_mask();
  puts("movegen tests passed");
  return 0;
}