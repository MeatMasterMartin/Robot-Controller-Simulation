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
