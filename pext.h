// #ifndef HNEFATAFL_PEXT_H
// #define HNEFATAFL_PEXT_H
//
// #include "types.h"
// #include <iostream>
// #include <bitset>
//
// enum{
// 	vertical,
// 	horizontal
// };
//
//
// //0 will be vertical, 1 will be horizontal
// constexpr sdim<board,121> gen_masks(const bool direction){
// 	sdim<board,121> masks{};
//
// 	if (direction==horizontal){ //horizontal
// 		for (int square{0};square<121;square++){
// 			const int nearest{ 11 * (square / 11) };
// 			for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
// 				((targ < 64) ? masks[square].b1 : masks[square].b2) |= PIECE_MASKS[targ];
//
// 			}
// 			for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
// 				((targ < 64) ? masks[square].b1 : masks[square].b2) |= PIECE_MASKS[targ];
// 			}
//
// 		}
// 	}
//
// 	else { //vertical
// 		for (int square{0};square<121;square++){
// 			for (int targ{ square - 11 }; targ > -1; targ -= 11) { //up
// 				((targ < 64) ? masks[square].b1 : masks[square].b2) |= PIECE_MASKS[targ];
// 			}
// 			for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
// 				((targ < 64) ? masks[square].b1 : masks[square].b2) |= PIECE_MASKS[targ];
// 			}
// 		}
// 	}
// 	return masks;
// }
//
//
// inline constexpr sdim<board,121> PEXT_V_MASKS{gen_masks(vertical)};
// inline constexpr sdim<board,121> PEXT_H_MASKS{gen_masks(horizontal)};
// extern sdim<board,123904> PEXT_H_TABLE;
// extern sdim<board,123904> PEXT_V_TABLE;
//
// extern std::vector<std::vector<move>> PEXT_H_VEC_TABLE;
// extern std::vector<std::vector<move>> PEXT_V_VEC_TABLE;
//
//
// board gen_board_combo(bool direction,int square,ulln combonum);
// ulln gen_pext_index(board combo,board mask);
// void init_pext_tables();
// board gen_single_piece_moves(int square, const board& comp);
// board piece_moves_for_array(bool direction,int square,const board& comp);
//
//
//
// void init_vec_pext_tables();
//
// #endif //HNEFATAFL_PEXT_H
