#include "types.h"
#include <bitset>
#include<iostream>
#include <string>
// #include <array>
// #include <vector>
// #include "moveatkgen.h"

// constexpr sdim<char, 11> COORDLETS{ 'a','b','c','d','e','f','g','h','i','j','k' };
void binoutput(const board c) {
	const std::bitset<64> bo1{ c.b1 };
	const std::bitset<64> bo2{ c.b2 };
	const std::string s1{ bo1.to_string() };
	const std::string s2{ bo2.to_string() };
	const std::string full{ s1 + s2 };
	for (int i = 0; i < 121; i += 11) {
		std::cout << full.substr(i, 11) << '\n';
	}
	std::cout << '\n';
}


void humanout(gameboard b) {
	std::string bout;
	std::vector<std::string> sidenums{ "11","10","09","08","07","06","05","04","03","02","01" };
	for (int square{ 0 }; square < 121; square++) {
		std::string piece{ " " };


		if (((square < 64) ? b.boards[blk].b1 : b.boards[blk].b2) & PIECE_MASKS[square]) {
			piece = " A ";
		}
		if (((square < 64) ? b.boards[wht].b1 : b.boards[wht].b2) & PIECE_MASKS[square]) {
			piece = " D ";
		}
		if (((square < 64) ? b.boards[ksq].b1 : b.boards[ksq].b2) & PIECE_MASKS[square]) {
			piece = " Q ";
		}
		if (((square < 64) ? b.boards[kng].b1 : b.boards[kng].b2) & PIECE_MASKS[square]) {
			piece = " K ";
		}

		if (piece==" ") {
			piece = " . ";
		}


		bout.append(piece);
	}
	for (int i{ 0 }; i < 363; i+=33) {
		std::cout << sidenums[i/33] << bout.substr(i,33) << '\n';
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