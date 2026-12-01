//
// Created by anguse on 30/04/2026.
//
// #include <chrono>
// #include <cmath>
//
// #include "movegen.h"
// #include "types.h"
// #include "eval.h"
// #include "tt.h"
//
// namespace search {
//     //search
//     // struct Searcher {
//     //     move best_at_root;
//     //     std::vector<move> pv{};
//     // };
//
//     void scoremoves(std::vector<move>& moves) {
//
//     }
//
//     static void pickmove(std::vector<move>& moves, const int i) {
//         int max=i;
//         for (int m=i; m<moves.size(); m++) {
//             if (moves[m].sortscore>moves[max].sortscore)
//                 max=m;
//         }
//         std::swap(moves[max], moves[i]);
//     }
//
//
//
//     inline int max(int a, int b) {
//         return (a>b)?a:b;
//     }
//
//     //ideally, sort score integrated with move list, allowing very nice rearrangement (gets faster each time)
//     //move generation like a python generator - uses static variables
//
//     int Negamax_Alpha_Beta(gameboard&b, const int depth, int alpha, int beta) { //removing colour param, i will include it in the eval
//         int alpha_orig=alpha;
//         tt::tt_entry entry =tt::lookup(b.hash);//check for value in tt
//
//
//
//         if ((depth == 0) or is_terminal_node(b)) {
//             return eval(b);
//         } //a check is costly
//
//         std::vector<move> allmoves=move_gen::all_moves_simple(b);
//         int value = std::numeric_limits<int>::max();
//         for (int i=0; i<allmoves.size(); i++) {
//             pickmove(allmoves, i);
//             move currentmove=allmoves[i];
//             makemove(b,currentmove);
//             value = max(value,-Negamax_Alpha_Beta(b,depth-1,-beta,-alpha));
//             alpha = max(alpha,value);
//             unmakemove(b,currentmove);
//             if (alpha>=beta) { //if what you just found is worse for them than their assured minimum
//                 break; //cut off
//             }
//             //alpha is lower bound for YOU to consider it.
//             //beta is upper bound, because otherwise its too good and opponent wont let you pick it
//             //alpha is your assured minimum
//             //beta is their assured minimum
//             entry.score=value;
//             if (value>=beta) entry.type=tt::LOWER_BOUND;
//             else if (value<=alpha_orig) entry.type=tt::UPPER_BOUND;
//             else entry.type=tt::EXACT;
//             entry.hash=b.hash;
//             entry.depth=static_cast<short>(depth);
//             tt::store(entry);
//         }
//
//
//         // (* Transposition Table Store; node is the lookup key for ttEntry *)
//         // ttEntry.value := value
//         // if value ≤ alphaOrig then
//         //     ttEntry.flag := UPPERBOUND
//         // else if value ≥ β then
//         //     ttEntry.flag := LOWERBOUND
//         // else
//         //     ttEntry.flag := EXACT
//         // ttEntry.depth := depth
//         // ttEntry.is_valid := true
//         // transpositionTableStore(node, ttEntry)
//
//
//
//
//         //store_in_tt()
//         return value;
//     }
//
//
//
//     void IDDFS(gameboard& b, auto time) {
//         const auto starttime=std::chrono::high_resolution_clock::now();
//         int depth=0;
//         const auto options = move_gen::all_moves_simple(b);
//
//         while ((std::chrono::high_resolution_clock::now()-starttime)<time) {
//
//             for (move m: options) {
//                 //getscore
//             }
//         }
//     }
// }
//
//
// namespace search {
//     //search
//     // struct Searcher {
//     //     move best_at_root;
//     //     std::vector<move> pv{};
//     // };
//
//     void scoremoves(std::vector<move>& moves) {
//
//     }
//
//     static void pickmove(std::vector<move>& moves, const int i) {
//         int max=i;
//         for (int m=i; m<moves.size(); m++) {
//             if (moves[m].sortscore>moves[max].sortscore)
//                 max=m;
//         }
//         std::swap(moves[max], moves[i]);
//     }
//
//
//
//     inline int max(int a, int b) {
//         return (a>b)?a:b;
//     }
//
//     //ideally, sort score integrated with move list, allowing very nice rearrangement (gets faster each time)
//     //move generation like a python generator - uses static variables
//
//     int Negamax_Alpha_Beta(gameboard&b, const int depth, int alpha, int beta) { //removing colour param, i will include it in the eval
//         int alpha_orig=alpha;
//         tt::tt_entry entry =tt::lookup(b.hash);//check for value in tt
//
//
//
//         if ((depth == 0) or is_terminal_node(b)) {
//             return eval(b);
//         } //a check is costly
//
//         std::vector<move> allmoves=move_gen::all_moves_simple(b);
//         int value = std::numeric_limits<int>::max();
//         for (int i=0; i<allmoves.size(); i++) {
//             pickmove(allmoves, i);
//             move currentmove=allmoves[i];
//             makemove(b,currentmove);
//             value = max(value,-Negamax_Alpha_Beta(b,depth-1,-beta,-alpha));
//             alpha = max(alpha,value);
//             unmakemove(b,currentmove);
//             if (alpha>=beta) { //if what you just found is worse for them than their assured minimum
//                 break; //cut off
//             }
//             //alpha is lower bound for YOU to consider it.
//             //beta is upper bound, because otherwise its too good and opponent wont let you pick it
//             //alpha is your assured minimum
//             //beta is their assured minimum
//             entry.score=value;
//             if (value>=beta) entry.type=tt::LOWER_BOUND;
//             else if (value<=alpha_orig) entry.type=tt::UPPER_BOUND;
//             else entry.type=tt::EXACT;
//             entry.hash=b.hash;
//             entry.depth=static_cast<short>(depth);
//             tt::store(entry);
//         }
//
//
//         // (* Transposition Table Store; node is the lookup key for ttEntry *)
//         // ttEntry.value := value
//         // if value ≤ alphaOrig then
//         //     ttEntry.flag := UPPERBOUND
//         // else if value ≥ β then
//         //     ttEntry.flag := LOWERBOUND
//         // else
//         //     ttEntry.flag := EXACT
//         // ttEntry.depth := depth
//         // ttEntry.is_valid := true
//         // transpositionTableStore(node, ttEntry)
//
//
//
//
//         //store_in_tt()
//         return value;
//     }
//
//
//
//     void IDDFS(gameboard& b, auto time) {
//         const auto starttime=std::chrono::high_resolution_clock::now();
//         int depth=0;
//         const auto options = move_gen::all_moves_simple(b);
//
//         while ((std::chrono::high_resolution_clock::now()-starttime)<time) {
//
//             for (move m: options) {
//                 //getscore
//             }
//         }
//     }
// }
//
