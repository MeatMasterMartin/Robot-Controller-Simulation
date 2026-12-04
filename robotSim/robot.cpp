#include "robot.h"
#include "robotSim.h"
#include "utils.h"

Robot::Robot(int pivots, float lengths[MAX_ARMS])
{
	assert(pivots > 1);
	numberOfPivots = pivots;
	for (int p = 0; p < pivots - 1; p++) {
		arms[p] = { lengths[p],				// length
					3.0f,					// weight
					0.0f,					// angle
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

void Robot::constructRobot(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush)
{
	D2D1_POINT_2F point1, point2;
	float angle = this->getArmAngle(0);
	float length = this->getArmLength(0);

	this->updateArm(0);
	this->updateAngle(0);

	point1 = this->getArmStart(0);
	point2 = D2D1::Point2F(point1.x + (cosf(angle) * length),
		point1.y + sinf(angle) * length);

	pRT->DrawLine(point1, point2, pBrush, 10.0f);

	for (int a = 1; a < this->getNrOfPivots(); a++) {
		this->updateArm(a);
		this->updateAngle(a);
		angle = this->getArmAngle(a);
		length = this->getArmLength(a);

		point1 = point2;
		point2 = D2D1::Point2F(point1.x + cosf(angle) * length,
			point1.y + sinf(angle) * length);
		pRT->DrawLine(point1, point2, pBrush, 10.0f - a);
	}
}

void Robot::rotateArm(int id, float angle)
{
	assert(id < numberOfPivots - 1);
	D2D1::Matrix3x2F rotMatrix;
	D2D1MakeRotateMatrix(angle, arms[id].start, &rotMatrix);
	for (int j = id; j < numberOfPivots; j++) {
		arms[j].angle += angle;
		arms[j].start = rotMatrix.TransformPoint(arms[j].start);
		arms[j].end = rotMatrix.TransformPoint(arms[j].end);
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
	assert(this->numberOfPivots == 3);

	// draw line to follow.
	D2D_POINT_2F base = this->getArmStart(0);
	D2D1_POINT_2F point1 = D2D1::Point2F(base.x - 100, base.y - 50);
	D2D1_POINT_2F point2 = D2D1::Point2F(base.x + 100, base.y - 50);

	pRT->DrawLine(point1, point2, pBrush);

	// calculate distance to line.

}
