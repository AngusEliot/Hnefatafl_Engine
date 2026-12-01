#pragma once
#include <vector>
#include "gameboard.h"
#include "move.h"

enum {
    up,
    down,
    left,
    right
};


namespace move_gen {
    std::vector<move> all_moves_simple(const gameboard& b);
    std::vector<move> from_pext(const gameboard& b);
    void apply_takes(gameboard&b, move m);
}
