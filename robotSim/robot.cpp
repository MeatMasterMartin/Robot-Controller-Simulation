#include "robot.h"
#include "robotSim.h"

Robot::Robot(int arms, float lengths[MAX_ARMS])
{
	assert(arms >= 1);
	numberOfArms = arms;
	float angle = 0.0f;
	for (int p = 0; p < arms; p++) {
		if (p % 2 == 0) {
			angle = -PI / 4.0f;
		}
		else {
			angle = -PI;
		}
		this->arms[p] = { lengths[p],				// length
					3.0f,					// weight
					angle,					// angle
					std::pair<float, float>{-PI / 8.0f, -7.0f * PI / 8.0f}, // minMaxAngle
					0.0f,					// angularVelocity
					true,					// atLimit
					D2D_POINT_2F({0,0}),	// start
					D2D_POINT_2F({0,0})		// end
		};
	}
	validateRobot();
}

Robot::Robot()
{
}

Robot::~Robot()
{
}

void Robot::initialize() {

}

void Robot::validateRobot()
{
	updateArm(0);

	for (int a = 1; a < getNrOfArms(); a++) {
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

void Robot::followLine(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush)
{
	assert(numberOfArms == 3);

	// draw line to follow.
	D2D_POINT_2F base = getArmStart(0);
	D2D1_POINT_2F point1 = D2D1::Point2F(base.x - 100, base.y - 50);
	D2D1_POINT_2F point2 = D2D1::Point2F(base.x + 100, base.y - 50);

	pRT->DrawLine(point1, point2, pBrush);

	// calculate distance to line.

}


float Robot::getReach() {
	float reach = 0;
	for (int a = 0; a < numberOfArms; a++) {
		reach += arms[a].length;
	}
	return reach;
}

void Robot::updateArm(int id) {
	float length = getArmLength(id);
	float angle = getArmAngle(id);
	D2D_POINT_2F start = getArmStart(id);

	arms[id].end = utils::pointExtend(start, angle, length);
}

void Robot::updateArmReverse(int id) {
	float length = getArmLength(id);
	float angle = getArmAngle(id);
	D2D_POINT_2F end = getArmEnd(id);
	updateAngle(id);


	arms[id].start = utils::pointExtend(end, angle + PI, length);
}

void Robot::updateAngle(int arm_id) {
	D2D_POINT_2F start = arms[arm_id].start;
	D2D_POINT_2F end = arms[arm_id].end;

	float newAngle = atan2f(end.y - start.y, end.x - start.x);
	arms[arm_id].angle = newAngle;
}
