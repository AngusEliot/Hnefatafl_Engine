#include "types.h"
#include "pext.h"
#include <vector>
#include <iostream>
#include <popcntintrin.h>
#include "io.h"
//3 types:
//1. standard raycast movegen
//2. pext returning vecotr of boards
//3. pext returning vecotr of moves



static constexpr board KMASK{0b0000000000000000000000000000000000000000000000000100000000010100,0b0000000100000000000000000000000000000000000000000000000000000000};
std::vector<board> mgen_type_2(gameboard&b) {
    board moves_for{(b.turn==0)?b.boards[blk]:b.boards[wht]};
    board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
    std::vector<board> moves{};
    moves.reserve(__builtin_popcount(moves_for.b1)+__builtin_popcount(moves_for.b2));
    while (moves_for.b1!=0) {
        const int pos{63-__builtin_ctzl(moves_for.b1)};
        moves.push_back(gen_single_piece_moves(pos,comp));
        moves_for.b1^=moves_for.b1&-moves_for.b1;
    }
    while (moves_for.b2!=0) {
        const int pos{120-__builtin_ctzl(moves_for.b2)};
        moves.push_back(gen_single_piece_moves(pos,comp));
        moves_for.b2^=moves_for.b2&-moves_for.b2;
    }
    if (b.turn==1) { //king
        const board kcomp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};


        //if (static_cast<bool>(kmoves & KMASK) and b.kingpos!=60) kmoves.b1|=PIECE_MASKS[60];
        //if theres something set adjacent to it, and the king is not on ksq
        moves.push_back(gen_single_piece_moves(b.kingpos,kcomp));
    }
    return moves;
}

//there are 57 squares in b2
//that means that there are another 7 trailing zeros


inline static int ctzl(const board&b) {
    if (b.b2==0) {
        if (b.b1==0) return -1;
        return 63-__builtin_ctzl(b.b1);
    }
    return 127-__builtin_ctzl(b.b2);

    //const int low{__builtin_ctzl(b.b2)};
    //return (low>>6)*(127-low)     +       (1-(low>>6))*(63-__builtin_ctzl(b.b1)) ;
    //if (low>>6)==0, return 127-low
    //if low(>>6)==1, return 63-ctzl(b1)

    //ctzl rihht shifted by 6 gives you a boolean for if the lower board is empty
}
//if lower is 64, ctzl b1
//to check for an empty bottom board, you can and it with piecemasks[64]

inline static void clear_lsb(board&b) {
    if (b.b2!=0) b.b2^=b.b2&-b.b2;
    else b.b1^=b.b1&-b.b1;
}








static void gen_king_moves(const gameboard&b,std::vector<move>&list) {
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
    //
    if (b.turn) {
        target=b.boards[wht];
        list.reserve(100);
        gen_king_moves(b,list);
    }
    else {
        target=b.boards[blk];
        list.reserve(150);
    }
    //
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
//after the if break:
//if its for the king,
//would do it for kboard, then change what target is




std::vector<move> how_i_want_it_to_work(const gameboard &b) {
    std::vector<move> list{};
    board moves_for;
    if (b.turn) {
        moves_for=b.boards[wht];
        list.reserve(100);
        gen_king_moves(b,list);
    }
    else {
        moves_for=b.boards[blk];
        list.reserve(150);
    }
    const board comp{b.boards[blk] | b.boards[wht] | b.boards[kng] | b.boards[ksq]};
    while (moves_for.b1|moves_for.b2) {
        const int pos{ctzl(moves_for)};
        board piece_moves{gen_single_piece_moves(pos, comp)};
        while (piece_moves.b1|piece_moves.b2) {
            const int mto{ctzl(piece_moves)};
            list.push_back(move{pos, mto});
            (mto < 64 ? piece_moves.b1 : piece_moves.b2) ^= PIECE_MASKS[mto];
        }
        (pos < 64 ? moves_for.b1 : moves_for.b2) ^= PIECE_MASKS[pos];
    }
    return list;
}






std::vector<move> from_vect_pext(const gameboard&b) {
    board moves_for{(b.turn==0)?b.boards[blk]:b.boards[wht]};
    const board comp{b.boards[blk]|b.boards[wht]|b.boards[kng]|b.boards[ksq]};
    std::vector<move> moves{};
    moves.reserve(150);
    while (moves_for!=0) {
        const int pos{120-ctzl(moves_for)};
        for (move m:PEXT_H_VEC_TABLE[gen_pext_index(comp,PEXT_H_MASKS[pos])+1024*pos]) moves.push_back(m);
        for (move m:PEXT_V_VEC_TABLE[gen_pext_index(comp,PEXT_V_MASKS[pos])+1024*pos]) moves.push_back(m);
        clear_lsb(moves_for);

    }
    return moves;
}

//all pieces can go over, but not stop on the throne
//pext for shield wall checking and stuff?


//remove form the mask, and just on movegen: if piece is not king, remove the middel square form the computed moves
//for the msets in pext, just always remove the king square. if moves for a king are being generated, you can put it back


//remove throne from blockers. this means that when a pieces mvoes get decided, it can move on and past the throne if it is empty
//always remove the king square from the pext move set. this solves the problem
//then, when a king's moves are calcuated, the throne can be re-added