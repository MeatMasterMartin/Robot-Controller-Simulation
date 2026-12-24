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
	bool onMission;

public:

	const int numberOfArms;

	// METHODS
	Robot(int arms, float lengths[MAX_ARMS]);
	Robot(Robot const& oldRobot);
	Robot();
	~Robot();
	void validateRobot();
	void followLineConstantVelocity(float height, float velocity, float angleOffset);
	void moveWristStraightToCursor(D2D_POINT_2F cursor, float toolVelocity);
	void rotateToolAroundCursor(D2D_POINT_2F cursor, float toolAngularVelocity);
	void rotateArm(int id, float angle);
	void recursiveFollowing(D2D_POINT_2F cursor);
	void updateAngle(int arm_id);
	void updateArm(int id);
	void updateArmReverse(int id);
	float calculateJointStress(int id);
	float calculateMaxJointStress();
	void calculateTorqueColor(int id, D2D1_COLOR_F* pColor);

	// getters and setter.

	float getReach();
	float getArmLength(int id);
	D2D_POINT_2F getArmStart(int id);
	D2D_POINT_2F getArmEnd(int id);
	float getArmAngle(int id);
	float getArmWeight(int id);
	float getArmAngularVelocity(int id);

	// SETTERS

	void setArmAngle(int id, float newAngle);
	void setArmStart(int id, D2D_POINT_2F start);
	void setArmEnd(int id, D2D_POINT_2F end);
	void setArmAngularVelocity(int id, float angularVelocity);
	void setMissionStatus(bool status);
};


