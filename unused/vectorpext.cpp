// #include "types.h"
// #include <vector>
// #include "pext.h"
// #include "io.h"
// #include <iostream>
// #include <immintrin.h>
//
//
//
// std::vector<std::vector<move>> PEXT_H_VEC_TABLE;
// std::vector<std::vector<move>> PEXT_V_VEC_TABLE;
//
//
//
//
//
// std::vector<move> vec_piece_moves_for_array(const bool direction,const int square,const board& comp) {
//     std::vector<move> moves{};
//     moves.reserve(20);
//     if (direction==horizontal){
//         const int nearest{ 11 * (square / 11) };
//         for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
//             if (((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) == 0) {
//                 moves.push_back(move{square,targ});
//                 continue;
//             }
//             break;
//         }
//         for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
//             if (((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) == 0) {
//                 moves.push_back(move{square,targ});
//                 continue;
//             }
//             break;
//         }
//     }
//
//     if (direction==vertical){
//         for (int targ{ square - 11 }; targ > -1; targ -= 11) { //up
//             if (((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) == 0) {
//                 moves.push_back(move{square,targ});
//                 continue;
//             }
//             break;
//         }
//         for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
//             if (((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) == 0) {
//                 moves.push_back(move{square,targ});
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
// static void vec_gen_pext_array(std::vector<std::vector<move>>& pextarr,const bool direction){ //this is only half.
//     pextarr.reserve(123904);
//     for (int square{0};square<121;square++){
//         //for each square there are 1024 combinations
//         //store combo at: table[square*1024 + pextindex]
//         for (int combonum{0};combonum<1024;combonum++){
//             board combo{gen_board_combo(direction,square,combonum)};
//             pextarr.push_back(vec_piece_moves_for_array(direction,square,combo));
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
// void init_vec_pext_tables() {
//     vec_gen_pext_array(PEXT_H_VEC_TABLE,horizontal);
//     vec_gen_pext_array(PEXT_V_VEC_TABLE,vertical);
// }
//
// board vec_single_piece_moves(int square, const board& comp) {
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
