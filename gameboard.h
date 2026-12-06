#pragma once


#include "board.h"
#include <array>
#include "move.h"

enum PIECE_TYPES : short {
    BLK,
    WHT,
    KNG
};
constexpr board KING_SQUARES {0x8020000000000008,0x0000000000020080};
constexpr board CORNER_SQUARES {0x8020000000000000,0x0000000000020080};
struct gameboard {
    std::array<board, 3> boards;
    bool turn{false};
    int kingpos{60};
    unsigned long long hash;

    gameboard();

    void flipturn();

    void apply_move(move m);

    void apply_takes(move m);

};
