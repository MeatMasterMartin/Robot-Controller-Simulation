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
	for (int j = id; j < numberOfPivots; j++) {
		this->arms[j].angle += angle;
	}
}

void Robot::recursiveFollowing()
{
	FLOAT error = INFINITY;
	D2D_POINT_2F base = this->getArmStart(0);
	while (error > 0.01f) {
		for (int a = this->numberOfPivots - 1; a > 0; a--) {

		}
	}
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
