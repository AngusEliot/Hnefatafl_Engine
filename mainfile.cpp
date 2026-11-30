#include <iostream>
#include <vector>
#include "pext.h"
#include "io.h"
#include "movegen.h"
#include "timer.h"
#include "types.h"


//#include "tt.h"

/* CODE STYLE
 * Everything with underscore style except constants, which are all caps underscore
 */







int main()
{
	pext::init_pext_tables();
	Timer t;
	gameboard b;
	humanout(b);
	auto moves = move_gen::all_moves_simple(b);
	auto moves2 = move_gen::from_pext(b);

	std::cout << moves2.size();
	return 0;
}

// #include <sys/resource.h>
// int main ()
// {
//     struct rlimit limit;g
//
//     getrlimit (RLIMIT_STACK, &limit);
//     printf ("\nStack Limit = %ld and %ld max\n", limit.rlim_cur, limit.rlim_max);
// }