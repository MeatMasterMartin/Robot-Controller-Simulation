#include "Simulation.h"
#include "robotSim.h"
#include "robot.h"



Simulation::Simulation() :
	m_hwnd(NULL),
	m_pD2DFactory(NULL),
	m_pRT(NULL),
	m_pPathGeometry(NULL),
	m_pObjectGeometry(NULL),
	m_pRedBrush(NULL),
	m_pYellowBrush(NULL),
	m_pRangeStrokeStyle(NULL),
	m_Robot(Robot::Robot()),
	m_cursor{ NULL, NULL }
{
}

Simulation::~Simulation()
{
}

HRESULT Simulation::Initialize()
{
	HRESULT hr;

	// register window
	WNDCLASSEX wcex = { sizeof(WNDCLASSEX) };
	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = Simulation::WndProc;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = sizeof(LONG_PTR);
	wcex.hInstance = HINST_THISCOMPONENT;
	wcex.hbrBackground = NULL;
	wcex.lpszMenuName = NULL;
	wcex.hCursor = LoadCursor(NULL, IDI_APPLICATION);
	wcex.lpszClassName = L"D2DDemoApp";

	RegisterClassExW(&wcex);

	hr = CreateDeviceIndependentResources();
	if (SUCCEEDED(hr)) {
		// Create the application window.
		//
		// Because the CreateWindow function takes its size in pixels, we
		// obtain the system DPI and use it to scale the window size.

		m_hwnd = CreateWindow(
			L"D2DDemoApp",
			L"Direct2D demo application",
			WS_OVERLAPPEDWINDOW,
			CW_USEDEFAULT,
			CW_USEDEFAULT,
			0,
			0,
			NULL,
			NULL,
			HINST_THISCOMPONENT,
			this);

		if (m_hwnd)
		{
			// Because the SetWindowPos function takes its size in pixels, we
			// obtain the window's DPI, and use it to scale the window size.
			float dpi = GetDpiForWindow(m_hwnd);

			SetWindowPos(
				m_hwnd,
				NULL,
				NULL,
				NULL,
				static_cast<int>(ceil(640.f * dpi / 96.f)),
				static_cast<int>(ceil(480.f * dpi / 96.f)),
				SWP_NOMOVE);

			hr = m_hwnd ? S_OK : E_FAIL;

			if (SUCCEEDED(hr))
			{
				ZeroMemory(&m_DwmTimingInfo, sizeof(m_DwmTimingInfo));
				m_DwmTimingInfo.cbSize = sizeof(m_DwmTimingInfo);

				// Get the composition refresh rate. If the DWM isn't running,
				// get the refresh rate from GDI -- probably going to be 60Hz
				if (FAILED(DwmGetCompositionTimingInfo(NULL, &m_DwmTimingInfo)))
				{
					HDC hdc = GetDC(m_hwnd);
					m_DwmTimingInfo.rateCompose.uiDenominator = 1;
					m_DwmTimingInfo.rateCompose.uiNumerator = GetDeviceCaps(hdc, VREFRESH);
					ReleaseDC(m_hwnd, hdc);
				}

				ShowWindow(m_hwnd, SW_SHOWNORMAL);

				UpdateWindow(m_hwnd);
			}
		}
		else {
			hr = E_FAIL;
		}
	}
	return hr;
}

HRESULT Simulation::CreateDeviceIndependentResources() {

	HRESULT hr = D2D1CreateFactory(
		D2D1_FACTORY_TYPE_SINGLE_THREADED,
		&m_pD2DFactory
	);

	m_pD2DFactory->CreateStrokeStyle(
		D2D1::StrokeStyleProperties(
			D2D1_CAP_STYLE_FLAT,
			D2D1_CAP_STYLE_FLAT,
			D2D1_CAP_STYLE_FLAT,
			D2D1_LINE_JOIN_MITER,
			10.0f,
			D2D1_DASH_STYLE_DASH,
			0.0f),
		NULL,
		0,
		&m_pRangeStrokeStyle
	);

	float lengths[MAX_ARMS] = { 100, 50, 85, 20 };
	m_Robot = Robot::Robot(2, lengths);
	m_Robot.setArmAngle(0, -9.0f * PI / 10.0f); // initialize for following line.
	m_GhostRobot = m_Robot;
	m_rangeVisualizer = D2D1::Ellipse(m_Robot.getArmStart(0), m_Robot.getReach(), m_Robot.getReach());

	return hr;
}

HRESULT Simulation::CreateDeviceResources()
{
	HRESULT hr = S_OK;

	if (!m_pRT) {

		// Obtain the size of the drawing area.
		RECT rc;
		GetClientRect(m_hwnd, &rc);

		// Create a Direct2D render target
		hr = m_pD2DFactory->CreateHwndRenderTarget(
			D2D1::RenderTargetProperties(),
			D2D1::HwndRenderTargetProperties(
				m_hwnd,
				D2D1::SizeU(
					rc.right - rc.left,
					rc.bottom - rc.top)
			),
			&m_pRT
		);

		if (SUCCEEDED(hr))
		{
			m_pRT->CreateSolidColorBrush(
				D2D1::ColorF(D2D1::ColorF::Red),
				&m_pRedBrush
			);

			m_pRT->CreateSolidColorBrush(
				D2D1::ColorF(D2D1::ColorF::Yellow),
				&m_pYellowBrush
			);

			// Place the robot on these coordinates.
			m_Robot.setArmStart(0, D2D1::Point2F(rc.right / 2, rc.bottom / 2));
			m_GhostRobot.setArmStart(0, m_Robot.getArmStart(0));
			m_Robot.validateRobot();
			m_GhostRobot.validateRobot();
			m_cursor = m_Robot.getArmEnd(m_Robot.getNrOfArms() - 1);
		}
	}
	return hr;
}

void Simulation::DiscardDeviceResources()
{
	SafeRelease(&m_pRT);
	SafeRelease(&m_pRedBrush);
	SafeRelease(&m_pYellowBrush);
}

HRESULT Simulation::OnRender() {
	HRESULT hr;

	hr = CreateDeviceResources();
	if (SUCCEEDED(hr) && !(m_pRT->CheckWindowState() & D2D1_WINDOW_STATE_OCCLUDED)) {

		m_pRT->BeginDraw();

		m_pRT->Clear(D2D1::ColorF(D2D1::ColorF::White));
		m_Robot.validateRobot();
		m_GhostRobot.validateRobot();

		float height = m_Robot.getReach() * 0.5f;

		m_pRT->DrawLine(
			D2D1::Point2F(0.0f, m_Robot.getArmStart(0).y - height),
			D2D1::Point2F(m_pRT->GetSize().width, m_Robot.getArmStart(0).y - height),
			m_pRedBrush
		);

		for (int a = 0; a < m_Robot.getNrOfArms(); a++) {
			m_pRT->DrawLine(m_GhostRobot.getArmStart(a), m_GhostRobot.getArmEnd(a), m_pYellowBrush, 10.0f - 2 * a);
			m_pRT->DrawLine(m_Robot.getArmStart(a), m_Robot.getArmEnd(a), m_pRedBrush, 10.0f - 2 * a);
		}

		m_rangeVisualizer.point = m_Robot.getArmStart(0);

		m_pRT->DrawEllipse(&m_rangeVisualizer, m_pRedBrush, 3.0f, m_pRangeStrokeStyle);

		D2D1_ELLIPSE cursorEllipse = D2D1::Ellipse(m_cursor, 5, 5);

		m_pRT->DrawEllipse(cursorEllipse, m_pRedBrush);

		hr = m_pRT->EndDraw();

		if (hr == D2DERR_RECREATE_TARGET)
		{
			hr = S_OK;
			DiscardDeviceResources();
		}
	}

	InvalidateRect(m_hwnd, NULL, FALSE);
	return hr;
}

// takes a step in the simulation.
void Simulation::step()
{

}

void Simulation::OnResize(UINT width, UINT height)
{
	if (m_pRT)
	{
		D2D1_SIZE_U size;
		size.width = width;
		size.height = height;

		// Note: This method can fail, but it's okay to ignore the
		// error here -- it will be repeated on the next call to
		// EndDraw.
		m_pRT->Resize(size);

		m_Robot.setArmStart(0, D2D1::Point2F(width / 2, height / 2));
		m_GhostRobot.setArmStart(0, D2D1::Point2F(width / 2, height / 2));
		m_Robot.updateArm(0);
		m_GhostRobot.updateArm(0);
	}
}

void Simulation::RunMessageLoop()
{
	MSG msg;

	while (GetMessage(&msg, NULL, 0, 0))
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
// https://github.com/microsoft/Windows-classic-samples/blob/main/Samples/Win7Samples/multimedia/Direct2D/SimplePathAnimationSample/SimplePathAnimationSample.cpp#L484
LRESULT CALLBACK Simulation::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	LRESULT result = 0;

	if (message == WM_CREATE)
	{
		LPCREATESTRUCT pcs = (LPCREATESTRUCT)lParam;
		Simulation* pSimulation = (Simulation*)pcs->lpCreateParams;

		::SetWindowLongPtrW(
			hWnd,
			GWLP_USERDATA,
			reinterpret_cast<LONG_PTR>(pSimulation)
		);

		result = 1;
	}
	else
	{
		Simulation* pSimulation = reinterpret_cast<Simulation*>(
			::GetWindowLongPtrW(
				hWnd,
				GWLP_USERDATA
			));

		bool wasHandled = false;

		if (pSimulation)
		{
			switch (message)
			{
			case WM_SIZE:
			{
				UINT width = LOWORD(lParam);
				UINT height = HIWORD(lParam);
				pSimulation->OnResize(width, height);
			}
			result = 0;
			wasHandled = true;
			break;

			case WM_PAINT:
			case WM_DISPLAYCHANGE:
			{
				PAINTSTRUCT ps;
				BeginPaint(hWnd, &ps);

				float height = pSimulation->m_Robot.getReach() * 0.5f;

				pSimulation->m_Robot.followLine(height, 400.0f);


				//float reach = pSimulation->m_Robot.getReach();
				//D2D_POINT_2F base = pSimulation->m_Robot.getArmStart(0);
				//if (reach > hypotf(base.x - pSimulation->m_cursor.x, base.y - pSimulation->m_cursor.y)) {

				//	// Settle ghost into position.
				//	pSimulation->m_GhostRobot.recursiveFollowing(pSimulation->m_cursor);
				//}

				//float angularDiff = 0;
				//for (int a = 0; a < pSimulation->m_Robot.getNrOfArms(); a++) {
				//	angularDiff = pSimulation->m_GhostRobot.getArmAngle(a) - pSimulation->m_Robot.getArmAngle(a);
				//	pSimulation->m_Robot.setArmAngularVelocity(a, angularDiff);
				//	pSimulation->m_Robot.rotateArm(a, pSimulation->m_Robot.getArmAngularVelocity(a));
				//}

				pSimulation->OnRender();
				EndPaint(hWnd, &ps);
			}
			result = 0;
			wasHandled = true;
			break;

			case WM_LBUTTONDOWN:
			{
				FLOAT x = GET_X_LPARAM(lParam);
				FLOAT y = GET_Y_LPARAM(lParam);
				pSimulation->m_cursor = { x,y };
			}
			result = 0;
			wasHandled = true;
			break;

			case WM_DESTROY:
			{
				PostQuitMessage(0);
			}
			result = 1;
			wasHandled = true;
			break;
			}
		}

		if (!wasHandled)
		{
			result = DefWindowProc(hWnd, message, wParam, lParam);
		}
	}
	return result;
}
