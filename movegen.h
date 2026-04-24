#ifndef HNEFATAFL_MOVEGEN_H
#define HNEFATAFL_MOVEGEN_H
#include <vector>
#include "types.h"
std::vector<board> mgen_type_2(gameboard&b);
std::vector<move> how_i_want_it_to_work(const gameboard&b);
std::vector<move> allmovesgen(const gameboard& b);
std::vector<move> from_vect_pext(const gameboard&b);
#endif //HNEFATAFL_MOVEGEN_H
