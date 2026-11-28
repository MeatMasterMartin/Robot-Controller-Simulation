#pragma once
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>

#define MAX_PIVOTS 10

class Robot
{
private:
	
	struct Coord {
		float x;
		float y;
	};

	struct Arm {
		int id;
		float length;
		float weight;
		float angle;
		Coord coord;
	};


	int numberOfPivots;
	Arm arms[MAX_PIVOTS - 1] = { 0 };

public:
	Robot(int pivots) {
		
		assert(pivots > 0);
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

	int getNrOfPivots() {
		return numberOfPivots;
	}

	float getArmLength(int id) {
		return this->arms[id].length;
	}

	Coord getArmCoords(int id) {
		return this->arms[id].coord;
	}

	float getArmAngle(int id) {
		return this->arms[id].angle;
	}

	float getArmWeight(int id) {
		return this->arms[id].weight;
	}

	void setArmLength(int id, int newLength) {
		this->arms[id].length = newLength;
	}

	void setArmAngle(int id, float newAngle) {
		this->arms[id].angle = newAngle;
	}

	void setArmCoord(int id, float x, float y) {
		this->arms[id].coord.x = x;
		this->arms[id].coord.y = y;
	}
};

