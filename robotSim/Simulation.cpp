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
	m_cursor{ NULL, NULL }
{
	float lengths[MAX_ARMS] = { 100, 100, 40, 20 };
	m_pRobot = new Robot(3, lengths);
	m_rangeVisualizer = D2D1::Ellipse(m_pRobot->getArmStart(0), m_pRobot->getReach(), m_pRobot->getReach());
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

	static const WCHAR msc_fontName[] = L"Terminal";
	static const FLOAT msc_fontSize = 15;

	HRESULT hr = D2D1CreateFactory(
		D2D1_FACTORY_TYPE_SINGLE_THREADED,
		&m_pD2DFactory
	);

	if (SUCCEEDED(hr)) {
		hr = m_pD2DFactory->CreateStrokeStyle(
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
	}

	// Used to display debug info.
	if (SUCCEEDED(hr)) {
		hr = DWriteCreateFactory(
			DWRITE_FACTORY_TYPE_SHARED,
			__uuidof(m_pDWriteFactory),
			reinterpret_cast<IUnknown**>(&m_pDWriteFactory)
		);
	}

	if (SUCCEEDED(hr))
	{
		// Create a DirectWrite text format object.
		hr = m_pDWriteFactory->CreateTextFormat(
			msc_fontName,
			NULL,
			DWRITE_FONT_WEIGHT_NORMAL,
			DWRITE_FONT_STYLE_NORMAL,
			DWRITE_FONT_STRETCH_NORMAL,
			msc_fontSize,
			L"", //locale
			&m_pTextFormat
		);
	}

	if (SUCCEEDED(hr))
	{
		// Center the text horizontally and vertically.
		m_pTextFormat->SetTextAlignment(DWRITE_TEXT_ALIGNMENT_LEADING);

		m_pTextFormat->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
	}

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

			m_pRT->CreateSolidColorBrush(
				D2D1::ColorF(D2D1::ColorF::Black),
				&m_pBlackBrush
			);

			// Place the robot on these coordinates.
			m_pRobot->setArmStart(0, D2D1::Point2F(rc.right / 2, rc.bottom / 2));
			m_pRobot->validateRobot();
			m_cursor = m_pRobot->getArmEnd(m_pRobot->numberOfArms - 1);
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

		// Draw robot.
		for (int a = 0; a < m_pRobot->numberOfArms; a++) {
			m_pRT->DrawLine(m_pRobot->getArmStart(a), m_pRobot->getArmEnd(a), m_pRedBrush, 10.0f - 2 * a);
		}

		// Draw joints with loads.
		for (int a = 0; a < m_pRobot->numberOfArms; a++) {

			m_pRobot->calculateTorqueColor(a, &m_clr);

			m_pRT->CreateSolidColorBrush(
				m_clr,
				&m_pJointBrush
			);

			m_pRT->FillEllipse(
				D2D1::Ellipse(m_pRobot->getArmStart(a), 10.0f, 10.0f),
				m_pJointBrush
			);
		}

		// Draw range visualizer.
		m_rangeVisualizer.point = m_pRobot->getArmStart(0);
		m_pRT->DrawEllipse(&m_rangeVisualizer, m_pRedBrush, 3.0f, m_pRangeStrokeStyle);

		// Draw cursor.
		D2D1_ELLIPSE cursorEllipse = D2D1::Ellipse(m_cursor, 5, 5);
		m_pRT->DrawEllipse(cursorEllipse, m_pRedBrush);

		// If debug, display information.
#ifdef DEBUG

		float error = utils::calcLength2Points(m_cursor, m_pRobot->getArmEnd(m_pRobot->numberOfArms - 1));

		int const arraysize = 50;
		TCHAR pszDest[arraysize] = { 0 };
		size_t cbDest = arraysize * sizeof(TCHAR);

		LPCTSTR pszFormat = TEXT("%s %07.3f %s %s");
		const WCHAR* pszTxt = L"dist/toHome/onMission: ";

		HRESULT hr = StringCbPrintfW(pszDest, cbDest, pszFormat, pszTxt, error, m_pRobot->isToHome() ? L"true" : L"false", m_pRobot->isOnMission() ? L"true" : L"false");

		m_pRT->DrawText(
			pszDest,
			ARRAYSIZE(pszDest) - 1,
			m_pTextFormat,
			D2D1::RectF(0, 0, m_pRT->GetSize().width, m_pRT->GetSize().height),
			m_pBlackBrush
		);

#endif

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

		m_pRobot->setArmStart(0, D2D1::Point2F(width / 2, height / 2));
		m_pRobot->updateArm(0);

		m_pRobot->setHome(
			D2D1::Point2F(
				m_pRobot->getArmStart(0).x + m_pRobot->getHome().x,
				m_pRobot->getArmStart(0).y + m_pRobot->getHome().y
			)
		);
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

				// run program.
				pSimulation->m_pRobot->run();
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
				pSimulation->m_pRobot->setTarget(pSimulation->m_cursor);
				pSimulation->m_pRobot->setMissionStatus(true);
				pSimulation->m_pRobot->setAlignmentStatus(true);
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
