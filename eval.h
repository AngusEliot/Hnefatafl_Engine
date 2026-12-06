//
// Created by Angus Eliot on 20/06/2026.
//
#pragma once
#include "gameboard.h"

namespace eval {
    int evaluation(gameboard&b);
    bool attackers_win(const gameboard&b);
    bool defenders_win(const gameboard&b);
}
