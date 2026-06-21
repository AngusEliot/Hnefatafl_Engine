//
// Created by anguse on 07/05/2026.
//
#include "types.h"

void makemove(gameboard& b,move m) {
    board&target{b.boards[b.turn]}; //if its 0 its black if its 1 its white
    if (b.kingpos==m.start) target=b.boards[kng];
    target^=BIG_PIECE_MASKS[m.start];
    target^=BIG_PIECE_MASKS[m.end];



    b.flipturn();
}

void unmakemove(gameboard& b,move m) {
    b.flipturn();
    board&target{b.boards[b.turn]}; //if its 0 its black if its 1 its white
    if (b.kingpos==m.start) target=b.boards[kng];
}


//atkgen could