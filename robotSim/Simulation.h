#pragma once
#include "robot.h"
#include "robotSim.h"

// The physical simulation of the robot sim. Robot controller operates within the simulation.
class Simulation
{
private:
	float dt = 0.1f;
	float g = 9.8f;

public:
};

HRESULT step(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBlackBrush, Robot* rob, HWND hWnd);

