//
// Created by burg on 26/03/2026.
//
#pragma once

/*---INCLUDES---*/

#include <array>
#include <bitset>
#include <cstdint>
#include <vector>

//#include "tt.h"


/*---TYPE ALIASES---*/
template <typename T, std::size_t Row, std::size_t Col>
using mdim = std::array<std::array<T, Col>, Row>;

template <typename T, std::size_t length>
using sdim = std::array<T, length>;


using u8 = unsigned char;
using u64 = unsigned long long;

//using board = __uint128_t;




/*---ENUMS---*/

enum PIECE_TYPES : short {
	BLK,
	WHT,
	KNG,
	KSQ
};


/*---STRUCTS---*/

//14 bits for start and end
//4 capture bits
//32 bits for score

struct move {
	u8 start{};
	u8 end{};
	u8 caps{};


	move(const int s, const int e, const u8 c) {
		start=static_cast<u8>(s);
		end=static_cast<u8>(e);
		caps=c;
	}

	[[nodiscard]] bool capture(const int direction) const {
		return caps&(1<<direction);
	}
};



struct board {
	u64 high{};
	u64 low{};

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

constexpr bool operator==(const board &lhs, const u64& rhs) {
	return (lhs.high==0) && (lhs.low==rhs);
}




constexpr bool operator!=(const board &lhs, const board &rhs) {
	return (lhs.high!=rhs.high) || (lhs.low!=rhs.low);
}

constexpr bool operator!=(const board &lhs, const int &rhs) {
	return (lhs.high!=0) || (lhs.low!=rhs);
}

constexpr bool operator!=(const board &lhs, const u64 &rhs) {
	return (lhs.high!=0) || (lhs.low!=rhs);
}







struct gameboard {
	sdim<board, 4> boards;
	bool turn{ false };
	int kingpos{ 60 };
	u64 hash;


	void flipturn();

	gameboard();
};




constexpr sdim<u64,121>gen_piece_masks() {
	sdim<u64,121> masks{};
	int shift=63;
	for (int pos{0};pos<121;pos++) {

		masks[pos]=1ULL<<shift;
		if (shift==0) shift=63;
		else shift--;
	}
	return masks;
}

inline constexpr sdim<u64, 121> PIECE_MASKS{gen_piece_masks()};


constexpr sdim<board,121>gen_big_piece_masks() {
	sdim<board,121> masks{};
	for (int pos{0};pos<121;pos++) {
		if (pos<64) masks[pos]=board{1ULL<<(63-pos),0};
		else masks[pos]=board{0,1ULL<<(127-pos)};
	}
	return masks;
}

inline constexpr sdim<board, 121> BIG_PIECE_MASKS{gen_big_piece_masks()};
