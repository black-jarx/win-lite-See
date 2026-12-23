#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include "st_core.h"
#include "wl_win_util.h"

static st_config_t g_cfg;

static LRESULT CALLBACK st_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            wl_enable_dark_titlebar(hwnd, TRUE);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            HBRUSH bg = CreateSolidBrush(RGB(g_cfg.theme.bg_r, g_cfg.theme.bg_g, g_cfg.theme.bg_b));
            FillRect(hdc, &ps.rcPaint, bg);
            DeleteObject(bg);
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(g_cfg.theme.text_r, g_cfg.theme.text_g, g_cfg.theme.text_b));
            RECT r = {24, 24, 680, 80};
            DrawTextW(hdc, L"Win-Lite Settings (Native C)", -1, &r, DT_LEFT | DT_SINGLELINE);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, PWSTR pCmd, int nCmd) {
    (void)hPrev; (void)pCmd; (void)nCmd;
    HANDLE mutex = wl_acquire_single_instance(L"Local\\WinLiteSettingsSingleInstanceMutex");
    if (!mutex) return 0;

    st_init(&g_cfg);

    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = st_wnd_proc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"WinLiteSettingsClass";
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, L"WinLiteSettingsClass", L"Win-Lite Settings",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 720, 520,
        NULL, NULL, hInst, NULL);
    ShowWindow(hwnd, SW_SHOW);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    CloseHandle(mutex);
    return 0;
}
#endif
