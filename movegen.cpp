#include <popcntintrin.h>
#include <vector>
#include "array"
#include "tt.h"
#include <iostream>
#include "io.h"
#include "movegen.h"
#include "pext.h"
#include "gameboard.h"
#include "board.h"

namespace move_gen {
    using u8 = unsigned char;

    u8 gen_takes(const gameboard &b, const int to) {
        u8 caps{};
        const board teammate{b.turn?b.boards[WHT]|b.boards[KNG]:b.boards[BLK]}; //if its 0 its black if its 1 its white
        const board &enemy{b.boards[1 - b.turn]};
        if (((to - 22) >= 0) && (enemy & BIG_PIECE_MASKS[to - 11]) && (teammate & BIG_PIECE_MASKS[to - 22])) {
            caps |= (1 << up);
        }
        if (((to + 22) < 121) && (enemy & BIG_PIECE_MASKS[to + 11]) && (teammate & BIG_PIECE_MASKS[to + 22])) {
            caps |= (1 << down);
        }
        if (((to - 2) > LEFT_ROW_ENDS[to]) && (enemy & BIG_PIECE_MASKS[to - 1]) && (
                teammate & BIG_PIECE_MASKS[to - 2])) {
            caps |= (1 << left);
        }
        if (((to + 2) < RIGHT_ROW_ENDS[to]) && (enemy & BIG_PIECE_MASKS[to + 1]) && (
                teammate & BIG_PIECE_MASKS[to + 2])) {
            caps |= (1 << right);
        }
        return caps;
    }


    static void gen_king_moves(const gameboard &b, std::vector<move> &list) {
        //the king has different rules for movegen, so seperate function
        const int square{b.kingpos};
        const board comp{b.boards[BLK] | b.boards[WHT]};
        for (int targ{square - 11}; (targ > -1) && !(comp & BIG_PIECE_MASKS[targ]); targ -= 11) {
            //up
            list.emplace_back(square, targ, gen_takes(b, targ),0b00000011);
        }
        for (int targ{square + 11}; (targ < 121) && !(comp & BIG_PIECE_MASKS[targ]); targ += 11) {
            //down
            list.emplace_back(square, targ, gen_takes(b, targ),0b00000011);
        }
        for (int targ{square - 1}; (targ > LEFT_ROW_ENDS[square]) && !(comp & BIG_PIECE_MASKS[targ]); targ -= 1) {
            //left
            list.emplace_back(square, targ, gen_takes(b, targ),0b00000011);
        }
        for (int targ{square + 1}; (targ < RIGHT_ROW_ENDS[square]) && !(comp & BIG_PIECE_MASKS[targ]); targ += 1) {
            //right
            list.emplace_back(square, targ, gen_takes(b, targ),0b00000011);
        }
    }

    std::vector<move> all_moves_simple(const gameboard &b) {
        std::vector<move> list{};
        board target{b.boards[b.turn]};
        unsigned char side = b.turn ? 0b0:0b1;
        list.reserve(150);
        if (b.turn) gen_king_moves(b, list);
        const board comp{b.boards[BLK] | b.boards[WHT] | b.boards[KNG] | CORNER_SQUARES};
        while (target) {
            const int square{clzl_128(target)};
            //up
            for (int targ{square - 11}; (targ >= 0) && !(comp & BIG_PIECE_MASKS[targ]); targ -= 11) {
                list.emplace_back(square, targ, gen_takes(b, targ),side);
            }
            //down
            for (int targ{square + 11}; (targ < 121) && !(comp & BIG_PIECE_MASKS[targ]); targ += 11) {
                list.emplace_back(square, targ, gen_takes(b, targ),side);
            }
            //left
            for (int targ{square - 1}; (targ > LEFT_ROW_ENDS[square]) && !(comp & BIG_PIECE_MASKS[targ]); targ -= 1) {
                list.emplace_back(square, targ, gen_takes(b, targ),side);
            }
            //right
            for (int targ{square + 1}; (targ < RIGHT_ROW_ENDS[square]) && !(comp & BIG_PIECE_MASKS[targ]); targ += 1) {
                list.emplace_back(square, targ, gen_takes(b, targ),side);
            }
            target ^= BIG_PIECE_MASKS[square];
        }
        return list;
    }

    //I am now confident that the logic for this is all correct
    std::vector<move> from_pext(const gameboard &b) {
        std::vector<move> list{};
        list.reserve(150);
        if (b.turn) {
            const board comp{b.boards[BLK] | b.boards[WHT]};
            board moves{pext::gen_single_piece_moves(comp, b.kingpos)};
            while (moves) {
                const int to{clzl_128(moves)};
                list.emplace_back(b.kingpos, to, gen_takes(b, to),0b11);
                moves ^= BIG_PIECE_MASKS[to];
            }
        }
        board pieces{b.boards[b.turn]};
        const board comp{b.boards[BLK] | b.boards[WHT] | b.boards[KNG] | CORNER_SQUARES};
        unsigned char side = b.turn ? 0b0:0b1;
        while (pieces) {
            const int square{clzl_128(pieces)};
            board moves{pext::gen_single_piece_moves(comp, square)};
            moves.high &= ~0x8ULL; //take out the king square because pieces can move over it but not stop on it.
            while (moves) {
                const int to{clzl_128(moves)};
                list.emplace_back(square, to, gen_takes(b, to),side);
                moves ^= BIG_PIECE_MASKS[to];
            }
            pieces ^= BIG_PIECE_MASKS[square];
        }
        return list;
    }
}
