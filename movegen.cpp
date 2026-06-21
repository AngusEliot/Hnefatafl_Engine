#include <popcntintrin.h>
#include <vector>
#include "types.h"
//#include "io.h"
#include <iostream>

#include "io.h"

static int ctzl(const board&b) {

    if (b.b2==0) { //if lower load is empty, just look at b1

        if (b.b1==0) return -1; //prevents undefined behaviour
        return 63-__builtin_ctzll(b.b1);
    }
    return 127-__builtin_ctzll(b.b2); //ctzl counts from the right, so i have to do 127/63 - ctzl
}

static void gen_king_moves(const gameboard&b,std::vector<move>&list) { //the king has different rules for movegen, so seperate function
    const int square{b.kingpos};
    const board comp{b.boards[blk]|b.boards[wht]};
    const int nearest{ 11 * (square / 11) };
    for (int targ{ square - 11 }; targ >-1; targ -= 11) { //up
        if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
        list.push_back({ square,targ });
    }
    for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
        if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
        list.push_back({ square,targ });
    }
    for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
        if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
        list.push_back({ square,targ });
    }
    for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
        if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
        list.push_back({ square,targ });
    }
}

std::vector<move> allmovesgen(const gameboard& b) {
    std::vector<move> list{};
    board target;
    if (b.turn) {
        target=b.boards[wht];
        list.reserve(100);
        gen_king_moves(b,list);
    }
    else {
        target=b.boards[blk];
        list.reserve(150);
    }
    const board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
    while (target.b1|target.b2) {
        const int square{ctzl(target)};
        const int nearest{ 11 * (square / 11) };
        for (int targ{ square - 11 }; targ >-1; targ -= 11) { //up
            if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
            list.push_back({ square,targ });
        }
        for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
            if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
            list.push_back({ square,targ });
        }
        for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
            if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
            list.push_back({ square,targ });
        }
        for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
            if ((targ < 64 ? comp.b1 : comp.b2) & PIECE_MASKS[targ]) break;
            list.push_back({ square,targ });
        }

        (square<64?target.b1:target.b2)^=PIECE_MASKS[square];
    }
    return list;
}


std::vector<move> lessbranch(const gameboard&b) {
    std::vector<move> list{};
    board target{b.boards[b.turn]};
    list.reserve(150);
    if (b.turn) gen_king_moves(b,list);
    const board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
    while (target) {
        const int square{ctzl(target)};
        const int nearest{ 11 * (square / 11) };
        for (int targ{ square - 11 }; targ >-1; targ -= 11) { //up
            if (comp&BIG_PIECE_MASKS[targ]) break;
            list.push_back({ square,targ });
        }
        for (int targ{ square + 11 }; targ < 121; targ += 11) { //down
            if (comp&BIG_PIECE_MASKS[targ]) break;
            list.push_back({ square,targ });
        }
        for (int targ{ square - 1 }; targ > nearest - 1; targ -= 1) { //left
            if (comp&BIG_PIECE_MASKS[targ]) break;
            list.push_back({ square,targ });
        }
        for (int targ{ square + 1 }; targ < nearest + 11; targ += 1) { //right
            if (comp&BIG_PIECE_MASKS[targ]) break;
            list.push_back({ square,targ });
        }
        target^=BIG_PIECE_MASKS[square];
    }
    return list;

}

uchar takesonmove(const gameboard&b, int to) {
    uchar flags=0;
    const board&teammate{b.boards[b.turn]}; //if its 0 its black if its 1 its white
    const board&enemy{b.boards[1-b.turn]};
    const int nearest{ 11 * (to / 11) };
    if (((to-22)>-1) && (enemy&BIG_PIECE_MASKS[to-11]) && (teammate&BIG_PIECE_MASKS[to-22])) {
        flags|=(1<<up);
    }
    if (((to+22)<121) && (enemy&BIG_PIECE_MASKS[to+11]) && (teammate&BIG_PIECE_MASKS[to+22])) {
        flags|=(1<<down);
    }
    if (((to-2)>nearest -1) && (enemy&BIG_PIECE_MASKS[to-1]) && (teammate&BIG_PIECE_MASKS[to-2])) {
        flags|=(1<<left);
    }
    if (((to+2)<nearest+11) && (enemy&BIG_PIECE_MASKS[to+1]) && (teammate&BIG_PIECE_MASKS[to+2])) {
        flags|=(1<<right);
    }
    return flags;

}

void applytakes(gameboard&b,const newmove m) {
    board&enemy{b.boards[1-b.turn]};
    if (m.capture(up)) enemy^=BIG_PIECE_MASKS[m.start-11];
    if (m.capture(down)) enemy^=BIG_PIECE_MASKS[m.start+11];
    if (m.capture(left)) enemy^=BIG_PIECE_MASKS[m.start-1];
    if (m.capture(right)) enemy^=BIG_PIECE_MASKS[m.start+1];
}


std::vector<move> nobreak(const gameboard& b) {
    std::vector<move> list{};
    board target{b.boards[b.turn]};
    list.reserve(150);
    if (b.turn) gen_king_moves(b,list);
    const board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
    while (target) {
        const int square{ctzl(target)};
        const int nearest{ 11 * (square / 11) };
        for (int targ{ square - 11 }; (targ >-1) && !(comp&BIG_PIECE_MASKS[targ]); targ -= 11) { //up
            list.push_back({ square,targ });
        }
        for (int targ{ square + 11 }; (targ < 121 ) && !(comp&BIG_PIECE_MASKS[targ]); targ += 11) { //down
            list.push_back({ square,targ });
        }
        for (int targ{ square - 1 }; (targ > nearest - 1 ) && !(comp&BIG_PIECE_MASKS[targ]); targ -= 1 ) { //left
            list.push_back({ square,targ });
        }
        for (int targ{ square + 1 }; (targ < nearest + 11 ) && !(comp&BIG_PIECE_MASKS[targ]); targ += 1 ) { //right
            list.push_back({ square,targ });
        }
        target^=BIG_PIECE_MASKS[square];
    }
    return list;
}


