#include "types.h"
#include "movegen.h"
#include "tt.h"

void makemove(gameboard& b, const move m) {
    int target = (b.kingpos==m.start)?kng:b.turn;
    b.boards[target]^=BIG_PIECE_MASKS[m.start];
    b.boards[target]^=BIG_PIECE_MASKS[m.end];
    b.hash^=Z_PIECE_HASHES[target][m.start];
    b.hash^=Z_PIECE_HASHES[target][m.end];
    applytakes(b,m);
    b.flipturn();
}

void unmakemove(gameboard& b, const move m) {
    b.flipturn();
    int target = (b.kingpos==m.start)?kng:b.turn;
    b.boards[target]^=BIG_PIECE_MASKS[m.start];
    b.boards[target]^=BIG_PIECE_MASKS[m.end];
    b.hash^=Z_PIECE_HASHES[target][m.start];
    b.hash^=Z_PIECE_HASHES[target][m.end];
    applytakes(b,m);

}
