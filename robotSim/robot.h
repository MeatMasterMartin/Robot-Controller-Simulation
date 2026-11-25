#pragma once
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>

#define MAX_PIVOTS 10

class Robot
{
private:
	struct Arm {
		int id;
		int length;
		int weight;
		int angle;
	};

	int numberOfPivots;
	Arm arms[MAX_PIVOTS - 1] = { 0 };

public:
	Robot(int pivots) {
		
		assert(pivots > 0);
		numberOfPivots = pivots;
		for (int p = 0; p < pivots; p++) {
			arms[p] = { p,		// id
						10,		// length
						3 * p,	// weight
						0		// angle
			};
		}
	}

	int getNrOfPivots() {
		return numberOfPivots;
	}

	int getArmLength(int id) {
		return this->arms[id].length;
	}

	void setArmLength(int id, int newLength) {
		this->arms[id].length = newLength;
	}
};

