//
// Created by anguse on 07/05/2026.
//
#include "types.h"

void makemove(gameboard& b,move m) {
    board&target{b.boards[b.turn]}; //if its 0 its black if its 1 its white
    if (b.kingpos==m.start) target=b.boards[kng];
    (m.start < 64 ? target.b1 : target.b2) ^= PIECE_MASKS[m.start]; //remove from start
    (m.end < 64 ? target.b1 : target.b2) ^= PIECE_MASKS[m.end]; //put at end


    b.flipturn();
}

void unmakemove(gameboard& b,move m) {
    board&target{b.boards[b.turn]}; //if its 0 its black if its 1 its white
    if (b.kingpos==m.start) target=b.boards[kng];
}


//atkgen could