#include "Simulation.h"
#include "robotSim.h"
#include "robot.h"


HRESULT step(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBlackBrush, Robot* rob, HWND hWnd) {
	pRT->BeginDraw();
	pRT->Clear(D2D1::ColorF(D2D1::ColorF::White));

	// TEST: see if robot is constructed properly.
	// set arms in random angles.
	D2D1_POINT_2F point1;
	D2D1_POINT_2F point2;
	for (int a = 0; a < rob->getNrOfPivots(); a++) {
		if (a == 0) {
			point1 = D2D1::Point2F(rob->getArmCoords(a).x, rob->getArmCoords(a).y);
			point2 = D2D1::Point2F(rob->getArmCoords(a).x + (cosf(rob->getArmAngle(a)) * rob->getArmLength(a)),
				rob->getArmCoords(a).y + sinf(rob->getArmAngle(a)) * rob->getArmLength(a));

			pRT->DrawLine(point1, point2, pBlackBrush, 10.0f);
			continue;
		}

		rob->setArmAngle(0, rob->getArmAngle(0) + 0.01f);
		point1 = point2;
		point2 = D2D1::Point2F(point1.x + cosf(rob->getArmAngle(a)) * rob->getArmLength(a),
			point1.y + sinf(rob->getArmAngle(a)) * rob->getArmLength(a));
		pRT->DrawLine(point1, point2, pBlackBrush, 10.0f - a);
	}

	HRESULT hr = pRT->EndDraw();
	if (SUCCEEDED(hr)) {
		PostMessageA(hWnd, WM_NULL, 0, 0);
		return 0;
	}
	PostMessageA(hWnd, WM_NULL, 0, 0);
	return 1;
}