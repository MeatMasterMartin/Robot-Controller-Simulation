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
	bool toHome;
	bool isAligningTool;
	D2D_POINT_2F target;
	D2D_POINT_2F relHomePos;
	D2D_POINT_2F homePos;
	float toolStartAngle;

public:

	const int numberOfArms;

	// METHODS
	Robot(int arms, float lengths[MAX_ARMS]);
	Robot(Robot const& oldRobot);
	Robot();
	~Robot();
	void run();
	void home();
	void validateRobot();
	void followLineConstantVelocity(float height, float velocity, float angleOffset, bool toolFocus);
	void moveWristStraightToTarget(D2D_POINT_2F target, float wristVelocity, bool toolFocus);
	void moveToolStraightToTarget(D2D_POINT_2F target, float toolVelocity);
	void rotateTool(float toolAngularVelocity);
	void alignTool(float angularVel, bool toolCentric);
	void alignTool(float angularVel, float targetAngle, bool toolCentric);
	void alignToolMethod(float angularVel, std::function<void(float angle)> rotateFunc);
	void alignToolMethod(float angularVel, float targetAngle, std::function<void(float angle)> rotateFunc);
	void alignToolAroundTip(float angularVel);
	void alignToolAroundTip(float angularVel, float targetAngle);
	void alignToolAroundJoint(float angularVel);
	void alignToolAroundJoint(float angularVel, float targetAngle);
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
	D2D_POINT_2F getHome();
	bool isToHome();
	bool isOnMission();

	// SETTERS

	void setArmAngle(int id, float newAngle);
	void setArmStart(int id, D2D_POINT_2F start);
	void setArmEnd(int id, D2D_POINT_2F end);
	void setArmAngularVelocity(int id, float angularVelocity);
	void setMissionStatus(bool status);
	void setAlignmentStatus(bool status);
	void setTarget(D2D_POINT_2F target);
	void setHome(D2D_POINT_2F homePos);
};


