#include "types.h"
#include "movegen.h"
#include "tt.h"

void makemove(gameboard& b, const move m) {
    const int target = (b.kingpos==m.start)?kng:b.turn;
    b.boards[target]^=BIG_PIECE_MASKS[m.start];
    b.boards[target]^=BIG_PIECE_MASKS[m.end];
    b.hash^=tt::Z_PIECE_HASHES[target][m.start];
    b.hash^=tt::Z_PIECE_HASHES[target][m.end];
    move_gen::apply_takes(b,m);
    b.flipturn();
}

void unmakemove(gameboard& b, const move m) {
    b.flipturn();
    const int target = (b.kingpos==m.start)?kng:b.turn;
    b.boards[target]^=BIG_PIECE_MASKS[m.start];
    b.boards[target]^=BIG_PIECE_MASKS[m.end];
    b.hash^=tt::Z_PIECE_HASHES[target][m.start];
    b.hash^=tt::Z_PIECE_HASHES[target][m.end];
    move_gen::apply_takes(b,m);

}
