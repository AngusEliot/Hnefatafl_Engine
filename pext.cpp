// #include "types.h"
// // #include <vector>
// #include "pext.h"
// #include "io.h"
// #include <iostream>
// #include <immintrin.h>
//
//
// sdim<board,123904> PEXT_H_TABLE;
// sdim<board,123904> PEXT_V_TABLE;
//
//
//
// board gen_board_combo(const bool direction, const int square,const ulln combonum){
// 	const board mask{(direction==horizontal?PEXT_H_MASKS[square]:PEXT_V_MASKS[square])};
// 	board c{};
// 	c.b1=_pdep_u64(combonum>>_popcnt64(mask.b2),mask.b1);
// 	c.b2=_pdep_u64(combonum,mask.b2);
// 	return c;
//
// 	//((square < 64) ? c.b1 : c.b2) |= piecemasks[square];
// }
//
//
//
//
// ulln gen_pext_index(board combo,board mask){ //generalised for both horizontal and vertical
//     ulln ind{_pext_u64(combo.b2,mask.b2)};
//     ind|= (_pext_u64(combo.b1,mask.b1)<<_popcnt64(mask.b2));
//
//     return ind;
// }
//
// // //important note: i have made it so that gen_pext_index is the direct inverse of gen_board_combo. therefore in gen_pext_array, it is unnecessary to calculate the pext value,
// // //and combonum can be used
//
//
//
//
//
//
//
//
// // board single_piece_moves(bool direction, int square, board comp){
// //     board moves{};
// //     int targ{};
// //     //will produce either vertical or horizontalsets
// //     if (direction==horizontal){
// //         const int nearest{ 11 * (square / 11) };
// //         targ=square-1;
// //         while ((targ>nearest-1) and ((((targ < 64) ? comp.b1 : comp.b2) & piecemasks[targ]) == 0))
// //             ((targ < 64) ? moves.b1 : moves.b2) |= piecemasks[targ];
//
// //             targ-=1;
//
// //         targ=square+1;
// //         while ((targ<nearest+11) and ((((targ < 64) ? comp.b1 : comp.b2) & piecemasks[targ]) == 0))
// //             ((targ < 64) ? moves.b1 : moves.b2) |= piecemasks[targ];
// //             std::cout << targ << '\n';
// //             targ+=1;
// //     }
//
// //     if (direction==vertical){
// //         targ=square-11;
// //         while ((targ>0) and ((((targ < 64) ? comp.b1 : comp.b2) & piecemasks[targ]) == 0))
// //             ((targ < 64) ? moves.b1 : moves.b2) |= piecemasks[targ];
// //             std::cout << targ << '\n';
// //             targ-=11;
//
// //         targ=square+11;
// //         while ((targ<121) and ((((targ < 64) ? comp.b1 : comp.b2) & piecemasks[targ]) == 0))
// //             ((targ < 64) ? moves.b1 : moves.b2) |= piecemasks[targ];
// //             std::cout << targ << '\n';
// //             targ+=11;
// //     }
// //     return moves;
// // }
//
//
//
// board piece_moves_for_array(const bool direction,const int square,const board& comp) {
//     board moves{};
//     if (direction==horizontal){
//         const int nearest{ 11 * (square / 11) };
//         for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
//             if (((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) == 0) {
//                 ((targ < 64) ? moves.b1 : moves.b2) |= PIECE_MASKS[targ];
//                 continue;
//             }
//             break;
//         }
//         for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
//             if (((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) == 0) {
//                 ((targ < 64) ? moves.b1 : moves.b2) |= PIECE_MASKS[targ];
//                 continue;
//             }
//             break;
//         }
//     }
//
//     if (direction==vertical){
//         for (int targ{ square - 11 }; targ > -1; targ -= 11) { //up
//             if (((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) == 0) {
//                 ((targ < 64) ? moves.b1 : moves.b2) |= PIECE_MASKS[targ];
//                 continue;
//             }
//             break;
//         }
//         for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
//             if (((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) == 0) {
//                 ((targ < 64) ? moves.b1 : moves.b2) |= PIECE_MASKS[targ];
//                 continue;
//             }
//             break;
//         }
//     }
//     //moves.b1^=PIECE_MASKS[60]; //take out the king square
//     return moves;
// }
//
//
//
//
// static void r_gen_pext_array(sdim<board,123904>& pextarr,const bool direction){ //this is only half.
//     for (int square{0};square<121;square++){
//         //for each square there are 1024 combinations
//         //store combo at: table[square*1024 + pextindex]
//         for (int combonum{0};combonum<1024;combonum++){
//             board combo{gen_board_combo(direction,square,combonum)};
//             pextarr[1024*square + combonum]= piece_moves_for_array(direction,square,combo);
//             //binoutput(piece_moves_for_array(direction,square,combo));
//             //could just pushback on a vector
//         }
//     }
// }
//
//
//
//
//
//
//
//
//
//
//
// void init_pext_tables() {
//     r_gen_pext_array(PEXT_H_TABLE,horizontal);
//     r_gen_pext_array(PEXT_V_TABLE,vertical);
// }
//
// board gen_single_piece_moves(int square, const board& comp) {
//     const board hmoves=PEXT_H_TABLE[gen_pext_index(comp,PEXT_H_MASKS[square])+1024*square];
//     const board vmoves=PEXT_V_TABLE[gen_pext_index(comp,PEXT_V_MASKS[square])+1024*square];
//     return board{hmoves|vmoves};
// }
//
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
//
//
//
//
// //
//
//
//
//
//
//
//
//
//
//
//
//
// // //overload subscripts for a dense thing idk
//
//
//
//
