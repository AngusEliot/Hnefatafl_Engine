// #include <vector>
#include "pext.h"
#include "io.h"
#include <iostream>
#include <immintrin.h>

namespace pext{
	using u64 = unsigned long long;
	std::array<board,123904> PEXT_H_TABLE;
	std::array<board,123904> PEXT_V_TABLE;
	static board gen_board_combo(const bool direction, const int square,const u64 combonum){
		const board mask{(direction==HORIZONTAL?PEXT_H_MASKS[square]:PEXT_V_MASKS[square])};
		board c{};
		c.high=_pdep_u64(combonum>>_popcnt64(mask.low),mask.high);
		c.low=_pdep_u64(combonum,mask.low);
		return c;

		//((square < 64) ? c.high : c.low) |= piecemasks[square]; //FIXME
	}

	static u64 gen_pext_index(board combo,board mask){ //generalised for both horizontal and vertical
	    u64 ind{_pext_u64(combo.low,mask.low)};
	    ind|= (_pext_u64(combo.high,mask.high)<<_popcnt64(mask.low));

	    return ind;
	}

	//NOTE: i have made it so that gen_pext_index is the direct inverse of gen_board_combo. therefore in gen_pext_array, it is unnecessary to calculate the pext value,and combonum can be used

	static board single_piece_moves(const board comp,const int square, const bool direction){
	    board moves{};
	    if (direction==HORIZONTAL){
	        const int nearest{ 11 * (square / 11) };
    		for (int targ{ square - 1 }; (targ > nearest - 1 ) && !(comp&BIG_PIECE_MASKS[targ]); targ -= 1 ) //left
    			moves|=BIG_PIECE_MASKS[targ];
			for (int targ{ square + 1 }; (targ < nearest + 11 ) && !(comp&BIG_PIECE_MASKS[targ]); targ += 1 ) //right
				moves|=BIG_PIECE_MASKS[targ];
	    }
	    if (direction==VERTICAL) {
		    for (int targ{ square - 11 }; (targ >=0) && !(comp&BIG_PIECE_MASKS[targ]); targ -= 11) //up
	    		moves|=BIG_PIECE_MASKS[targ];
    		for (int targ{ square + 11 }; (targ < 121 ) && !(comp&BIG_PIECE_MASKS[targ]); targ += 11) //down
    			moves|=BIG_PIECE_MASKS[targ];
	    }
		//moves.high^=PIECE_MASKS[60]; //take out the king square //NOTE may have to deal with this, i dont remember
	    return moves;
	}

	//
	//
	//
	//
	static void r_gen_pext_array(std::array<board,123904>& pextarr,const bool direction){ //this is only half.
	    for (int square{0};square<121;square++){
	        //for each square there are 1024 combinations (2^10)
	        //store combo at: table[square*1024 + pextindex]
	        for (int combonum{0};combonum<1024;combonum++){
	            const board combo{gen_board_combo(direction,square,combonum)};
	            pextarr[1024*square + combonum]= single_piece_moves(combo,square,direction);
	        }
	    }
	}

	void init_pext_tables() {
	    r_gen_pext_array(PEXT_H_TABLE,HORIZONTAL);
	    r_gen_pext_array(PEXT_V_TABLE,VERTICAL);
	}

	board gen_single_piece_moves(const board& comp, const int square) {
	    const board hmoves=PEXT_H_TABLE[gen_pext_index(comp,PEXT_H_MASKS[square])+1024*square];
	    const board vmoves=PEXT_V_TABLE[gen_pext_index(comp,PEXT_V_MASKS[square])+1024*square];
	    return board{hmoves|vmoves};
	}
}





//for each specific combo of blockers
/*
 * generate a load of blocker combos
 * generate the moves for that
 * store them at the pext index
 * but you need the mask tables to begin with?
 *
 *
 *
 *
 *
 *
 */
//
//
//
//
//
//
// // sdimvec<board> gen_vect_pext_array(bool direction){ //this is only half.
// //     sdimvec<board> pext_table{};
// //     pext_table.reserve(123904);
// //     for (int square{0};square<121;square++){
// //         for (int combonum{0};combonum<1024;combonum++){
//
// //             board combo{gen_board_combo(direction,square,combonum)};
//
// //             pext_table.push_back(single_piece_moves(direction,square,combo));
// //         }
// //     }
// //     return pext_table;
// // }
//
//
//
// //void init_pext_tables();
//
//
// // board get_all_moves(int square,board occupancy){
// //     //allmoves= mboards[pext(board,hmasks[square])] | mboards[pext(board,vmasks[square])]
// // }
