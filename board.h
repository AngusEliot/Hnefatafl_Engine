#pragma once
#include <array>
#include <iostream>
struct board {
    unsigned long long high{}; //all of this gets compiled to mm128s anyway, so im not worrying about it
    unsigned long long low{};

    constexpr explicit operator bool() const {
        //cannot be used for implicit conversions. An if is explicit so this is fine
        return high|low;
    }
};

constexpr board operator-(const board& a) {
    return board {~a.high,(~a.low)+1};
}

constexpr board operator|(const board& lhs, const board& rhs) {
    return board{lhs.high|rhs.high,lhs.low|rhs.low};
}

constexpr board operator&(const board& lhs, const board& rhs) {
    return board{lhs.high&rhs.high,lhs.low&rhs.low};
}

constexpr board operator^(const board& lhs, const board& rhs) {
    return board{lhs.high^rhs.high,lhs.low^rhs.low};
}

constexpr board& operator|=(board& lhs, const board& rhs) {
    lhs=lhs|rhs;
    return lhs;
}

constexpr board& operator&=(board& lhs, const board& rhs) {
    lhs=lhs&rhs;
    return lhs;
}

constexpr board& operator^=(board& lhs, const board& rhs) {
    lhs=lhs^rhs;
    return lhs;
}


constexpr bool operator==(const board &lhs, const board &rhs) {
    return (lhs.high==rhs.high) && (lhs.low==rhs.low);
}

constexpr bool operator==(const board &lhs, const int& rhs) {
    return (lhs.high==0) && (lhs.low==rhs);
}

constexpr bool operator==(const board &lhs, const unsigned long long& rhs) {
    return (lhs.high==0) && (lhs.low==rhs);
}

constexpr bool operator!=(const board &lhs, const board &rhs) {
    return (lhs.high!=rhs.high) || (lhs.low!=rhs.low);
}

constexpr bool operator!=(const board &lhs, const int &rhs) {
    return (lhs.high!=0) || (lhs.low!=rhs);
}

constexpr bool operator!=(const board &lhs, const unsigned long long &rhs) {
    return (lhs.high!=0) || (lhs.low!=rhs);
}


constexpr int ctzl_128(const board&b) {
    if (b.low) { //if lower load is empty, just look at high
        return __builtin_ctzll(b.low);
    }
    return 64+__builtin_ctzll(b.high);
}




constexpr std::array<board,121>gen_big_piece_masks() {
    std::array<board,121> masks{};
    for (int pos{0};pos<121;pos++) {
        if (pos<64) masks[pos]=board{1ULL<<(63-pos),0};
        else masks[pos]=board{0,1ULL<<(127-pos)};
    }
    return masks;
}

inline constexpr std::array<board, 121> BIG_PIECE_MASKS{gen_big_piece_masks()};