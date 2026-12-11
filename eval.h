//
// Created by Angus Eliot on 20/06/2026.
//
#pragma once
#include "gameboard.h"

namespace eval {
    int evaluation(gameboard&b);
    bool attackers_win(const gameboard&b);
    bool defenders_win(const gameboard&b);




    constexpr std::array<int,121> gen_kmap() {
        std::array<int,121> kmap{};
        for (int i=0;i<121;i++) {
            int row=i/11;
            int col=i%11;
            int absrow = (row-5<0)?-row+5:row-5;
            int abscol = (col-5<0)?-col+5:col-5;
            kmap[11*row+col]=(absrow*absrow)+(abscol*abscol);
        }
        return kmap;
    }
    constexpr std::array<int,121> KING_MAP = gen_kmap();
}
