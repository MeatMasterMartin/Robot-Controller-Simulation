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

void Robot::move()
{
}

// angleOffset is used to calculate non-horizontal paths.
void Robot::followHorizontalLine(float height, float velocity, float angleOffset)
{

	height = -height;
	//start with 2 arms to follow a point
	assert(numberOfArms == 2);

	float l_0 = arms[0].length;
	float l_1 = arms[1].length;
	assert(fabsf(height) <= (l_0 + l_1));

	float a_0 = arms[0].angle + angleOffset;

	if (!onMission) {
		//arms[1].angle = asinf(fminf(fmaxf((height - l_0 * sinf(a_0)) / l_1, -1.0f), 1.0f));
		//validateRobot();
		onMission = true;
	}

	float a_1 = arms[1].angle + angleOffset;


	D2D1_POINT_2F base = arms[0].start;
	D2D1_POINT_2F toolPos = arms[1].end;


	//float maxX = sqrtf(powf(getReach(), 2) - powf(height, 2)) - 10;
	//float minX = -maxX;
	//if (((toolPos.x - base.x) >= maxX && !forward) || ((toolPos.x - base.x) <= minX && forward)) {
	//	forward = !forward;
	//}

	//if (!forward) {
	//	velocity *= -1.0f;
	//}

	arms[1].angularVelocity = (velocity / (l_1 * (sinf(a_1) - tanf(a_0) * cosf(a_1))));
	arms[0].angularVelocity = -arms[1].angularVelocity * ((l_1 * cosf(a_1)) / (l_0 * cosf(a_0)));

	arms[0].angle += arms[0].angularVelocity * DT;
	arms[1].angle += arms[1].angularVelocity * DT;
	validateRobot();
}

void Robot::followLineToDestination(D2D_POINT_2F cursor, float toolVelocity)
{
	float minError = 0.1f;

	D2D_POINT_2F toolPos = arms[numberOfArms - 1].end;
	D2D_POINT_2F base = arms[0].start;
	float angle = atan2f(cursor.y - toolPos.y, cursor.x - toolPos.x);
	D2D_MATRIX_3X2_F rotMatrix = D2D1::Matrix3x2F::Rotation(angle, arms[0].start);

	float height = sinf(angle) * (cosf(angle) * ((toolPos.y - base.y) / sinf(angle)) - (toolPos.x - base.x));
	float angleOffset = PI - angle;
	if (utils::calcLength2Points(cursor, toolPos) >= minError) {
		followHorizontalLine(height, toolVelocity, angleOffset);
	}
	else {
		onMission = false;
	}
}


float Robot::getReach() {
	float reach = 0;
	for (int a = 0; a < numberOfArms; a++) {
		reach += arms[a].length;
	}
	return reach;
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

void Robot::updateAngle(int arm_id) {
	D2D_POINT_2F start = arms[arm_id].start;
	D2D_POINT_2F end = arms[arm_id].end;

	float newAngle = atan2f(end.y - start.y, end.x - start.x);
	arms[arm_id].angle = newAngle;
}
