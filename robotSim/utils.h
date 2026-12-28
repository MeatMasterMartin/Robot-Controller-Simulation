#pragma once
#include "robotSim.h"

class utils
{
public:
	static float calcLength2Points(D2D_POINT_2F point1, D2D_POINT_2F point2);
	static void pointExtend(D2D_POINT_2F* point, float angle, float length);
	static D2D_POINT_2F pointExtend(D2D_POINT_2F point, float angle, float length);
	static float getLengthToPath(float angle, D2D_POINT_2F base, D2D_POINT_2F target);
	static float findNearestAngleDiff(float angle, float targetAngle);
	static int findQuadrant(float angle);
};

