#include "utils.h"

float utils::calcLength2Points(D2D_POINT_2F point1, D2D_POINT_2F point2)
{
    return hypotf(point1.x - point2.x, point1.y - point2.y);
}
