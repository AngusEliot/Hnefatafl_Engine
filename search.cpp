//
// Created by anguse on 30/04/2026.
//
#include "movegen.h"
#include "types.h"

//search
struct Searcher {
    move best_at_root{};
    std::vector<move> pv{};
};

//alpha-beta

void IDDFS(gameboard& b, int time) {

}


// double alphabeta(gameboard& b,double alpha,double beta,int dl) {
//     if (dl==0) return eval(b); //eval function has colour built in to it
//     double best=-100000000;
//     for (move m:allmovesgen(b)) {
//
//         double score=-alphabeta(b)
//     }
//
// }