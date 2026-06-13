#include <popcntintrin.h>
#include <vector>
#include "types.h"
//#include "io.h"
//#include <iostream>

static int ctzl(const board&b) {
    if (b.b2==0) { //if lower load is empty, just look at b1
        if (b.b1==0) return -1; //prevents undefined behaviour
        return 63-__builtin_ctzl(b.b1);
    }
    return 127-__builtin_ctzl(b.b2); //ctzl counts from the right, so i have to do 127/63 - ctzl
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


