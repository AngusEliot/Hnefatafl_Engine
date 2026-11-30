//
// Created by anguse on 29/04/2026.
//
#include "tt.h"
#include "types.h"

// namespace tt {
//     std::vector<tt_entry> t_table; //the actual table
//
//
//
//     tt_entry::tt_entry(const u64 h, const int s, const int d, const u8 t) {
//         hash=h;
//         score=s;
//         depth=static_cast<short>(d);
//         type=t;
//     }
//
//
//
//     static int ctzl(const board&b) {
//         if (b.b2==0) { //if lower load is empty, just look at b1
//             if (b.b1==0) return -1; //prevents undefined behaviour
//             return 63-__builtin_ctzll(b.b1);
//         }
//         return 127-__builtin_ctzll(b.b2); //ctzl counts from the right, so i have to do 127/63 - ctzl
//     }
//
//     u64 gen_full_hash(board b,board w, const int kpos, const bool turn) {
//         u64 hash{0};
//         while (b) { //uses ctzl method to find each piece, then add them into the hash
//             const int square{ctzl(b)};
//             hash^=Z_PIECE_HASHES[blk][square];
//             b^=BIG_PIECE_MASKS[square]; //remove lsb
//         }
//         while (w) {
//             const int square{ctzl(w)};
//             hash^=Z_PIECE_HASHES[wht][square];
//             w^=BIG_PIECE_MASKS[square];
//         }
//         //king is handeled seperately, because kingpos exists and there is only one king
//         hash^=Z_PIECE_HASHES[kng][kpos];
//         hash^=turn*Z_TURN_HASH; //if turn is 0, do not add the
//         return hash;
//     }
//
//     void store(const tt_entry t) {
//         const u64 i=t.hash%t_table.capacity();
//         if (const tt_entry current_entry=t_table[i]; !current_entry.used or current_entry.depth<t.depth) { //replace if not used, or if the current entry is less depth
//             t_table[i]=t;
//         }
//     }
//
//
//
//     void prepare_t_table(const int finalsize) {
//         t_table.reserve(finalsize/sizeof(tt_entry));
//     }
//
//     void reset_t_table() {
//         for (int i{0};i<t_table.capacity();i++) {
//             t_table[i].used=false;
//         }
//     }
//
//     tt_entry lookup(const u64 hash) {
//         return t_table[hash%t_table.capacity()];
//     }
// }
//121 numbers for each piece set
//+1 for turn
//therefore 364 random numbers


/*
 * Funcs:
 *  gen_table(amount of memory)
 *  store_result(hash)?
 *  check(hash)?
 *  gen_hash(gameboard)
 *
 * use a std vector for the tt
 */