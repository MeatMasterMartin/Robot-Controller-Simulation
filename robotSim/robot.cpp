#include "robot.h"
#include "robotSim.h"

Robot::Robot(int pivots, float lengths[MAX_ARMS])
{
	assert(pivots > 1);
	numberOfPivots = pivots;
	for (int p = 0; p < pivots - 1; p++) {
		arms[p] = { lengths[p],				// length
					3.0f,					// weight
					0.0f,					// angle
					std::pair<float, float>{-std::_Pi_val, std::_Pi_val}, // minMaxAngle
					0.0f,					// angularVelocity
					true,					// atLimit
					D2D_POINT_2F({0,0}),	// start
					D2D_POINT_2F({0,0})		// end
		};
	}
}

Robot::Robot()
{
}

Robot::~Robot()
{
}

void Robot::validateRobot(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush)
{
	updateArm(0);

	for (int a = 1; a < getNrOfPivots(); a++) {
		arms[a].start = arms[a - 1].end;
		updateArm(a);
	}
}

void Robot::rotateArm(int id, float angle)
{
	assert(id < numberOfPivots - 1);
	D2D1::Matrix3x2F rotMatrix;
	D2D1MakeRotateMatrix(angle, arms[id].start, &rotMatrix);
	for (int j = id; j < numberOfPivots; j++) {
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
		arms[numberOfPivots - 1].end = cursor;
		updateAngle(numberOfPivots - 1);
		updateArmReverse(numberOfPivots - 1);
		for (int a = numberOfPivots - 2; a >= 0; a--) {
			arms[a].end = arms[a + 1].start;
			updateAngle(a);
			updateArmReverse(a);
		}

		// go opposite way to correct overreach.
		arms[0].start = base;
		updateAngle(0);
		updateArm(0);
		for (int a = 1; a < numberOfPivots - 1; a++) {
			arms[a].start = arms[a - 1].end;
			updateAngle(a);
			updateArm(a);
		}

		// calculate error in distances between nodes
		error += utils::calcLength2Points(base, arms[0].start);
		for (int a = 1; a < numberOfPivots - 1; a++) {
			error += utils::calcLength2Points(arms[a].start, arms[a - 1].end);
		}
	} while (error > 0.1f);
}

void Robot::followLine(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush)
{
	assert(numberOfPivots == 3);

	// draw line to follow.
	D2D_POINT_2F base = getArmStart(0);
	D2D1_POINT_2F point1 = D2D1::Point2F(base.x - 100, base.y - 50);
	D2D1_POINT_2F point2 = D2D1::Point2F(base.x + 100, base.y - 50);

	pRT->DrawLine(point1, point2, pBrush);

	// calculate distance to line.

}


float Robot::getReach() {
	float reach = 0;
	for (int a = 0; a < numberOfPivots - 1; a++) {
		reach += arms[a].length;
	}
	return reach;
}

void Robot::updateArm(int id) {
	float length = getArmLength(id);
	float angle = getArmAngle(id);
	D2D_POINT_2F start = getArmStart(id);
	updateAngle(id);

	arms[id].end = utils::pointExtend(start, angle, length);
}

void Robot::updateArmReverse(int id) {
	float length = getArmLength(id);
	float angle = getArmAngle(id);
	D2D_POINT_2F end = getArmEnd(id);
	updateAngle(id);


	arms[id].start = utils::pointExtend(end, angle + std::_Pi_val, length);
}

void Robot::updateAngle(int arm_id) {
	D2D_POINT_2F start = arms[arm_id].start;
	D2D_POINT_2F end = arms[arm_id].end;

	float newAngle = atan2f(end.y - start.y, end.x - start.x);
	arms[arm_id].angle = newAngle;
}
