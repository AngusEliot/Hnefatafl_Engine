#include <iostream>
//#include "types.h"
#include "movegen.h"
#include "io.h"
//#include "zobrist.h"
//#include "makeunmake.h"
//#include "engine.h"
#include <bitset>
#include "timer.h"
//#include "magic.h"
//#include <random>
#include "pext.h"
#include <immintrin.h>
#include <type_traits>
#include <vector>

//constexpr sdim<board,11> gen_h_masks();
// float GetRandomFloat(float b,float t)
// {
// 	std::random_device rd;
// 	std::mt19937 gen(rd());
// 	std::uniform_real_distribution<float> dis(b, t); // in the range [-1000.0, 1000.0)
// 	// randFloat will be different each invocation
// 	auto randFloat = dis(gen);
// 	return randFloat;
// }




//game object that stores the top level info, like timer, player names etc
//gameboard object, which is all anyone needs to see to be able to play
//engine object, which basically just picks moves (maybe no need for this to be a class?)



int main()
{






	//std::cout << __builtin_ctzll(e) << std::endl;
	init_pext_tables();
	//init_vec_pext_tables();
	// auto PEXT_H_ARRAY{r_gen_pext_array(horizontal)};
	//
	//

	Timer t;
	gameboard b;
	humanout(b);
	t.reset();
	// auto moves1{mgen_type_2(b)}; //returns bitboards
	// std::cout <<"bitboards    "<< t.elapsed() << '\n';
	// t.reset();
	// auto moves2{how_i_want_it_to_work(b)}; //returns a vecotor of moves from pext
	// std::cout <<"pext to vect "<< t.elapsed() << '\n';
	//t.reset();

	//t.reset();
	t.reset();
	for (int x{0};x<100000;x++) auto moves{how_i_want_it_to_work(b)};
	std::cout << t.elapsed()/100000 << '\n';

	t.reset();
	for (int x{0};x<100000;x++) auto moves{allmovesgen(b)};
	std::cout << t.elapsed()/100000 << '\n';
	//std::cout << moves3[0].start<<'\n';
	//board a{0b10101,0b00110};
	//std::cout << std::bitset<64>{a.b1} << std::bitset<64>{a.b2} << '\n';

	//std::cout << std::bitset<64>{a.b1} << std::bitset<64>{a.b2} << '\n';
	//
	// board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
	// board mov{gen_single_piece_moves(62,comp)};
	// binoutput(mov);

	// //sdim<board,123904> PEXT_H_ARRAY{gen_pext_array(horizontal)};
	// //sdim<board,123904> PEXT_V_ARRAY{gen_pext_array(vertical)};







	//constexpr board combo{c_gen_board_combo(vertical,64,combonum)};
	//constexpr ulln pextnum{c_pext_index(combo,PEXT_V_MASKS[64])};

	//std::cout << combonum << ' ' << pextnum;









	//constexpr sdim<board,11> ms {gen_h_masks()};
	// gameboard b;
	// Engine e(2,1,1);
	// std::cin.get();
	// while (true) {
	// 	humanout(b);
	// 	move m{};
	// 	float s{ 0.0f };
	// 	if (b.turn == 0) {
	// 		Timer t;
	// 		s=e.alphaBetaMax(b,-10000,10000,4) ;
	// 		std::cout << t.elapsed() << '\n';
	// 		m = b.bestmove;
	// 		std::cout << "Computers move: " << movetostring(m) << '\n';
	// 	}
	// 	else {
	// 		m = getusermove(b);
	// 	}
	// 	makemove(b, m);
	// 	b.putback.wipe();
	// 	if (e.blackwin(b)) break;
	// 	if (e.whitewin(b)) break;

	// }


	return 0;
}


//gameboard does not store stack.
//engine object stores stack
//




//rewrite





//which is the "lower one"? b1 or 2. ITS B2


/*HEURISTICS
* distance to king of black pieces may be measured just as simple x + y dist not pythagorean dist
* shieldwall rule can essentially be ignored
* as part of move ordering, whether white or black wins count be included. or include this in the minimax. i think its failing because its lookin too far
*/





/*
PEXT BASELINE:

2^20 combos  *  121 squares  *  16 bytes per board  =  1.89GB of boards



PEXT IDEA 1:

A lot of the 2^20 combinations arent unique. based on this, what if i had tow arrays. one which is all unique combos and their associated movesets,
and another array which maps the pext results to these.

There are about 81000 unique boards, so:
2^20 combos * 121 squares * 4 bytes (because there are more than 2^16 combos) = 484MB
81000 x 16 bytes= 1.24MB

Adds up to about 500MB of PEXT

Bitfields are also relevant to this topic.



PEXT IDEA 2:

I could also split the PEXT table into rank and file. THis reduces the maths by a lot, to:
2 (121 * 2^10 * 16) = 3.9MB

This very much could be the best option, space time wise.
This would mean that to get all moves for a piece:
allmoves= mboards[pext(board,hmasks[square])] | mboards[pext(board,vmasks[square])]



PEXT IDEA 3:

I could take a hybrid approach, precalculating SOME moves and not others. This would allow me to masively reduce the amount of ram used.



FOR ALL IDEAS:
I should probably use __uint128_t, but depending on banchmarks i may stay with my struct.

I should also replace all iterations through set bits with __builtin_ctzl, which i think is faster. Notably this does work with __uint128_t.
To pair with count-leading-zeros, i will use var&-var


//TODO: make the whole pext gen process constexpr,



	i mean a merge sort has a time complexity of O(nlogn), and considering

*/


// Created by Angus Eliot on 24/04/2026.
//
