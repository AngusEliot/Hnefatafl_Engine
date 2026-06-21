//
// Created by burg on 26/03/2026.
//

#ifndef HNEFATAFL_TYPES_H
#define HNEFATAFL_TYPES_H
#ifndef TYPES_H
#define TYPES_H

/*---INCLUDES---*/

#include <array>
#include <bitset>
#include <cstdint>
#include <vector>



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



struct newmove {
	int start{};
	int end{};
	uchar caps{}; //bit 1 is upp, bit 2 is down, bit 3 is left, bit 4 is right

	[[nodiscard]] bool capture(const int direction) const {
		return caps&(1<<direction);
	}
};


struct move {
	int start{}, end{};
};
//need 0 to 120 on both start and end --> 7 bits
//need 4 bits, one for up,down,left and right captures
//2 bytes, one each for start and end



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
bool operator==(const board& a, const board& b);
bool operator==(const board &a, const int& b);
bool operator==(const board &a, const ulln& b);
board& operator|=(board& lhs, const board& rhs);

board operator^(const board& lhs, const board& rhs);

board& operator^=(board& lhs, const board& rhs);


// // board operator+(const board& a, const board& b);
// // board operator>>(const board& a,const short& shift);
// // board operator<<(const board& a, const short& shift);
// // board operator&(const board& a, const board& b);

// // template <typename E>
// // bool operator==(const board& a, const E& b);

// // board operator*(const board& a, const board& b);
// // //operator+
// // add lower halves
// // if your result is lower that what you started with, add a 1 to the upper half. you would know if there is an overflow
// // then add the upper halves
// //

// //operator>>

// //operator*



// //operator<<










// struct zobrecord {
// 	float score{};
// 	short depth{};
// 	uchar type{};
// 	bool ancient{};
// };






// struct stack {
// 	sdim<board, 6> st;
// 	char top{ -1 };

// 	void push(board putback);

// 	board pop();

// 	void wipe();
// };


struct gameboard {
	sdim<board, 4> boards; //black,white,king,kingsquare
	bool turn{ 0 };
	int kingpos{ 60 };
	ulln hash{ 0 };


	gameboard();

	void flipturn();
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

#endif





// //unsigned short move
// //start would be first 8 bits, end would be sencond 8 bits


#endif //HNEFATAFL_TYPES_H
