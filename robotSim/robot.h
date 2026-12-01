#pragma once
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
#include "robotSim.h"

class Robot
{
public:
	struct Coord {
		float x;
		float y;
	};
private:


	struct Arm {
		int id;
		float length;
		float weight;
		float angle;
		Coord coord;
	};


	int numberOfPivots;
	Arm arms[MAX_ARMS] = { 0 };

public:
	Robot(int pivots, float lengths[MAX_ARMS]);
	Robot();
	~Robot();
	void constructRobot(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush);
	void followLine(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush);
	void rotateArm(int id, float angle);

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

