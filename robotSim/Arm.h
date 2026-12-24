#pragma once
// uncomment to disable assert()
// #define NDEBUG
#include <cassert>
#include "robotSim.h"

class Arm
{
private:


public:

	float length;
	float weight;
	float angle;
	float relativeAngularVelocity;
	D2D_POINT_2F start;
	D2D_POINT_2F end;

	Arm(float length, float weight, float start_angle) :
		length(length),
		weight(weight),
		angle(start_angle),
		relativeAngularVelocity(0),
		start(D2D_POINT_2F{ 0,0 }),
		end(D2D_POINT_2F{ 0,0 })
	{
	}

	Arm(Arm const& oldArm) :
		length(oldArm.length),
		weight(oldArm.weight),
		angle(oldArm.angle),
		relativeAngularVelocity(oldArm.relativeAngularVelocity),
		start(oldArm.start),
		end(oldArm.end)
	{
	}

	Arm() : length(0),
		weight(0),
		angle(0),
		relativeAngularVelocity(0),
		start(D2D_POINT_2F{ 0,0 }),
		end(D2D_POINT_2F{ 0,0 })
	{
	}

};

