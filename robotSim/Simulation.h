#pragma once
#include "robot.h"
#include "robotSim.h"

#ifndef HINST_THISCOMPONENT
EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#define HINST_THISCOMPONENT ((HINSTANCE)&__ImageBase)
#endif


// The physical simulation of the robot sim. Robot controller operates within the simulation.
class Simulation
{
public:
    Simulation();
    ~Simulation();

    HRESULT Initialize();

    void RunMessageLoop();

private:
    HRESULT CreateDeviceIndependentResources();
    HRESULT CreateDeviceResources();
    void DiscardDeviceResources();

    HRESULT OnRender();

    void OnResize(
        UINT width,
        UINT height
    );

    void OnTimer();

    static LRESULT CALLBACK WndProc(
        HWND hWnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam
    );

private:
    HWND m_hwnd;
    ID2D1Factory* m_pD2DFactory;
    ID2D1HwndRenderTarget* m_pRT;
    ID2D1PathGeometry* m_pPathGeometry;
    ID2D1PathGeometry* m_pObjectGeometry;
    ID2D1SolidColorBrush* m_pRedBrush;
    ID2D1SolidColorBrush* m_pYellowBrush;
    D2D1_POINT_2F cursor;

	Robot m_Robot;
    
    // physical constants
	float dt = 0.1f;
	float g = 9.8f;

    DWM_TIMING_INFO m_DwmTimingInfo;


private:
};

HRESULT step(ID2D1HwndRenderTarget* pRT, ID2D1SolidColorBrush* pBlackBrush, Robot* rob);

