#include "gameboard.h"
#include "board.h"
#include "tt.h"
#include "move.h"

enum {
    up,
    down,
    left,
    right
};

gameboard::gameboard() {
    boards[BLK] = {0x1F00800040180380,0xE00C010000807C00};
    boards[WHT] = {0x000000000200E036,0x0380200000000000};
    boards[KNG] = {0x0000000000000008,0x0000000000000000};
    boards[KSQ] = {0x8020000000000008,0x0000000000020080};
    hash=tt::gen_full_hash(boards[BLK],boards[WHT],kingpos,turn);

}

void gameboard::flipturn()  {
    turn = 1 - turn;
    hash^=turn*tt::Z_TURN_HASH;
}

void gameboard::apply_takes(const move m) {
    board &enemy{boards[1 - turn]};
    if (m.caps & (1 << up)) {
        enemy ^= BIG_PIECE_MASKS[m.start - 11];
        hash ^= tt::Z_PIECE_HASHES[1 - turn][m.start - 11];
    }
    if (m.caps & (1 << down)) {
        enemy ^= BIG_PIECE_MASKS[m.start + 11];
        hash ^= tt::Z_PIECE_HASHES[1 - turn][m.start + 11];
    }
    if (m.caps & (1 << left)) {
        enemy ^= BIG_PIECE_MASKS[m.start - 1];
        hash ^= tt::Z_PIECE_HASHES[1 - turn][m.start - 1];
    }
    if (m.caps & (1 << right)) {
        enemy ^= BIG_PIECE_MASKS[m.start + 1];
        hash ^= tt::Z_PIECE_HASHES[1 - turn][m.start + 1];
    }
}

void gameboard::apply_move(const move m) {
    const int target = (kingpos==m.start)?KNG:turn;
    boards[target]^=BIG_PIECE_MASKS[m.start];
    boards[target]^=BIG_PIECE_MASKS[m.end];
    hash^=tt::Z_PIECE_HASHES[target][m.start];
    hash^=tt::Z_PIECE_HASHES[target][m.end];
    apply_takes(m);
}

