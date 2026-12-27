#pragma once
#include "robot.h"
#include "robotSim.h"
#include <string>
#include <sstream>
#include <strsafe.h>

#ifndef HINST_THISCOMPONENT
EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#define HINST_THISCOMPONENT ((HINSTANCE)&__ImageBase)
#endif

// comment this out to disable debug information.
#define DEBUG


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
    void step();

    void OnResize(
        UINT width,
        UINT height
    );

    static LRESULT CALLBACK WndProc(
        HWND hWnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam
    );

private:
    HWND m_hwnd;
    ID2D1Factory* m_pD2DFactory;
    IDWriteFactory* m_pDWriteFactory;
    IDWriteTextFormat* m_pTextFormat;
    ID2D1HwndRenderTarget* m_pRT;
    ID2D1PathGeometry* m_pPathGeometry;
    ID2D1PathGeometry* m_pObjectGeometry;
    ID2D1SolidColorBrush* m_pRedBrush;
    ID2D1SolidColorBrush* m_pYellowBrush;
    ID2D1SolidColorBrush* m_pBlackBrush;
    ID2D1SolidColorBrush* m_pJointBrush;
    D2D1_COLOR_F m_clr;
    DWM_TIMING_INFO m_DwmTimingInfo;
    D2D1_POINT_2F m_cursor;
    D2D1_ELLIPSE m_rangeVisualizer;
    ID2D1StrokeStyle* m_pRangeStrokeStyle;
	Robot* m_pRobot;
};

