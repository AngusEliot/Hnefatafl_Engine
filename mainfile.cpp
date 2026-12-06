#include <immintrin.h>
#include <iostream>
#include <vector>
#include "pext.h"
#include "io.h"
#include "movegen.h"
#include "timer.h"
#include "gameboard.h"
#include <bitset>
#include <print>

//constexpr unsigned long long test = _pext_u64(10101ULL,110011ULL);

//can i do the a^= (a&-a)

//or do i need to do the mask version?.

// struct gb {
// 	std::array<board, 3> boards;
// 	bool turn{false};
// 	int kingpos{60};
// 	unsigned long long hash;
// };

//FIXME: il work on this later. i may have to change which end the padding is at
//padding should be at top of high

int main()
{
	Timer t;
	pext::init_pext_tables();
	auto ptime{t.elapsed()};
	gameboard b;
	humanout(b);
	auto moves = move_gen::from_pext(b);
	//std::print("{0}",moves.size());
	//std::print("{2} {1}{0}!\n", 23, "C++", "Hello"); // overload (1)
	std::cout << ptime;
	//testn::point p1;
	//testn::point p2;



	//testn::point p3{p1+p2};

	//board c{b.boards[BLK]};
	//int n {__builtin_ctzll(b.boards[BLK].high)};
	//std::cout << n << '\n';
	//asm();

	//void* point{};
	//std::array<__m128i,4> res{};


	//__m128i test{_mm_set_epi64x(1ULL,2ULL)};
	//__m128i test2{_mm_set_epi64x(3ULL,0ULL)};
	//__uint128_t test3{0ULL};
	//test3=test3;
	// int a{100};
	// int c{200};
	//
	// std::cin >> a;
	// std::cout << '\n';
	// std::cin >> c;
	// std::cout << '\n';
	// bool d{a>c};
	// std::cout << d;

	//std::cout << std::bitset<123>(test3)<< '\n';
	//test2 = test2 & 1ULL;
	//__m128i test3{test&test2};



	// Relevant intrinsics:
	// void _mm_storeu_epi64 (void* mem_addr, __m128i a) vmovdqu64
	// void _mm_store_epi64 (void* mem_addr, __m128i a) vmovdqa64

	//store - working on it
	//load - working on it
	//set - got. thats fine

	//tbf, i wont need to load a huge ammount of the time.
	//i think i can even just set, no loads.
	//i will 100% need stores for output tho

	//sets on program initialize.
	//sets on

	//std::cout << test3  << '\n';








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