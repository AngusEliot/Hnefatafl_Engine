//
// Created by anguse on 27/04/2026.
//

#ifndef HNEFATAFL_CURRENT_ENGINE_H
#define HNEFATAFL_CURRENT_ENGINE_H

#include "types.h"



struct Engine {
    Engine();
    double Analyze();
    move GetEngineMove();

};

//id: do a 1ply, then 2 ply, then 3ply, ordering each as you go?
//do a 1 ply, order them, do a 2 ply, order each subtree, continue?

//i think i get basic iddfs, but im stuck on how you can use move ordering with it




//omg since it was searching to a fixed depth, and only evaluating at the end, when it is one move away from winning, it literally doestn see it


//the logic is very circular. you need one to do the other.




//until time limit:
    //search(depth++,info from previous search)

//in alpha beta, the last move sequence searched is the best one?


//obj 1, get in the transposition table
//it looks like everything is dependant on that


//ID with TT seems good to me

#endif //HNEFATAFL_CURRENT_ENGINE_H
