#include "robot.h"
#include "robotSim.h"

Robot::Robot(int pivots, float lengths[MAX_ARMS])
{
	assert(pivots > 1);
	numberOfPivots = pivots;
	for (int p = 0; p < pivots - 1; p++) {
		arms[p] = { p,		// id
					lengths[p],		// length
					3.0f,	// weight
					0.0f,	// angle
					{0, 0}	// coord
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
	D2D1_POINT_2F point1;
	D2D1_POINT_2F point2;
	Robot::Coord coord;
	float angle;
	float length;
	for (int a = 0; a < this->getNrOfPivots(); a++) {
		coord = this->getArmCoords(a);
		angle = this->getArmAngle(a);
		length = this->getArmLength(a);

		if (a == 0) {
			point1 = D2D1::Point2F(coord.x, coord.y);
			point2 = D2D1::Point2F(coord.x + (cosf(angle) * length),
				coord.y + sinf(angle) * length);

			pRT->DrawLine(point1, point2, pBrush, 10.0f);
			continue;
		}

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

void Robot::followLine(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBrush)
{
	assert(this->numberOfPivots == 3);

	// draw line to follow.
	Coord base = this->getArmCoords(0);
	D2D1_POINT_2F point1 = D2D1::Point2F(base.x - 100, base.y - 50);
	D2D1_POINT_2F point2 = D2D1::Point2F(base.x + 100, base.y - 50);

	pRT->DrawLine(point1, point2, pBrush);

	// calculate distance to line.
	
}
