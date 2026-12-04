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
	void recursiveFollowing();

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
		float length = this->getArmLength(id);
		float angle = this->getArmAngle(id);
		D2D_POINT_2F start = this->getArmStart(id);

		this->arms[id].end.x = start.x + cosf(angle) * length;
		this->arms[id].end.y = start.y + sinf(angle) * length;
	}
};

