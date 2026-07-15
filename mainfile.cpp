#include <iostream>
#include "types.h"
#include "movegen.h"
#include "io.h"
#include "timer.h"
#include <vector>

//game object that stores the top level info, like timer, player names etc
//gameboard object, which is all anyone needs to see to be able to play
//engine object, which basically just picks moves (maybe no need for this to be a class?)

//#include "tt.h"

/* CODE STYLE
 * Everything with underscore style except constants, which are all caps underscore
 *
 *
 */


//






int main()
{
	//maybe a 'danger' checker for how good a pieces position is


	Timer t;
	gameboard b;
	humanout(b);

	return 0;
}

