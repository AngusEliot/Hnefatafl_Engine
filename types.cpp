#include "types.h"
//#include "tt.h"


//board operator overloads
//what if i make it so that any board manipulation is only done with boards
//could just completely remove all the conditionals



gameboard::gameboard() {
    boards[BLK] = {0x1F00800040180380,0xE00C010000807C00};
    boards[WHT] = {0x000000000200E036,0x0380200000000000};
    boards[KNG] = {0x0000000000000008,0x0000000000000000};
    boards[KSQ] = {0x8020000000000008,0x0000000000020080};
    //hash=tt::gen_full_hash(boards[BLK],boards[WHT],kingpos,turn);

}

void gameboard::flipturn()  {
    turn = 1 - turn;
    //hash^=turn*tt::Z_TURN_HASH;
}









