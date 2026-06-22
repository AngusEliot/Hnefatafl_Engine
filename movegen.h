#ifndef HNEFATAFL_MOVEGEN_H
#define HNEFATAFL_MOVEGEN_H
#include <vector>
#include "types.h"

//std::vector<move> allmovesgen(const gameboard& b);
//std::vector<move> lessbranch(const gameboard&b);
std::vector<move> nobreak(const gameboard& b);
void applytakes(gameboard&b, move m);
#endif //HNEFATAFL_MOVEGEN_H
