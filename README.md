# Notes
## Move Generation
## Search
## Board representation
## Evaluation
## Engine
/id: do a 1ply, then 2 ply, then 3ply, ordering each as you go?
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
## Data structures


/*HEURISTICS
* distance to king of black pieces may be measured just as simple x + y dist not pythagorean dist
* shieldwall rule can essentially be ignored
* as part of move ordering, whether white or black wins count be included. or include this in the minimax. i think its failing because its lookin too far
*/





/*
PEXT BASELINE:

2^20 combos  *  121 squares  *  16 bytes per board  =  1.89GB of boards



PEXT IDEA 1:

A lot of the 2^20 combinations arent unique. based on this, what if i had tow arrays. one which is all unique combos and their associated movesets,
and another array which maps the pext results to these.

There are about 81000 unique boards, so: <- findings from that spreadsheet
2^20 combos * 121 squares * 4 bytes (because there are more than 2^16 combos) = 484MB
81000 x 16 bytes= 1.24MB (minimal, but i dont think you can do that)

Adds up to about 500MB of PEXT

Bitfields are also relevant to this topic.



PEXT IDEA 2:

I could also split the PEXT table into rank and file. THis reduces the maths by a lot, to:
2 (121 * 2^10 * 16) = 3.9MB <- what i have now

This very much could be the best option, space time wise.
This would mean that to get all moves for a piece:
allmoves= mboards[pext(board,hmasks[square])] | mboards[pext(board,vmasks[square])]



PEXT IDEA 3:

I could take a hybrid approach, precalculating SOME moves and not others. This would allow me to masively reduce the amount of ram used.

//game object that stores the top level info, like timer, player names etc
//gameboard object, which is all anyone needs to see to be able to play
//engine object, which basically just picks moves (maybe no need for this to be a class?)
//maybe a 'danger' checker for how good a pieces position is



FOR ALL IDEAS:
I should probably use __uint128_t, but depending on banchmarks i may stay with my struct.

I should also replace all iterations through set bits with __builtin_ctzl, which i think is faster. Notably this does work with __uint128_t.
To pair with count-leading-zeros, i will use var&-var


//TODO: make the whole pext gen process constexpr,


//direction,distance, start

// Created by Angus Eliot on 24/04/2026.
//
*/
## UI
Im not sure how i would want the ui to work, and whether i should focus on that first. \
It would be nice to not do insane string processing.
A basic web thing with js for ts?\
FXTUI could be cool - a nice way to do KB/interactive display stuff. could do multithreaded stuff, one on ui other on processing


#intrinsics -
__m128i _mm_xor_si128 (__m128i a, __m128i b 