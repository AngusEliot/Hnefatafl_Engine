#pragma once
#include <vector>
#include "types.h"

namespace move_gen {
    std::vector<move> all_moves_simple(const gameboard& b);
    void apply_takes(gameboard&b, move m);
}
