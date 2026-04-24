#include "types.h"


//board operator overloads

board operator|(const board& a, const board& b) {
    return board{a.b1|b.b1,a.b2|b.b2};
}

board operator&(const board& a, const board& b) {
    return board{a.b1&b.b1,a.b2&b.b2};
}



bool operator==(const board &a, const board &b) {
    return ((a.b1==b.b1) and (a.b2==b.b2));
}

bool operator==(const board &a, const int& b) {
    return (a.b1==0) and (a.b2==b);
}

bool operator==(const board &a, const ulln& b) {
    return (a.b1==0) and (a.b2==b);
}




bool operator!=(const board &a, const board &b) {
    return (a.b1!=b.b1) or (a.b2!=b.b2);
}

bool operator!=(const board &a, const int &b) {
    return (a.b1!=0) or (a.b2!=b);
}

bool operator!=(const board &a, const ulln &b) {
    return (a.b1!=0) or (a.b2!=b);
}

bool board::operator[](const int& square) const {
    return ((square < 64 ? b1 : b2) & PIECE_MASKS[square]);
}












gameboard::gameboard() {
    boards[blk] = { 0x1F00800040180380,0xE00C010000807C00 };
    boards[wht] = { 0x000000000200E036,0x0380200000000000 };
    boards[kng] = { 0x0000000000000008,0x0000000000000000 };
    boards[ksq] = { 0x8020000000000008,0x0000000000020080 }; //{ 0x8020000000000008,0x0000000000020080 };
}

void gameboard::flipturn() {
    turn = 1 - turn;
}

