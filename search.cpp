//
// Created by anguse on 30/04/2026.
//
#include <chrono>
#include <cmath>

#include "movegen.h"
#include "types.h"
#include "eval.h"

namespace Search {
    //search
    // struct Searcher {
    //     move best_at_root;
    //     std::vector<move> pv{};
    // };

    void scoremoves(std::vector<move>& moves) {

    }

    static void pickmove(std::vector<move>& moves, const int i) {
        int max=i;
        for (int m=i; m<moves.size(); m++) {
            if (moves[m].sortscore>moves[max].sortscore)
                max=m;
        }
        std::swap(moves[max], moves[i]);
    }



    inline double max(double a, double b) {
        return (a>b)?a:b;
    }
    //ideally, sort score integrated with move list, allowing very nice rearrangement (gets faster each time)
    //move generation like a python generator - uses static variables

    double Negamax_Alpha_Beta(gameboard&b, int depth, double alpha, double beta) { //removing colour param, i will include it in the eval
        if ((depth == 0) or is_terminal_node(b)) {
            return eval(b);
        } //a check is costly

        std::vector<move> allmoves=move_gen::all_moves_simple(b);
        double value = -INFINITY;
        for (int i=0; i<allmoves.size(); i++) {
            pickmove(allmoves, i);
            move currentmove=allmoves[i];
            makemove(b,currentmove);
            value = max(value,-Negamax_Alpha_Beta(b,depth,-beta,-alpha));
            alpha = max(alpha,value);
            unmakemove(b,currentmove);
            if (alpha>=beta) { //if what you just found is worse for them than their assured minimum
                break; //cut off
            }
        }
    }



    void IDDFS(gameboard& b, auto time) {
        const auto starttime=std::chrono::high_resolution_clock::now();
        int depth=0;
        const auto options = move_gen::all_moves_simple(b);

        while ((std::chrono::high_resolution_clock::now()-starttime)<time) {

            for (move m: options) {
                //getscore
            }
        }
    }
}

