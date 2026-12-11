//
// Created by anguse on 30/04/2026.
//
// #include <chrono>
// #include <cmath>
//
#include "movegen.h"
#include "gameboard.h"
#include "eval.h"
#include "tt.h"
#include "eval.h"

namespace search {
    //standard naive minimax
    constexpr int INF {std::numeric_limits<int>::max()};
    constexpr std::array<int,2> BWMUL{-1,1};

    int naiveMinimax(gameboard&b, const int depth) {
        if (depth == 0) {
            return eval::evaluation(b);
        }
        if (eval::defenders_win(b)) {
            return INF;
        }
        if (eval::attackers_win(b)) {
            return -INF;
        }

        if (b.turn == 0) {
            int score {-INF};
            for (move m: move_gen::from_pext(b)) {
                b.apply_move(m);
                b.flipturn();
                score = std::max(naiveMinimax(b, depth-1),score);
                b.flipturn();
                b.apply_move(m);
            }
            return score;
        }
        else {
            int score {INF};
            for (move m: move_gen::from_pext(b)) {
                b.apply_move(m);
                b.flipturn();
                score = std::min(naiveMinimax(b, depth-1),score);
                b.flipturn();
                b.apply_move(m);
            }
            return score;
        }
    }

    int naiveNegamax(gameboard&b, const int depth) {
        if (depth == 0) {
            return BWMUL[b.turn]*eval::evaluation(b);
        }
        if (eval::defenders_win(b)) {
            return BWMUL[b.turn] * INF;
        }
        if (eval::attackers_win(b)) {
            return BWMUL[b.turn] * -INF; //TODO: may have to deal with these
        }


        int score {std::numeric_limits<int>::min()};
        for (move m: move_gen::from_pext(b)) {
            b.apply_move(m);
            b.flipturn();
            score = std::max(naiveMinimax(b, depth-1),score);
            b.flipturn();
            b.apply_move(m);
        }
        return score;
    }


    static std::vector<int> score_moves(const std::vector<move>&moves) {
        std::vector<int> sortscores;
        sortscores.reserve(moves.size());
        for (move m: moves) {
            int score{0};
            if (m.is_king()) [[unlikely]] score+=3;
            score+=m.ncaps();
            sortscores.push_back(score); //this ordering is dumb asf
        }
        return sortscores;
    }



    static void pick_move(std::vector<move>& moves,std::vector<int>& sortscores, const int i) {
        int max=i;
        for (int m=i; m<moves.size(); m++) {
            if (sortscores[m]>sortscores[max]) [[unlikely]]
                max=m;
        }
        std::swap(moves[max], moves[i]);
        std::swap(sortscores[max], sortscores[i]);
    }

    //NOTE: initial call is alpha_beta_negamax( b ,depth ,-INF, INF)
    int alpha_beta_negamax(gameboard&b, const int depth,int alpha, int beta) {
        if (depth == 0) {
            return BWMUL[b.turn]*eval::evaluation(b);
        }
        if (eval::defenders_win(b)) {
            return BWMUL[b.turn] * INF;
        }
        if (eval::attackers_win(b)) {
            return BWMUL[b.turn] * -INF; //TODO: may have to deal with these
        }

        std::vector<move> moves{move_gen::from_pext(b)};
        std::vector<int> sort_scores{score_moves(moves)};
        int score {-INF};
        //you could have a sperate move scores array, then just swap both the move and its score?
        for (int i=0; i<moves.size(); i++) {
            pick_move(moves,sort_scores,i); //swaps best move into place
            b.apply_move(moves[i]);
            b.flipturn();
            score = std::max(alpha_beta_negamax(b, depth-1,-beta,-alpha),score);
            alpha=std::max(alpha,score);
            b.flipturn();
            b.apply_move(moves[i]);
            if (alpha>=beta) break;

            //score = max then if alpha greater than beta IS A REPLACEMENT for:     if score not in range. except its fial soft so it will return that out of bounds score
        }
        return score;
    }


    /* Motivation: you dont have to explore a branch, if you know that the opponent will never pick a move that leads there.
     *
     * alpha is maximizing players best
     * beta is minimizing players best
     *
     *
     *
     * My millionth attempt to understand alpha-beta
     * alpha and beta are like each sides max, which represents the minimum that each side is assured to get,
     * assuming the other side picks the worst possible moves for them.
     * one sides alpha becomes the others beta? the worst im assured is the best your assured
     *
     *
     *
     *
     */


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
}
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
