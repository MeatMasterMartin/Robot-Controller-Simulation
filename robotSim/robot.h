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
		D2D_POINT_2F start;
		D2D_POINT_2F end;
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
	void recursiveFollowing(D2D_POINT_2F cursor);

	int getNrOfPivots() {
		return numberOfPivots;
	}

	float getArmLength(int id) {
		return this->arms[id].length;
	}

	D2D_POINT_2F getArmStart(int id) {
		return this->arms[id].start;
	}

	D2D_POINT_2F getArmEnd(int id) {
		return this->arms[id].end;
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

	void setArmStart(int id, D2D_POINT_2F start) {
		this->arms[id].start = start;
	}
	
	void setArmEnd(int id, D2D_POINT_2F end) {
		this->arms[id].end = end;
	}

	void updateAngle(int arm_id) {
		D2D_POINT_2F start = this->arms[arm_id].start;
		D2D_POINT_2F end = this->arms[arm_id].end;

		this->arms[arm_id].angle = atan2f(end.y - start.y, end.x - start.x);
	}

	void updateArm(int id) {
		float length = getArmLength(id);
		float angle = getArmAngle(id);
		D2D_POINT_2F start = getArmStart(id);

		arms[id].end.x = start.x + cosf(angle) * length;
		arms[id].end.y = start.y + sinf(angle) * length;
	}

	void updateArmReverse(int id) {
		float length = getArmLength(id);
		float angle = getArmAngle(id);
		D2D_POINT_2F end = getArmEnd(id);

		arms[id].start.x = end.x - cosf(angle) * length;
		arms[id].start.y = end.y - sinf(angle) * length;
	}

	float getReach() {
		float reach = 0;
		for (int a = 0; a < numberOfPivots - 1; a++) {
			reach += this->arms[a].length;
		}
		return reach;
	}
};

