//
// Created by anguse on 29/04/2026.
//
#include "tt.h"
#include "types.h"


std::vector<tt_entry> t_table; //the actual table



tt_entry::tt_entry(const ulln h, const float s, const int d, const uchar t) {
    hash=h;
    score=s;
    depth=static_cast<short>(d);
    type=t;
}



static int ctzl(const board&b) {
    if (b.b2==0) { //if lower load is empty, just look at b1
        if (b.b1==0) return -1; //prevents undefined behaviour
        return 63-__builtin_ctzll(b.b1);
    }
    return 127-__builtin_ctzll(b.b2); //ctzl counts from the right, so i have to do 127/63 - ctzl
}

ulln gen_full_hash(const gameboard &b) {
    ulln hash{0};
    board target{b.boards[blk]}; //start with black
    while (target.b1|target.b2) { //uses ctzl method to find each piece, then add them into the hash
        const int square{ctzl(target)};
        hash^=Z_PIECE_HASHES[blk][square];
        (square<64?target.b1:target.b2)^=PIECE_MASKS[square]; //remove lsb
    }
    target=b.boards[wht]; //change target to white
    while (target.b1|target.b2) {
        const int square{ctzl(target)};
        hash^=Z_PIECE_HASHES[wht][square];
        (square<64?target.b1:target.b2)^=PIECE_MASKS[square];
    }
    //king is handeled seperately, because kingpos exists and there is only one king
    hash^=Z_PIECE_HASHES[kng][b.kingpos];
    hash^=b.turn*Z_TURN_HASH; //if turn is 0, do not add the
    return hash;
}

void store(const tt_entry t) {
    int h_ind=t.hash%t_table.capacity();
    tt_entry c_entry=t_table[h_ind];
    if (!c_entry.used or c_entry.depth<t.depth) { //replace if not used, or if the current entry is less depth
        t_table[h_ind]=t;
    }
}



void prepare_t_table(int finalsize) {
    t_table.reserve(finalsize/sizeof(tt_entry));
}

void reset_t_table() {
    for (int i{0};i<t_table.capacity();i++) {
        t_table[i].used=false;
    }
}
//121 numbers for each piece set
//+1 for turn
//therefore 364 random numbers


/*
 * Funcs:
 *  gen_table(amount of memory)
 *  store_result(hash)?
 *  check(hash)?
 *  gen_hash(gameboard)
 *
 * use a std vector for the tt
 */