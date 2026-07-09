//
// Created by Angus Eliot on 22/06/2026.
//


// std::vector<move> allmovesgen(const gameboard& b) {
//     std::vector<move> list{};
//     board target;
//     if (b.turn) {
//         target=b.boards[wht];
//         list.reserve(100);
//         gen_king_moves(b,list);
//     }
//     else {
//         target=b.boards[blk];
//         list.reserve(150);
//     }
//     const board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
//     while (target.b1|target.b2) {
//         const int square{ctzl(target)};
//         const int nearest{ 11 * (square / 11) };
//         for (int targ{ square - 11 }; targ >-1; targ -= 11) { //up
//             if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
//             list.push_back({ square,targ });
//         }
//         for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
//             if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
//             list.push_back({ square,targ });
//         }
//         for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
//             if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
//             list.push_back({ square,targ });
//         }
//         for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
//             if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
//             list.push_back({ square,targ });
//         }
//
//         (square<64?target.b1:target.b2)^=PIECE_MASKS[square];
//     }
//     return list;
// }
//
//
// std::vector<move> lessbranch(const gameboard&b) {
//     std::vector<move> list{};
//     board target{b.boards[b.turn]};
//     list.reserve(150);
//     if (b.turn) gen_king_moves(b,list);
//     const board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
//     while (target) {
//         const int square{ctzl(target)};
//         const int nearest{ 11 * (square / 11) };
//         for (int targ{ square - 11 }; targ >-1; targ -= 11) { //up
//             if (comp&BIG_PIECE_MASKS[targ]) break;
//             list.push_back({ square,targ });
//         }
//         for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
//             if (comp&BIG_PIECE_MASKS[targ]) break;
//             list.push_back({ square,targ });
//         }
//         for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
//             if (comp&BIG_PIECE_MASKS[targ]) break;
//             list.push_back({ square,targ });
//         }
//         for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
//             if (comp&BIG_PIECE_MASKS[targ]) break;
//             list.push_back({ square,targ });
//         }
//         target^=BIG_PIECE_MASKS[square];
//     }
//     return list;
//
//}