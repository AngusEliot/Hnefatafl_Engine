#include "types.h"

#include "tt.h"


//board operator overloads
//what if i make it so that any board manipulation is only done with boards
//could just completely remove all the conditionals


board operator|(const board& a, const board& b) {
    return board{a.b1|b.b1,a.b2|b.b2};
}

board operator&(const board& lhs, const board& rhs) {
    return board{lhs.b1&rhs.b1,lhs.b2&rhs.b2};
}

board operator^(const board& lhs, const board& rhs) {
    return board{lhs.b1^rhs.b1,lhs.b2^rhs.b2};
}

board& operator|=(board& lhs, const board& rhs) {
    lhs=lhs|rhs;
    return lhs;
}

board& operator&=(board& lhs, const board& rhs) {
    lhs=lhs&rhs;
    return lhs;
}

board& operator^=(board& lhs, const board& rhs) {
    lhs=lhs^rhs;
    return lhs;
}


bool operator==(const board &a, const board &b) {
    return (a.b1==b.b1) && (a.b2==b.b2);
}

bool operator==(const board &a, const int& b) {
    return (a.b1==0) && (a.b2==b);
}

bool operator==(const board &a, const u64& b) {
    return (a.b1==0) && (a.b2==b);
}




bool operator!=(const board &a, const board &b) {
    return (a.b1!=b.b1) || (a.b2!=b.b2);
}

bool operator!=(const board &a, const int &b) {
    return (a.b1!=0) || (a.b2!=b);
}

bool operator!=(const board &a, const u64 &b) {
    return (a.b1!=0) || (a.b2!=b);
}


gameboard::gameboard() {
    boards[wht] = {0x1F00800040180380,0xE00C010000807C00};
    boards[blk] = {0x000000000200E036,0x0380200000000000};
    boards[kng] = {0x0000000000000008,0x0000000000000000};
    boards[ksq] = {0x8020000000000008,0x0000000000020080};
    hash=tt::gen_full_hash(boards[blk],boards[wht],kingpos,turn);

}

void gameboard::flipturn()  {
    turn = 1 - turn;
    hash^=turn*tt::Z_TURN_HASH;
}









