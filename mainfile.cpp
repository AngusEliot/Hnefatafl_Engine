#include <bmi2intrin.h>
#include <iostream>
#include <vector>
#include "pext.h"
#include "io.h"
#include "movegen.h"
#include "timer.h"
#include "gameboard.h"

constexpr unsigned long long test = _pext_u64(10101ULL,110011ULL);

int main()
{
	pext::init_pext_tables();
	Timer t;
	gameboard b;
	humanout(b);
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