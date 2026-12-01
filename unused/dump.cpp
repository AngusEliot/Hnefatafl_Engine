// constexpr board coxtexpr_gen_board_combo(bool direction, int square, ulln combonum){  constexpr pdep alternative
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
//
//
//
//
// static constexpr board KMASK{0b0000000000000000000000000000000000000000000000000100000000010100,0b0000000100000000000000000000000000000000000000000000000000000000};
// std::vector<board> mgen_type_2(gameboard&b) {
//     board moves_for{(b.turn==0)?b.boards[blk]:b.boards[wht]};
//     board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
//     std::vector<board> moves{};
//     moves.reserve(__builtin_popcount(moves_for.b1)+__builtin_popcount(moves_for.b2));
//     while (moves_for.b1!=0) {
//         const int pos{63-__builtin_ctzl(moves_for.b1)};
//         moves.push_back(gen_single_piece_moves(pos,comp));
//         moves_for.b1^=moves_for.b1&-moves_for.b1;
//     }
//     while (moves_for.b2!=0) {
//         const int pos{120-__builtin_ctzl(moves_for.b2)};
//         moves.push_back(gen_single_piece_moves(pos,comp));
//         moves_for.b2^=moves_for.b2&-moves_for.b2;
//     }
//     if (b.turn==1) { //king
//         const board kcomp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
//
//
//         //if (static_cast<bool>(kmoves & KMASK) and b.kingpos!=60) kmoves.b1|=PIECE_MASKS[60];
//         //if theres something set adjacent to it, and the king is not on ksq
//         moves.push_back(gen_single_piece_moves(b.kingpos,kcomp));
//     }
//     return moves;
// }
//
//
// inline static void clear_lsb(board&b) {
//     if (b.b2!=0) b.b2^=b.b2&-b.b2;
//     else b.b1^=b.b1&-b.b1;
// }
// //there are 57 squares in b2
// //that means that there are another 7 trailing zeros



// std::vector<move> how_i_want_it_to_work(const gameboard &b) {
//     std::vector<move> list{};
//     board moves_for;
//     if (b.turn) {
//         moves_for=b.boards[wht];
//         list.reserve(100);
//         gen_king_moves(b,list);
//     }
//     else {
//         moves_for=b.boards[blk];
//         list.reserve(150);
//     }
//     const board comp{b.boards[blk] | b.boards[wht] | b.boards[kng] | b.boards[ksq]};
//     while (moves_for.b1|moves_for.b2) {
//         const int pos{ctzl(moves_for)};
//         board piece_moves{gen_single_piece_moves(pos, comp)};
//         while (piece_moves.b1|piece_moves.b2) {
//             const int mto{ctzl(piece_moves)};
//             list.push_back(move{pos, mto});
//             (mto < 64 ? piece_moves.b1 : piece_moves.b2) ^= PIECE_MASKS[mto];
//         }
//         (pos < 64 ? moves_for.b1 : moves_for.b2) ^= PIECE_MASKS[pos];
//     }
//     return list;
// }
//
//
//
//
//
//
// std::vector<move> from_vect_pext(const gameboard&b) {
//     board moves_for{(b.turn==0)?b.boards[blk]:b.boards[wht]};
//     const board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
//     std::vector<move> moves{};
//     moves.reserve(150);
//     while (moves_for!=0) {
//         const int pos{120-ctzl(moves_for)};
//         for (move m:PEXT_H_VEC_TABLE[gen_pext_index(comp,PEXT_H_MASKS[pos])+1024*pos]) moves.push_back(m);
//         for (move m:PEXT_V_VEC_TABLE[gen_pext_index(comp,PEXT_V_MASKS[pos])+1024*pos]) moves.push_back(m);
//         clear_lsb(moves_for);
//
//     }
//     return moves;
// }
//
// //all pieces can go over, but not stop on the throne
// //pext for shield wall checking and stuff?
//
//
// //remove form the mask, and just on movegen: if piece is not king, remove the middel square form the computed moves
// //for the msets in pext, just always remove the king square. if moves for a king are being generated, you can put it back
//
//
// //remove throne from blockers. this means that when a pieces mvoes get decided, it can move on and past the throne if it is empty
// //always remove the king square from the pext move set. this solves the problem
// //then, when a king's moves are calcuated, the throne can be re-added