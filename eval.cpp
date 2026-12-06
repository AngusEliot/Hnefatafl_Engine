#include "eval.h"
#include "gameboard.h"


namespace eval {
    constexpr board EDGE_MASK{
        0b0011111110000000000000100000000011000000000110000000001100000000,
        0b0110000000001100000000011000000000100000000000001111111000000000
    }; //- corner squares and the ones adjacent, because this just adds cost

    void gen_kmap() {
        std::array<int,121> kmap{};
        for (int i=0;i<121;i++) {
            int row=i/11;
            int col=i%11;
            kmap[11*row+col]=abs(row-5)+abs(col-5);
        }
    }




    int evaluation(gameboard &b) {
        int score=0;
        score+=popcnt_128(b.boards[WHT]);
        score-=popcnt_128(b.boards[BLK]);
        //avoid fp where possible.
        //piece has base value of 1.
        //mutliply by 10 for 1.0x value
        //multiply by 15 for 1.5x etc


        return score;
        /* EVAL CRITERIA:
         * RAW MATERIAL
         * POSITIONAL ADVANTAGE
         * takes?
         * number of possible moves?
         * king-corner proximity
         * black piece proximity to king
         * king mobility specifically
         */

    }

    bool defenders_win(const gameboard &b) {
        if (b.kingpos == 0 or b.kingpos == 10 or b.kingpos == 110 or b.kingpos == 120) {
            return true;
        }

        // if (b.boards[KNG] & EDGE_MASK) {
        //     //all of the next bits will be in here. this should mean defenders win is usually a short check
        //     return false;
        // }
        //TODO: implement exit fort condition

        //mask with ones on edge to check if on edge

        //"highlight all cells traced by the kings moves.
        //if thats all covered by edges or white pieces, AND none of those pieces can be taken


        //if all of the kings moves are terminated by white pieces, and none of said pieces can be taken?
        // if the king has at least one move
        //for each piece making the fort:
        //check each side of it:


        //king escape
        /* corner squares:
         *
         * if kpos at any one of the 4 locations
         *
         *
         *
         *
         * exit forts:
         * if king.canmove() ie if any one of the squares next to it are free
         * if king has contact with board edge
         *
         *
         * you could map ot every exit fort then check for a match. or you could do some other way
         * it depends how many possible exit forts there are
         *
         */
        //pext?
        //pext works as long as total occupancy is fairly low, so that everything can be indexed
        return false;
    }

    bool attackers_win(const gameboard &b) {
        int sides_covered = 0;

        if ((LEFT_ROW_ENDS[b.kingpos] + 1 == b.kingpos) or (b.boards[BLK] & BIG_PIECE_MASKS[b.kingpos])) sides_covered++;
        if ((RIGHT_ROW_ENDS[b.kingpos] - 1 == b.kingpos) or (b.boards[BLK] & BIG_PIECE_MASKS[b.kingpos])) sides_covered++;
        if ((b.kingpos >= 0 and b.kingpos <= 10) or (b.boards[BLK] & BIG_PIECE_MASKS[b.kingpos])) sides_covered++;
        if ((b.kingpos >= 110 and b.kingpos <= 120) or (b.boards[BLK] & BIG_PIECE_MASKS[b.kingpos])) sides_covered++;

        if (sides_covered == 4)
            return true;
        //TODO: Implement check for unbroken ring condition
        return false;
        //capture
        //box in all defenders in an unbroken ring
    }
}

