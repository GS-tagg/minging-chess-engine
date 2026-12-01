#ifndef ATTACKS_H
#define ATTACKS_H

// this header is here to allow other c files to touch the functions in
// attacks.c
#include <stdint.h>

typedef uint64_t Bitboard; // done for readability

enum { WHITE, BLACK };

#define COLUMN_A 0x0101010101010101ULL
#define COLUMN_B (COLUMN_A << 1)
#define COLUMN_G (COLUMN_A << 6)
#define COLUMN_H (COLUMN_A << 7)
#define ROW_3 (0xFFULL << 16)
#define ROW_6 (0xFFULL << 40)

Bitboard knight_targets(Bitboard knights);
Bitboard king_targets(Bitboard kings);
Bitboard pawn_attacks(Bitboard pawns, int colour);
Bitboard pawn_pushes(Bitboard pawns, Bitboard empty, int colour);
Bitboard rook_targets(Bitboard rooks, Bitboard occupied);
Bitboard bishop_targets(Bitboard bishops, Bitboard occupied);
Bitboard queen_targets(Bitboard queens, Bitboard occupied);

#endif
