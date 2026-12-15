#pragma once
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
#include "robotSim.h"
#include "Arm.h"

class Robot
{
private:

	Arm arms[MAX_ARMS];

	// for following line.
	bool onMission = false;

public:

	const int numberOfArms;

	// METHODS
	Robot(int arms, float lengths[MAX_ARMS]);
	Robot(Robot const& oldRobot);
	Robot();
	~Robot();
	void validateRobot();
	void followHorizontalLine(float height, float velocity, float angleOffset);
	void goStraightToCursor(D2D_POINT_2F cursor, float toolVelocity);
	void rotateArm(int id, float angle);
	void recursiveFollowing(D2D_POINT_2F cursor);
	void calculateAngle(int arm_id);
	void updateArm(int id);
	void updateArmReverse(int id);
	float getReach();

	// GETTERS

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

	float getArmAngularVelocity(int id) {
		return arms[id].angularVelocity;
	}

	// SETTERS

	void setArmAngle(int id, float newAngle) {
		arms[id].angle = newAngle;
	}

	void setArmStart(int id, D2D_POINT_2F start) {
		arms[id].start = start;
	}

	void setArmEnd(int id, D2D_POINT_2F end) {
		arms[id].end = end;
	}

	void setArmAngularVelocity(int id, float angularVelocity) {
		arms[id].angularVelocity = angularVelocity;
	}

	void setMissionStatus(bool status) {
		onMission = status;
	}
};


