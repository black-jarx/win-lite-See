#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <string.h>
#include "st_core.h"
#include "wl_win_util.h"

static st_config_t g_cfg;

static LRESULT CALLBACK st_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            wl_enable_dark_titlebar(hwnd, 1);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            WlRgb bg_rgb = wl_rgb_from_hex(g_cfg.custom_theme.base_hex);
            WlRgb fg_rgb = g_cfg.custom_theme.light_mode ? wl_rgb_from_hex(0x141C2Bu) : wl_rgb_from_hex(0xF6F9FFu);
            HBRUSH bg = CreateSolidBrush(RGB(bg_rgb.r, bg_rgb.g, bg_rgb.b));
            FillRect(hdc, &ps.rcPaint, bg);
            DeleteObject(bg);
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(fg_rgb.r, fg_rgb.g, fg_rgb.b));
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
    (void)hPrev; (void)nCmd;
    st_init(&g_cfg);
    if (pCmd && wcsstr(pCmd, L"--self-test") != NULL) {
        return g_cfg.preset == WL_PRESET_LIQUID_GLASS ? 0 : 1;
    }
    HANDLE mutex = (HANDLE)wl_acquire_single_instance(L"Local\\WinLiteSettingsSingleInstanceMutex");
    if (!mutex) return 0;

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
