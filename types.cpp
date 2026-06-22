#include "types.h"

#include "tt.h"


//board operator overloads
//what if i make it so that any board manipulation is only done with boards
//could just completely remove all the conditionals


board operator|(const board& a, const board& b) {
    return board{a.b1|b.b1,a.b2|b.b2};
}

board& operator|=(board& lhs, const board& rhs) {
    lhs=lhs|rhs;
    return lhs;
}


board operator&(const board& lhs, const board& rhs) {
    return board{lhs.b1&rhs.b1,lhs.b2&rhs.b2};
}

board& operator&=(board& lhs, const board& rhs) {
    lhs=lhs&rhs;
    return lhs;
}

board operator^(const board& lhs, const board& rhs) {
    return board{lhs.b1^rhs.b1,lhs.b2^rhs.b2};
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

bool operator==(const board &a, const ulln& b) {
    return (a.b1==0) && (a.b2==b);
}




bool operator!=(const board &a, const board &b) {
    return (a.b1!=b.b1) || (a.b2!=b.b2);
}

bool operator!=(const board &a, const int &b) {
    return (a.b1!=0) || (a.b2!=b);
}

bool operator!=(const board &a, const ulln &b) {
    return (a.b1!=0) || (a.b2!=b);
}

bool board::operator[](const int& square) const {
    return ((square < 64 ? b1 : b2) & PIECE_MASKS[square]);
}














