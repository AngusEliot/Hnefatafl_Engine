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
    if (a.low==0) return board{~a.high+1,0};
    else return board {~a.high,(~a.low)+1};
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


constexpr int ctzl_128(const board&b) { //assumingg top left is index 120
    if (b.low) { //if lower load is empty, just look at high
        return __builtin_ctzll(b.low);
    }
    return 64+__builtin_ctzll(b.high);
}

constexpr int clzl_128(const board&b) { //assumingg top left is index 0
    if (b.high) { //if lower load is empty, just look at high
        return __builtin_clzll(b.high);
    }
    return 64+__builtin_clzll(b.low);
}

constexpr int popcnt_128(const board&b) {
    return __builtin_popcount(b.low)+__builtin_popcount(b.high);
}

constexpr std::array<board,121>gen_big_piece_masks() {
    std::array<board,121> masks{};
    for (int pos{0};pos<121;pos++) {
        //if we do top left = 120
        //if (pos<64) masks[pos]=board{0,1ULL<<pos}; //pos 0 to 63
        //else masks[pos]=board{1ULL<<(pos-64),0}; //pos 64 to 120

        //if we do top left =0
        if (pos<64) masks[pos]=board{1ULL<<(63-pos),0};
        else masks[pos]=board{0,1ULL<<(127-pos)};

    }
    return masks;
}

constexpr std::array<int,121>gen_row_ends(bool left) {
    std::array<int,121> ends{};
    for (int pos{0};pos<121;pos++) {
        if (left) ends[pos] = (11 * (pos / 11)) - 1;
        else ends[pos] = (11 * (pos / 11)) + 11;
    }
    return ends;
}
inline constexpr std::array<int,121> LEFT_ROW_ENDS{gen_row_ends(true)};
inline constexpr std::array<int,121> RIGHT_ROW_ENDS{gen_row_ends(false)};
inline constexpr std::array<board, 121> BIG_PIECE_MASKS{gen_big_piece_masks()};