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

    //ideally, sort score integrated with move list, allowing very nice rearrangement (gets faster each time)
    //move generation like a python generator - uses static variables

    double Negamax_Alpha_Beta(gameboard&b, int depth, double alpha, double beta) { //removing colour param, i will include it in the eval
        if ((depth == 0) or is_terminal_node(b)) {
            return eval(b);
        } //a check is costly

        double score=0;
        std::vector<move> allmoves=nobreak(b);
        double max = -INFINITY;
        for (int i=0; i<allmoves.size(); i++) {
            pickmove(allmoves, i);
            move currentmove=allmoves[i];
            makemove(b,currentmove);
            double value = max(value,-Negamax_Alpha_Beta(b,depth,-beta,-alpha));
            alpha=max(alpha,value);
            unmakemove(b,currentmove);
            if (alpha>=beta) {
                break;
            }

        }
    }

    // function negamax(node, depth, α, β, color) is
    //     if depth = 0 or node is a terminal node then
    //         return color × the heuristic value of node
    //
    //     childNodes := generateMoves(node)
    //     childNodes := orderMoves(childNodes)
    //     value := −∞
    //     foreach child in childNodes do
    //         value := max(value, −negamax(child, depth − 1, −β, −α, −color))
    //         α := max(α, value)
    //         if α ≥ β then      <------ if what you just found is worse for them tna their best option?
    //             break (* cut-off *)
    //     return value

    void IDDFS(gameboard& b, auto time) {
        const auto starttime=std::chrono::high_resolution_clock::now();
        int depth=0;
        auto options = nobreak(b);

        while ((std::chrono::high_resolution_clock::now()-starttime)<time) {

            for (move m: options) {
                //getscore
            }
        }
    }
}

