#pragma once
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
#include "robotSim.h"

class Robot
{
private:

	struct Arm {
		float length;
		float weight;
		float angle;
		std::pair<float, float> minMaxAngles;
		float angularVelocity;
		bool atLimit;
		D2D_POINT_2F start;
		D2D_POINT_2F end;
	};


	int numberOfPivots;
	Arm arms[MAX_ARMS] = { 0 };

public:

	// METHODS
	Robot(int pivots, float lengths[MAX_ARMS]);
	Robot();
	~Robot();
	void validateRobot(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush);
	void followLine(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush);
	void rotateArm(int id, float angle);
	void recursiveFollowing(D2D_POINT_2F cursor);
	void updateAngle(int arm_id);
	void updateArm(int id);
	void updateArmReverse(int id);
	float getReach();

	// GETTERS
	int getNrOfPivots() {
		return numberOfPivots;
	}

	float getArmLength(int id) {
		return arms[id].length;
	}

	D2D_POINT_2F getArmStart(int id) {
		return arms[id].start;
	}

	D2D_POINT_2F getArmEnd(int id) {
		return arms[id].end;
	}

	float getArmAngle(int id) {
		return arms[id].angle;
	}

	float getArmWeight(int id) {
		return arms[id].weight;
	}

	// SETTERS
	void setArmLength(int id, float newLength) {
		arms[id].length = newLength;
	}

	void setArmAngle(int id, float newAngle) {
		arms[id].angle = newAngle;
	}

	void setArmStart(int id, D2D_POINT_2F start) {
		arms[id].start = start;
	}
	
	void setArmEnd(int id, D2D_POINT_2F end) {
		arms[id].end = end;
	}

};

