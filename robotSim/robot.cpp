#include "robot.h"
#include "robotSim.h"
#include <numbers>

Robot::Robot(int arms, float lengths[MAX_ARMS]) :
	numberOfArms(arms),
	onMission(false),
	toHome(false),
	isAligningTool(false)
{
	assert(arms >= 1);
	float angle = 0.0f;

	for (int p = 0; p < arms; p++) {
		if (p % 2 == 0) {
			angle = -PI / 4.0f;
		}
		else {
			angle = -PI;
		}
		this->arms[p] = Arm(lengths[p], 10.0f, angle);
	}

	toolStartAngle = this->arms[numberOfArms - 1].angle;

	validateRobot();
	this->relHomePos = D2D1::Point2F(
		this->arms[numberOfArms - 1].end.x - this->arms[0].start.x,
		this->arms[numberOfArms - 1].end.y - this->arms[0].start.y);
	this->target = this->relHomePos;
	this->homePos = this->relHomePos;
}

Robot::Robot(Robot const& oldRobot) :
	onMission(oldRobot.onMission),
	numberOfArms(oldRobot.numberOfArms),
	toHome(oldRobot.toHome),
	target(oldRobot.target)
{
	for (int a = 0; a < numberOfArms; a++) {
		arms[a] = oldRobot.arms[a];
	}
}

//Robot::Robot() : numberOfArms(2), onMission(false), toHome(false), target({ 0,0 })
//{
//}

Robot::~Robot()
{
}

void Robot::run()
{
	if (utils::calcLength2Points(this->target, arms[0].start) > getReach()) {
		toHome = true;
	}

	if (toHome) {
		home();
		return;
	}

	if (onMission) {
		float speed = utils::calcLength2Points(target, arms[numberOfArms - 1].end);
		alignToolAroundJoint(speed);
		if (!isAligningTool) {
			float dAngle = arms[numberOfArms - 2].angularVelocity * DT;
			// to counteract the rotation of the "wrist".
			rotateArm(numberOfArms - 1, -dAngle);
			moveWristStraightToTarget(target, 5000.0f, false);
			if (utils::calcLength2Points(arms[numberOfArms - 2].end, target) < arms[numberOfArms - 1].length) {
				onMission = false;
			}
		}
	}
}

void Robot::home()
{
	float minAngleError = 0.01f;

	// move tool joint to position.
	D2D_POINT_2F absHomePos = D2D1::Point2F(arms[0].start.x + homePos.x, arms[0].start.y + homePos.y);
	target = absHomePos;
	if (onMission && toHome) {
		moveToolStraightToTarget(absHomePos, 2000.0f);
		return;
	}

	// rotate tool to home position.
	updateAngle(numberOfArms - 1);
	float angleDiff = toolStartAngle - arms[numberOfArms - 1].angle;
	// TODO: bug occurs when angle is around PI.
	if (fabsf(angleDiff) > minAngleError) {

		float dir = -copysignf(1.0f, angleDiff);

		rotateTool(dir * 100.0f);
		return;
	}
	toHome = false;
}

// Upholds model invariant. Arms are readjusted to start where its' parents end.
void Robot::validateRobot()
{
	updateArm(0);

	for (int a = 1; a < numberOfArms; a++) {
		arms[a].start = arms[a - 1].end;
		updateArm(a);
	}
}

void Robot::rotateArm(int id, float angle)
{
	assert(id < numberOfArms);
	D2D1::Matrix3x2F rotMatrix;
	D2D1MakeRotateMatrix(angle, arms[id].start, &rotMatrix);
	for (int j = id; j < numberOfArms; j++) {
		arms[j].start = rotMatrix.TransformPoint(arms[j].start);
		arms[j].end = rotMatrix.TransformPoint(arms[j].end);
		updateAngle(j);
	}
}

// Calculates the angular velocities in each joint based on their angles, to translate the "wrist" in a straight
// line with a constant velocity.
void Robot::followLineConstantVelocity(float height, float wristVelocity, float angleOffset, bool toolFocus)
{
	// TODO: code a way to make different sections of the robot use this function to coordinate movements.
	height = -height;

	float l_0 = arms[0].length;
	float a_0 = arms[0].angle + angleOffset;
	float l_1 = 0;
	float a_1 = 0;
	if (!toolFocus) {
		l_1 = arms[1].length;
		a_1 = arms[1].angle + angleOffset;
	}
	else {
		l_1 = utils::calcLength2Points(arms[1].start, arms[numberOfArms - 1].end);
		a_1 = atan2f(
			arms[numberOfArms - 1].end.y - arms[1].start.y,
			arms[numberOfArms - 1].end.x - arms[1].start.x
		) + angleOffset;
	}
	assert(fabsf(height) <= (l_0 + l_1));

	// equations dictating what angular velocities the joints should have at each position.
	arms[1].angularVelocity = (wristVelocity / (l_1 * (sinf(a_1) - tanf(a_0) * cosf(a_1))));
	arms[0].angularVelocity = -arms[1].angularVelocity * ((l_1 * cosf(a_1)) / (l_0 * cosf(a_0)));

	float dAngle_0 = arms[0].angularVelocity * DT;
	float dAngle_1 = arms[1].angularVelocity * DT;
	rotateArm(0, dAngle_0);
	rotateArm(1, dAngle_1 - dAngle_0);

	validateRobot();
}

// Dispatches followLineConstantVelocity() towards the cursor.
void Robot::moveWristStraightToTarget(D2D_POINT_2F target, float wristVelocity, bool toolFocus)
{
	float minError = 1.0f;

	D2D_POINT_2F focus;
	if (toolFocus) {
		focus = arms[numberOfArms - 1].end;
	}
	else {
		focus = arms[1].end;
	}

	D2D_POINT_2F base = arms[0].start;
	float angle = atan2f(target.y - focus.y, target.x - focus.x);

	// lengthToPath is the shortest distance from the base of the robot to the path the tool is following.
	float lengthToPath = utils::getLengthToPath(angle, base, focus);
	float angleOffset = PI - angle;
	if (utils::calcLength2Points(target, focus) > minError) {
		followLineConstantVelocity(lengthToPath, wristVelocity, angleOffset, toolFocus);
	}
	else {
		onMission = false;
	}
}

void Robot::moveToolStraightToTarget(D2D_POINT_2F target, float toolVelocity)
{
	moveWristStraightToTarget(target, toolVelocity, true);
}

void Robot::rotateTool(float toolAngularVelocity)
{
	D2D_POINT_2F toolTip = arms[numberOfArms - 1].end;
	D2D_POINT_2F wristPos = arms[1].end;
	D2D_POINT_2F base = arms[0].start;
	float sign = copysignf(1.0f, toolAngularVelocity);

	// Use moveWristStraightToCursor function to move the wrist in a circle.
	float angleToPoint = atan2f(toolTip.y - wristPos.y, toolTip.x - wristPos.x);
	float toolAngleDiff = toolAngularVelocity * DT;
	float wristTravelDist = arms[numberOfArms - 1].length * cosf((PI - toolAngleDiff) / 2.0f) * 2.0f;
	float wristVel = -sign * wristTravelDist / DT;
	// TODO: wrist adjust must be adjusted.
	//float wristVelAngleAdjust = sign * (toolAngleDiff / 2.0f);
	float wristVelAngle = -angleToPoint - sign * (PI / 2.0f);

	float dAngle_0 = arms[0].angularVelocity * DT;
	float dAngle_1 = arms[1].angularVelocity * DT;
	rotateArm(numberOfArms - 1, -dAngle_1 - toolAngleDiff);

	followLineConstantVelocity(
		utils::getLengthToPath(wristVelAngle, base, wristPos),
		wristVel,
		wristVelAngle,
		false);
}

void Robot::alignToolAroundTip(float angularVel)
{
	float angleToTarget = atan2f(
		target.y - arms[numberOfArms - 1].end.y,
		target.x - arms[numberOfArms - 1].end.x);
	alignToolAroundTip(angularVel, angleToTarget);
}

void Robot::alignToolAroundTip(float angularVel, float targetAngle)
{
	float minAngleError = 0.1f;
	updateAngle(numberOfArms - 1);
	float angleDiff = targetAngle - arms[numberOfArms - 1].angle;
	if (fabsf(angleDiff) > minAngleError) {
		float dir;
		// Direction choice workaround to find shortest way around +-PI.
		(angleDiff > PI) ? dir = copysignf(1.0f, angleDiff) : dir = -copysignf(1.0f, angleDiff);
		rotateTool(dir * angularVel);
	}
	else {
		isAligningTool = false;
	}
}

void Robot::alignToolAroundJoint(float angularVel)
{
	float angleToTarget = atan2f(
		target.y - arms[numberOfArms - 1].end.y,
		target.x - arms[numberOfArms - 1].end.x);
	alignToolAroundJoint(angularVel, angleToTarget);
}

void Robot::alignToolAroundJoint(float angularVel, float targetAngle)
{
	float minAngleError = 0.1f;
	updateAngle(numberOfArms - 1);
	float angleDiff = targetAngle - arms[numberOfArms - 1].angle;
	if (fabsf(angleDiff) > minAngleError && fabsf(angleDiff) - 2*PI < minAngleError) {
		float dir;
		// Direction choice workaround to find shortest way around +-PI.
		// TODO: debug this part.
		(angleDiff > PI) ? dir = -copysignf(1.0f, angleDiff) : dir = copysignf(1.0f, angleDiff);
		arms[numberOfArms - 1].angularVelocity = angularVel;
		rotateArm(numberOfArms - 1, dir * angularVel * DT);
	}
	else {
		isAligningTool = false;
	}
}



// OBSOLETE. Calculates a set of positions for the arms where the tool sits on a specified coordinate.
void Robot::recursiveFollowing(D2D_POINT_2F cursor)
{
	FLOAT error;
	D2D_POINT_2F base = getArmStart(0);
	do {

		error = 0;

		// sweep from top down to settle into right position.
		arms[numberOfArms - 1].end = cursor;
		updateAngle(numberOfArms - 1);
		updateArmReverse(numberOfArms - 1);
		for (int a = numberOfArms - 2; a >= 0; a--) {
			arms[a].end = arms[a + 1].start;
			updateAngle(a);
			updateArmReverse(a);
		}

		// go opposite way to correct overreach.
		arms[0].start = base;
		updateAngle(0);
		updateArm(0);
		for (int a = 1; a < numberOfArms - 1; a++) {
			arms[a].start = arms[a - 1].end;
			updateAngle(a);
			updateArm(a);
		}

		// calculate error in distances between nodes
		error += utils::calcLength2Points(base, arms[0].start);
		for (int a = 1; a < numberOfArms - 1; a++) {
			error += utils::calcLength2Points(arms[a].start, arms[a - 1].end);
		}
	} while (error > 0.1f);
}

void Robot::updateAngle(int arm_id) {
	D2D_POINT_2F start = arms[arm_id].start;
	D2D_POINT_2F end = arms[arm_id].end;

	float newAngle = atan2f(end.y - start.y, end.x - start.x);
	arms[arm_id].angle = newAngle;
}

void Robot::updateArm(int id) {
	float length = arms[id].length;
	D2D_POINT_2F start = arms[id].start;

	arms[id].end = utils::pointExtend(start, arms[id].angle, length);
}

void Robot::updateArmReverse(int id) {
	float length = getArmLength(id);
	float angle = getArmAngle(id);
	D2D_POINT_2F end = getArmEnd(id);
	updateAngle(id);


	arms[id].start = utils::pointExtend(end, angle + PI, length);
}

// Calculates the torsion stress in the joint located in the base of arm (id).
float Robot::calculateJointStress(int id)
{
	assert(id < numberOfArms);

	float totalTorque = 0.0f;

	for (int a = id; a < numberOfArms; a++) {
		// assume homogenous density throughout arms.
		totalTorque += arms[a].weight * G * (((arms[a].end.x + arms[a].start.x) / 2.0f) - arms[id].start.x);
	}
	return fabsf(totalTorque);
}

float Robot::calculateMaxJointStress()
{
	Robot dummyRobot = Robot(*this);
	for (int a = 0; a < dummyRobot.numberOfArms; a++) {
		dummyRobot.arms[a].angle = 0;
	}
	dummyRobot.validateRobot();
	return dummyRobot.calculateJointStress(0);
}

void Robot::calculateTorqueColor(int id, D2D1_COLOR_F* pColor)
{
	float maxTorque = calculateMaxJointStress();
	float torque = calculateJointStress(id);

	if (torque < maxTorque / 2) {
		pColor->r = torque / (maxTorque / 2.0f);
		pColor->g = 1;
	}
	else {
		pColor->r = 1;
		pColor->g = 1 - ((2 * torque / maxTorque - 1));
	}

	pColor->b = 0;
	pColor->a = 1;
}

// ====================| GETTERS AND SETTERS |======================

// GETTERS

float Robot::getReach() {
	float reach = 0;
	// return the reach of the "wrist"
	for (int a = 0; a < 2; a++) {
		reach += arms[a].length;
	}
	return reach;
}

float Robot::getArmLength(int id) {
	return arms[id].length;
}

D2D_POINT_2F Robot::getArmStart(int id) {
	return arms[id].start;
}

D2D_POINT_2F Robot::getArmEnd(int id) {
	return arms[id].end;
}

float Robot::getArmAngle(int id) {
	return arms[id].angle;
}

float Robot::getArmWeight(int id) {
	return arms[id].weight;
}

float Robot::getArmAngularVelocity(int id) {
	return arms[id].angularVelocity;
}

D2D_POINT_2F Robot::getHome()
{
	return relHomePos;
}

bool Robot::isToHome()
{
	return toHome;
}

bool Robot::isOnMission()
{
	return onMission;
}

// SETTERS

void Robot::setArmAngle(int id, float newAngle) {
	arms[id].angle = newAngle;
}

void Robot::setArmStart(int id, D2D_POINT_2F start) {
	arms[id].start = start;
}

void Robot::setArmEnd(int id, D2D_POINT_2F end) {
	arms[id].end = end;
}

void Robot::setArmAngularVelocity(int id, float angularVelocity) {
	arms[id].angularVelocity = angularVelocity;
}

void Robot::setMissionStatus(bool status) {
	onMission = status;
}

void Robot::setAlignmentStatus(bool status)
{
	isAligningTool = status;
}

void Robot::setTarget(D2D_POINT_2F target)
{
	this->target = target;
}

void Robot::setHome(D2D_POINT_2F homePos)
{
	this->relHomePos = homePos;
}
