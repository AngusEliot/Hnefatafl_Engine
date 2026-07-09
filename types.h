//
// Created by burg on 26/03/2026.
//

#ifndef HNEFATAFL_TYPES_H
#define HNEFATAFL_TYPES_H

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


using uchar = unsigned char;

using ulln = unsigned long long;
//using board = __uint128_t;




/*---ENUMS---*/

enum ptype : short {
	blk,
	wht,
	kng,
	ksq
};


enum direction {
	up,down,left,right
};

/*---STRUCTS---*/

//14 bits for start and end
//4 capture bits
//32 bits for score

struct move {
	uchar start{};
	uchar end{};
	uchar caps{};


	move(const int s, const int e, const uchar c) {
		start=static_cast<uchar>(s);
		end=static_cast<uchar>(e);
		caps=c;
	}


	[[nodiscard]] bool capture(const int direction) const {
		return caps&(1<<direction);
	}
};

// struct move {
// 	int start{}, end{};
// };




// struct newmove {
// 	char start{ 121 }, end{ 121 };

// 	newmove(short from, short to) {
// 		start = char(from);
// 		end = char(to);
// 	}
// };






struct board {
	ulln b1{};
	ulln b2{};

	bool operator[](const int& square) const;
	board operator-() const {
		return board {~b1,(~b2)+1};
	}

	explicit operator bool() const {
		return b1|b2;
	}

	//friend board operator==
};


board operator|(const board& a, const board& b);
board operator&(const board& lhs, const board& rhs);
board operator^(const board& lhs, const board& rhs);
board& operator|=(board& lhs, const board& rhs);
board& operator&=(board& lhs, const board& rhs);
board& operator^=(board& lhs, const board& rhs);


bool operator==(const board& a, const board& b);
bool operator==(const board &a, const int& b);
bool operator==(const board &a, const ulln& b);

bool operator!=(const board &a, const board &b);
bool operator!=(const board &a, const int &b);
bool operator!=(const board &a, const ulln &b);










struct gameboard {
	sdim<board, 4> boards;
	bool turn{ false };
	int kingpos{ 60 };
	ulln hash;


	void flipturn();

	gameboard();
};




constexpr sdim<ulln,121>gen_piece_masks() {
	sdim<ulln,121> masks{};
	int shift=63;
	for (int pos{0};pos<121;pos++) {

		masks[pos]=1ULL<<shift;
		if (shift==0) shift=63;
		else shift--;
	}
	return masks;
}

inline constexpr sdim<ulln, 121> PIECE_MASKS{gen_piece_masks()};


constexpr sdim<board,121>gen_big_piece_masks() {
	sdim<board,121> masks{};
	for (int pos{0};pos<121;pos++) {
		if (pos<64) masks[pos]=board{1ULL<<(63-pos),0};
		else masks[pos]=board{0,1ULL<<(127-pos)};
	}
	return masks;
}

inline constexpr sdim<board, 121> BIG_PIECE_MASKS{gen_big_piece_masks()};

#endif //HNEFATAFL_TYPES_H
