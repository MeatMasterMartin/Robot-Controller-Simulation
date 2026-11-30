#include "robot.h"
#include "robotSim.h"

Robot::Robot(int pivots)
{
	assert(pivots > 1);
	numberOfPivots = pivots;
	for (int p = 0; p < pivots - 1; p++) {
		arms[p] = { p,		// id
					100,		// length
					3.0f * p,	// weight
					0.0f,	// angle
					{0, 0}	// coord
		};
	}
}

Robot::~Robot()
{
}
