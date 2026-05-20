#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <commctrl.h>
#include <string>
#include <cstdio>
#include <ctime>
#include "solarcalculator.h"

#pragma comment(lib, "comctl32.lib")

#define ID_LON_EDIT    1001
#define ID_LAT_EDIT    1002
#define ID_DATE_PICK   1003
#define ID_TIME_PICK   1004
#define ID_UTC_EDIT    1005
#define ID_BTN_CALC    1006
#define ID_BTN_NOW     1007
#define ID_STATIC_BASE 2000

HWND hLon, hLat, hDate, hTime, hUtc;
HWND hLblElev, hLblAzim, hLblDecl, hLblHA, hLblEoT;

// Helper: set window text via wide string
void setWinText(HWND hwnd, const wchar_t *fmt, ...) {
    wchar_t buf[256];
    va_list args;
    va_start(args, fmt);
    _vsnwprintf_s(buf, _countof(buf), _TRUNCATE, fmt, args);
    va_end(args);
    SetWindowTextW(hwnd, buf);
}

// Helper: get text from edit control
void getEditText(HWND hwnd, wchar_t *buf, int len) {
    GetWindowTextW(hwnd, buf, len);
}

double getEditDouble(HWND hwnd) {
    wchar_t buf[64] = {0};
    getEditText(hwnd, buf, 64);
    return _wtof(buf);
}

HFONT createFont(int height, bool bold) {
    return CreateFontW(height, 0, 0, 0,
                       bold ? FW_BOLD : FW_NORMAL,
                       FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
                       DEFAULT_PITCH | FF_DONTCARE,
                       L"Microsoft YaHei");
}

void onCalculate(HWND) {
    double lon = getEditDouble(hLon);
    double lat = getEditDouble(hLat);
    double utc = getEditDouble(hUtc);

    SYSTEMTIME stDate, stTime;
    DateTime_GetSystemtime(hDate, &stDate);
    DateTime_GetSystemtime(hTime, &stTime);

    DateTime dt;
    dt.year   = stDate.wYear;
    dt.month  = stDate.wMonth;
    dt.day    = stDate.wDay;
    dt.hour   = stTime.wHour;
    dt.minute = stTime.wMinute;
    dt.second = stTime.wSecond;

    SolarResult r = SolarCalculator::calculate(lon, lat, dt, utc);

    setWinText(hLblElev, L"%.3f°  (%s)",
               r.elevation,
               r.elevation > 0 ? L"地平线以上" : L"地平线以下");
    setWinText(hLblAzim, L"%.3f°", r.azimuth);
    setWinText(hLblDecl, L"%.3f°", r.declination);
    setWinText(hLblHA,   L"%.3f°", r.hourAngle);
    setWinText(hLblEoT,  L"%.2f min", r.equationOfTime);
}

void onNow(HWND) {
    SYSTEMTIME now;
    GetLocalTime(&now);
    DateTime_SetSystemtime(hDate, GDT_VALID, &now);
    DateTime_SetSystemtime(hTime, GDT_VALID, &now);
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        HINSTANCE hi = GetModuleHandleW(nullptr);
        HFONT hfNormal  = createFont(16, false);
        HFONT hfBold    = createFont(16, true);
        HFONT hfTitle   = createFont(24, true);

        // ---- Title ----
        HWND hTitle = CreateWindowW(L"STATIC", L"太阳高度角计算器",
                                    WS_CHILD | WS_VISIBLE | SS_CENTER,
                                    20, 14, 580, 36, hwnd, nullptr, hi, nullptr);
        SendMessageW(hTitle, WM_SETFONT, (WPARAM)hfTitle, TRUE);

        // ---- Input row helpers ----
        int y = 60, xLabel = 20, xCtrl = 130, wCtrl = 150, hCtrl = 24, gap = 32;
        auto makeLabel = [&](const wchar_t *txt, int yPos) {
            HWND h = CreateWindowW(L"STATIC", txt,
                                   WS_CHILD | WS_VISIBLE | SS_RIGHT,
                                   xLabel, yPos + 2, 100, hCtrl,
                                   hwnd, nullptr, hi, nullptr);
            SendMessageW(h, WM_SETFONT, (WPARAM)hfNormal, TRUE);
            return h;
        };

        makeLabel(L"经度 (+东/-西):", y);
        hLon = CreateWindowW(L"EDIT", L"116.407396",
                             WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT,
                             xCtrl, y, wCtrl, hCtrl, hwnd, (HMENU)ID_LON_EDIT, hi, nullptr);
        SendMessageW(hLon, WM_SETFONT, (WPARAM)hfNormal, TRUE);

        y += gap;
        makeLabel(L"纬度 (+北/-南):", y);
        hLat = CreateWindowW(L"EDIT", L"39.904200",
                             WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT,
                             xCtrl, y, wCtrl, hCtrl, hwnd, (HMENU)ID_LAT_EDIT, hi, nullptr);
        SendMessageW(hLat, WM_SETFONT, (WPARAM)hfNormal, TRUE);

        y += gap;
        makeLabel(L"日期:", y);
        hDate = CreateWindowW(DATETIMEPICK_CLASSW, L"",
                              WS_CHILD | WS_VISIBLE | DTS_SHORTDATECENTURYFORMAT,
                              xCtrl, y, wCtrl, hCtrl, hwnd, (HMENU)ID_DATE_PICK, hi, nullptr);
        SendMessageW(hDate, WM_SETFONT, (WPARAM)hfNormal, TRUE);

        y += gap;
        makeLabel(L"时刻:", y);
        hTime = CreateWindowW(DATETIMEPICK_CLASSW, L"",
                              WS_CHILD | WS_VISIBLE | DTS_TIMEFORMAT,
                              xCtrl, y, wCtrl, hCtrl, hwnd, (HMENU)ID_TIME_PICK, hi, nullptr);
        SendMessageW(hTime, WM_SETFONT, (WPARAM)hfNormal, TRUE);

        y += gap;
        makeLabel(L"UTC 偏移 (小时):", y);
        hUtc = CreateWindowW(L"EDIT", L"8.0",
                             WS_CHILD | WS_VISIBLE | WS_BORDER | ES_LEFT,
                             xCtrl, y, wCtrl, hCtrl, hwnd, (HMENU)ID_UTC_EDIT, hi, nullptr);
        SendMessageW(hUtc, WM_SETFONT, (WPARAM)hfNormal, TRUE);

        // Buttons
        y += gap + 10;
        CreateWindowW(L"BUTTON", L"填入当前时间",
                      WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                      xCtrl, y, 130, 32, hwnd, (HMENU)ID_BTN_NOW, hi, nullptr);
        CreateWindowW(L"BUTTON", L"计算",
                      WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                      xCtrl + 140, y, 80, 32, hwnd, (HMENU)ID_BTN_CALC, hi, nullptr);

        // Separator line
        y += 46;

        // ---- Results ----
        HWND hResTitle = CreateWindowW(L"STATIC", L"计算结果",
                                       WS_CHILD | WS_VISIBLE | SS_LEFT,
                                       xLabel, y, 200, 24, hwnd, nullptr, hi, nullptr);
        SendMessageW(hResTitle, WM_SETFONT, (WPARAM)hfBold, TRUE);

        y += gap;
        int xVal = xCtrl;
        auto makeRow = [&](const wchar_t *lbl, HWND &valOut) {
            makeLabel(lbl, y);
            valOut = CreateWindowW(L"STATIC", L"--",
                                   WS_CHILD | WS_VISIBLE | SS_LEFT,
                                   xVal, y + 2, 350, hCtrl,
                                   hwnd, nullptr, hi, nullptr);
            SendMessageW(valOut, WM_SETFONT, (WPARAM)hfNormal, TRUE);
            y += gap;
        };
        makeRow(L"太阳高度角:", hLblElev);
        makeRow(L"太阳方位角:", hLblAzim);
        makeRow(L"赤纬:",       hLblDecl);
        makeRow(L"时角:",       hLblHA);
        makeRow(L"均时差:",     hLblEoT);

        // Initialize date/time to now
        onNow(hwnd);
        return 0;
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == ID_BTN_CALC) onCalculate(hwnd);
        else if (LOWORD(wParam) == ID_BTN_NOW) onNow(hwnd);
        return 0;
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow) {
    // Initialize common controls for date/time pickers
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC  = ICC_DATE_CLASSES;
    InitCommonControlsEx(&icex);

    WNDCLASSW wc = {};
    wc.lpfnWndProc   = WndProc;
    wc.hInstance     = hInstance;
    wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = L"SolarElevationCalc";

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(L"SolarElevationCalc",
                              L"太阳高度角计算器",
                              WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
                              CW_USEDEFAULT, CW_USEDEFAULT,
                              640, 540, nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return (int)msg.wParam;
}
