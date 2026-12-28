#include "utils.h"

float utils::calcLength2Points(D2D_POINT_2F point1, D2D_POINT_2F point2)
{
	return hypotf(point1.x - point2.x, point1.y - point2.y);
}

void utils::pointExtend(D2D_POINT_2F* point, float angle, float length)
{
	point->x += cosf(angle) * length;
	point->y += sinf(angle) * length;
}

D2D_POINT_2F utils::pointExtend(D2D_POINT_2F point, float angle, float length)
{
	D2D_POINT_2F newPoint = point;
	newPoint.x += cosf(angle) * length;
	newPoint.y += sinf(angle) * length;
	return newPoint;
}

float utils::getLengthToPath(float angle, D2D_POINT_2F base, D2D_POINT_2F target)
{
	return sinf(angle) * (cosf(angle) * ((target.y - base.y) / sinf(angle)) - (target.x - base.x));
}

float utils::findNearestAngleDiff(float angle, float targetAngle)
{
	// find quadrants.

	assert((angle <= PI && angle >= -PI) && (targetAngle <= PI && targetAngle >= -PI));

	int quad = findQuadrant(angle);
	int targetQuad = findQuadrant(targetAngle);


	// find shortest path.
	if (quad == 2 && targetQuad == 3) {
		return targetAngle - (angle + 2 * PI);
	}
	else if (quad == 3 && targetQuad == 2) {
		return (targetAngle + 2 * PI) - angle;
	}

	if ((quad == 2 && targetQuad == 4) || (quad == 1 && targetQuad == 3)) {
		if (fabsf(targetAngle - (angle + 2 * PI)) < fabsf(targetAngle - angle)) {
			return targetAngle - (angle + 2 * PI);
		}
		else {
			return targetAngle - angle;
		}
	}
	else if ((quad == 4 && targetQuad == 2) || (quad == 3 && targetQuad == 1)) {
		if (fabsf(targetAngle + 2 * PI - angle) < fabsf(targetAngle - angle)) {
			return targetAngle + 2 * PI - angle;
		}
		else {
			return targetAngle - angle;
		}
	}

	return targetAngle - angle;
}

int utils::findQuadrant(float angle) {

	int result;
	if (angle < 0.0f) {
		angle > -PI / 2.0f ? result = 1 : result = 2;
	}
	else {
		angle > PI / 2.0f ? result = 3 : result = 4;
	}

	return result;
}
