//
// Created by anguse on 30/04/2026.
//
#include "movegen.h"
#include "types.h"
#include "eval.h"

//search
struct Searcher {
    move best_at_root{};
    std::vector<move> pv{};
};


int getmaxindex(std::vector<int>& vec) {
    int maxv=0;
    int maxindex=0;
    for (int m=0; m<vec.size(); m++) {
        if (vec[m]>maxv) {
            maxv=vec[m];
            maxindex=m;
        }
    }
    return maxindex;
}




//alpha-beta

std::vector<int> scoremoves() {

}

void IDDFS(gameboard& b, int time) {

}




double Negamax_Alpha_Beta(gameboard&b, int depth, double alpha, double beta) { //removing colour param, i will include it in the eval
    if ((depth == 0) or is_terminal_node(b)) {
        return eval(b);
    } //a check is costly

    double score=0;
    std::vector<move> allmoves=nobreak(b);
    std::vector<int> sortscores=scoremoves();
    for (int m=0; m<sortscores.size(); m++) {
        int bestindex=getmaxindex(sortscores);
        move currentmove=allmoves[bestindex];
        sortscores[bestindex]=0;





    }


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

//for get best move, i can gen each option, then apply the function to them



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