#pragma once

#include "board.h"

enum{
	VERTICAL,
	HORIZONTAL
};
namespace pext {
	constexpr std::array<board,121> gen_masks(const bool direction){
		std::array<board,121> masks{};

		if (direction==HORIZONTAL){ //horizontal
			for (int square{0};square<121;square++){
				const int nearest{ 11 * (square / 11) };
				for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1 ) { //left
					masks[square]|=BIG_PIECE_MASKS[targ];

				}
				for (int targ{ square + 1 }; targ < nearest + 11; targ += 1 ) { //right
					masks[square]|=BIG_PIECE_MASKS[targ];
				}

			}
		}

		if (direction==VERTICAL) { //vertical
			for (int square{0};square<121;square++){
				for (int targ{ square - 11 }; targ > -1; targ -= 11) { //up
					masks[square]|=BIG_PIECE_MASKS[targ];
				}
				for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
					masks[square]|=BIG_PIECE_MASKS[targ];
				}
			}
		}
		return masks;
	}

	inline constexpr std::array<board,121> PEXT_V_MASKS{gen_masks(VERTICAL)};
	inline constexpr std::array<board,121> PEXT_H_MASKS{gen_masks(HORIZONTAL)};

	extern std::array<board,123904> PEXT_H_TABLE;
	extern std::array<board,123904> PEXT_V_TABLE;

	void init_pext_tables();
	board gen_single_piece_moves(const board& comp, int square);
}
