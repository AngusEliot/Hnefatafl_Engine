#include "types.h"
#include <bitset>
#include<iostream>
#include <string>
// #include <array>
// #include <vector>
// #include "moveatkgen.h"
constexpr std::array<std::string,11> SIDE_NUMBERS{ "11","10","09","08","07","06","05","04","03","02","01" };
//constexpr std::array<std::string,4>
// constexpr sdim<char, 11> COORDLETS{ 'a','b','c','d','e','f','g','h','i','j','k' };
void binoutput(const board c) {
	for (int square{0};square<121; square++) {
		//std::cout << (c & BIG_PIECE_MASKS[square])>0ULL;
		std::cout << (((square < 64 ? c.high : c.low) & PIECE_MASKS[square])>0);
		if ((square+1)%11==0) std::cout << '\n';
	}
}

static int ctzl(const board&b) {
	if (b.low==0) { //if lower load is empty, just look at high
		if (b.high==0) return -1; //prevents undefined behaviour
		return 63-__builtin_ctzll(b.high);
	}
	return 127-__builtin_ctzll(b.low); //ctzl counts from the right, so i have to do 127/63 - ctzl
}


void humanout(const gameboard &b) {
	std::string out(363,' ');
	board comp{b.boards[BLK]|b.boards[WHT]|b.boards[KNG]|b.boards[KSQ]};
	for (int square{0};square<121; square++) {
		if (b.boards[KNG] & BIG_PIECE_MASKS[square]) out[3*square+1] = 'K';
		else if (b.boards[KSQ] & BIG_PIECE_MASKS[square]) out[3*square+1] = 'Q';
		else if (b.boards[BLK] & BIG_PIECE_MASKS[square]) out[3*square+1] = 'A';
		else if (b.boards[WHT] & BIG_PIECE_MASKS[square]) out[3*square+1] = 'D';
		else out[3*square+1] = '.';
	}
	for (int i{ 0 }; i < 11; i++) {
		std::cout << SIDE_NUMBERS[i] << out.substr(33*i,33) << '\n';
	}
	std::cout << "   A  B  C  D  E  F  G  H  I  J  K" << '\n';
	std::cout << '\n';

}

// //if string is 6 characters
// //if 1st and 4th are letter between A and K

// int in(std::vector<std::string> list, std::string substring) {
	
// 	for (int i{ 0 }; i < list.size();i++) {
// 		if (substring == list[i]) return i;
// 	}
// 	return -1;
// }

// move getusermove(gameboard& b) {
// 	std::vector<std::string> lets{"A","B","C","D","E","F","G","H","I","J","K"};
// 	std::vector<std::string> ns{"01","02","03","04","05","06","07","08","09","10","11"};
// 	move m(0,0);
// 	std::string raw;
// 	bool ok{ false };
// 	while (not ok) {
		
// 		std::cout << "Enter your move: ";
// 		std::getline(std::cin, raw); //in format d01d11

// 		if (raw.size() != 6) continue;
		
// 		int letter1pos =in(lets, std::string{ raw[0] });
// 		int letter2pos =in(lets, std::string{ raw[3] });
// 		int num1pos = 10-in(ns,raw.substr(1,2));
// 		int num2pos = 10-in(ns,raw.substr(4,2));
		

// 		if (letter1pos < 0 or letter2pos < 0 or num1pos < 0 or num2pos < 0) continue;
		
// 		short s = num1pos * 11 + letter1pos ;
// 		short e = num2pos * 11 + letter2pos ;
// 		m = { s,e };
		
// 		for (move cm : allmovesgen(b)) {
// 			if (m.start == cm.start and m.end == cm.end) {
// 				ok = true;
// 				break;
// 			}
// 		}
		
// 	}
// 	return m;
// }

// std::string movetostring(move m) {
// 	std::vector<std::string> lets{ "A","B","C","D","E","F","G","H","I","J","K" };
// 	std::vector<std::string> ns{ "01","02","03","04","05","06","07","08","09","10","11" };
// 	std::string mout{};
// 	int msx { m.start % 11};
// 	int msy { m.start / 11 };
// 	int mex{ m.end % 11};
// 	int mey{ m.end / 11 };
// 	mout.append(lets[msx]);
// 	mout.append(ns[10-msy]);
// 	mout.append(lets[mex]);
// 	mout.append(ns[10-mey]);
// 	return mout;
// }