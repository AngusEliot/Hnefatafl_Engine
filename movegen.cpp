#include <popcntintrin.h>
#include <vector>
#include "types.h"
#include "array"
#include "tt.h"
#include <iostream>
#include "io.h"
#include "movegen.h"
#include "pext.h"

namespace move_gen {
    static int ctzl(const board&b) {
        if (b.low==0) { //if lower load is empty, just look at high
            if (b.high==0) return -1; //prevents undefined behaviour
            return 63-__builtin_ctzll(b.high);
        }
        return 127-__builtin_ctzll(b.low); //ctzl counts from the right, so i have to do 127/63 - ctzl
    }

    u8 gen_takes(const gameboard&b, int to) {
        u8 caps{};
        const board&teammate{b.boards[b.turn]}; //if its 0 its black if its 1 its white
        const board&enemy{b.boards[1-b.turn]};
        const int nearest{ 11 * (to / 11) };
        if (((to-22)>-1) && (enemy&BIG_PIECE_MASKS[to-11]) && (teammate&BIG_PIECE_MASKS[to-22])) {
            caps|=(1<<up);
        }
        if (((to+22)<121) && (enemy&BIG_PIECE_MASKS[to+11]) && (teammate&BIG_PIECE_MASKS[to+22])) {
            caps|=(1<<down);
        }
        if (((to-2)>nearest -1) && (enemy&BIG_PIECE_MASKS[to-1]) && (teammate&BIG_PIECE_MASKS[to-2])) {
            caps|=(1<<left);
        }
        if (((to+2)<nearest+11) && (enemy&BIG_PIECE_MASKS[to+1]) && (teammate&BIG_PIECE_MASKS[to+2])) {
            caps|=(1<<right);
        }
        return caps;

    }

    void apply_takes(gameboard&b,const move m) {
        board&enemy{b.boards[1-b.turn]};
        if (m.caps&(1<<up)) {
            enemy^=BIG_PIECE_MASKS[m.start-11];
            b.hash^=tt::Z_PIECE_HASHES[1-b.turn][m.start-11];
        }
        if (m.caps&(1<<down)) {
            enemy^=BIG_PIECE_MASKS[m.start+11];
            b.hash^=tt::Z_PIECE_HASHES[1-b.turn][m.start+11];
        }
        if (m.caps&(1<<left)) {
            enemy^=BIG_PIECE_MASKS[m.start-1];
            b.hash^=tt::Z_PIECE_HASHES[1-b.turn][m.start-1];
        }
        if (m.caps&(1<<right)) {
            enemy^=BIG_PIECE_MASKS[m.start+1];
            b.hash^=tt::Z_PIECE_HASHES[1-b.turn][m.start+1];
        }
    }

    static void gen_king_moves(const gameboard&b,std::vector<move>&list) { //the king has different rules for movegen, so seperate function
        const int square{b.kingpos};
        const board comp{b.boards[BLK]|b.boards[WHT]};
        const int nearest{ 11 * (square / 11) };
        for (int targ{ square - 11 }; (targ >-1) && !(comp&BIG_PIECE_MASKS[targ]); targ -= 11) { //up
            list.emplace_back( square,targ,gen_takes(b,targ) );
        }
        for (int targ{ square + 11 }; (targ < 121 ) && !(comp&BIG_PIECE_MASKS[targ]); targ += 11) { //down
            list.emplace_back( square,targ,gen_takes(b,targ) );
        }
        for (int targ{ square - 1 }; (targ > nearest - 1 ) && !(comp&BIG_PIECE_MASKS[targ]); targ -= 1 ) { //left
            list.emplace_back( square,targ,gen_takes(b,targ) );
        }
        for (int targ{ square + 1 }; (targ < nearest + 11 ) && !(comp&BIG_PIECE_MASKS[targ]); targ += 1 ) { //right
            list.emplace_back( square,targ,gen_takes(b,targ) );
        }
    }

    std::vector<move> all_moves_simple(const gameboard& b) {
        std::vector<move> list{};
        board target{b.boards[b.turn]};
        list.reserve(150);
        if (b.turn) gen_king_moves(b,list);
        const board comp{b.boards[BLK]|b.boards[WHT]|b.boards[KNG]|b.boards[KSQ]};
        while (target) {
            const int square{ctzl(target)};
            const int nearest{ 11 * (square / 11) };
            for (int targ{ square - 11 }; (targ >=0) && !(comp&BIG_PIECE_MASKS[targ]); targ -= 11) { //up
                list.emplace_back( square,targ,gen_takes(b,targ) );
            }
            for (int targ{ square + 11 }; (targ < 121 ) && !(comp&BIG_PIECE_MASKS[targ]); targ += 11) { //down
                list.emplace_back( square,targ,gen_takes(b,targ) );
            }
            for (int targ{ square - 1 }; (targ > nearest - 1 ) && !(comp&BIG_PIECE_MASKS[targ]); targ -= 1 ) { //left
                list.emplace_back( square,targ,gen_takes(b,targ) );
            }
            for (int targ{ square + 1 }; (targ < nearest + 11 ) && !(comp&BIG_PIECE_MASKS[targ]); targ += 1 ) { //right
                list.emplace_back( square,targ,gen_takes(b,targ) );
            }
            target^=BIG_PIECE_MASKS[square];
        }
        return list;
    }

    std::vector<move> from_pext(const gameboard& b) {
        std::vector<move> list{};
        board pieces{b.boards[b.turn]};
        list.reserve(150);
        if (b.turn) gen_king_moves(b,list); //FIXME: do this pext style with something idk
        const board comp{b.boards[BLK]|b.boards[WHT]|b.boards[KNG]|b.boards[KSQ]};
        while (pieces) {
            const int square{ctzl(pieces)};
                board moves{pext::gen_single_piece_moves(comp,square)};
                while (moves) {
                    const int to{ctzl(moves)};
                    list.emplace_back( square,to,gen_takes(b,to));
                    moves^=BIG_PIECE_MASKS[to];
                }
            pieces^=BIG_PIECE_MASKS[square];
        }
        return list;
    }
}