// constexpr board c_gen_board_combo(bool direction, int square, ulln combonum){  constexpr pdep alternative
//     board mask{(direction==horizontal?PEXT_H_MASKS[square]:PEXT_V_MASKS[square])};
//     board result{};
//     ulln onebit{1};
//
//     do{
//         ulln lsb{mask.b2&-mask.b2};
//         mask.b2 &= ~lsb;
//         ulln isset{combonum&onebit};
//         result.b2|=isset?lsb:0;
//         onebit<<=1;
//     }while (mask.b2);
//
//     do{
//         ulln lsb{mask.b1&-mask.b1};
//         mask.b1 &= ~lsb;
//         ulln isset{combonum&onebit};
//         result.b1|=isset?lsb:0;
//         onebit<<=1;
//     }while (mask.b1);
//
//     return result;
//     //get lsb of mask
//     //set that bit with the bit at bbpos
//     //update bbpos by 1
// }


// constexpr ulln c_pext_index(const board& src, board mask){ //constexpr pext alternative
//     ulln result{0};
//     ulln onebit{1};
//     //condensing the bits to the right, start with a bit at the right end, then move it
//     do{
//         const ulln lsb{mask.b2&-mask.b2}; //get just the lsb of the mask
//         mask.b2 &= ~lsb;
//         const bool isset = lsb&src.b2; //check if that bit is set in the source
//         result|=isset?onebit:0; //if that bit is set,set in result
//         onebit<<=1; //move to the next bit position
//     } while (mask.b2);
//     //just repeat for the higher end of the mask and src
//     do{
//         const ulln lsb{mask.b1&-mask.b1};
//         mask.b1 &= ~lsb;
//         const bool isset= lsb&src.b1;
//         result|=isset?onebit:0;
//         onebit<<=1;
//     } while (mask.b1);
//     return result;
// }

// constexpr board single_piece_moves(const bool direction,const int square,const board& comp) { constexpr movegen function for pext array
//     board moves{};
//     if (direction==horizontal){
//         const int nearest{ 11 * (square / 11) };
//         for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
//             if ((((targ < 64) ? comp.b1 : comp.b2) & piecemasks[targ]) == 0) {
//                 ((targ < 64) ? moves.b1 : moves.b2) |= piecemasks[targ];
//                 continue;
//             }
//             break;
//         }
//         for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
//             if ((((targ < 64) ? comp.b1 : comp.b2) & piecemasks[targ]) == 0) {
//                 ((targ < 64) ? moves.b1 : moves.b2) |= piecemasks[targ];
//                 continue;
//             }
//             break;
//         }
//     }
//
//     if (direction==vertical){
//         for (int targ{ square - 11 }; targ > -1; targ -= 11) { //up
//             if ((((targ < 64) ? comp.b1 : comp.b2) & piecemasks[targ]) == 0) {
//                 ((targ < 64) ? moves.b1 : moves.b2) |= piecemasks[targ];
//                 continue;
//             }
//             break;
//         }
//         for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
//             if ((((targ < 64) ? comp.b1 : comp.b2) & piecemasks[targ]) == 0) {
//                 ((targ < 64) ? moves.b1 : moves.b2) |= piecemasks[targ];
//                 continue;
//             }
//             break;
//         }
//     }
//     return moves;
// }

// constexpr inline sdim<board,123904> gen_pext_array(const bool direction){ //constexpr pext array generator
//
//     sdim<board,123904> pext_table{};
//     for (int square{0};square<121;square++){
//         //for each square there are 1024 combinations
//         //store combo at: table[square*1024 + pextindex]
//         for (int combonum{0};combonum<1024;combonum++){
//             board combo{c_gen_board_combo(direction,square,combonum)};
//             pext_table[1024*square + combonum]= single_piece_moves(direction,square,combo);
//             //could just pushback on a vector
//         }
//     }
//     return pext_table;
// }