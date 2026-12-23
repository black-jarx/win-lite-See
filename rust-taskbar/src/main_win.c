#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include "tb_core.h"
#include "wl_theme.h"
#include "wl_win_util.h"

static tb_state_t g_tb;

static BOOL CALLBACK enum_task_proc(HWND hwnd, LPARAM lParam) {
    (void)lParam;
    if (!IsWindowVisible(hwnd) || GetWindow(hwnd, GW_OWNER) != NULL) return TRUE;
    wchar_t wtitle[TB_MAX_TITLE] = {0};
    GetWindowTextW(hwnd, wtitle, TB_MAX_TITLE);
    if (wtitle[0] == L'\0') return TRUE;
    char title_u8[TB_MAX_TITLE] = {0};
    WideCharToMultiByte(CP_UTF8, 0, wtitle, -1, title_u8, TB_MAX_TITLE, NULL, NULL);
    int active = (GetForegroundWindow() == hwnd) ? 1 : 0;
    int mini = IsIconic(hwnd) ? 1 : 0;
    tb_upsert_task(&g_tb, (uint64_t)(uintptr_t)hwnd, title_u8, active, mini);
    return TRUE;
}

static LRESULT CALLBACK tb_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            SetTimer(hwnd, 1, 1000, NULL);
            return 0;
        case WM_TIMER:
            g_tb.count = 0;
            EnumWindows(enum_task_proc, 0);
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            wl_theme_t theme;
            wl_theme_load_from_registry(&theme);
            HBRUSH bg = CreateSolidBrush(RGB(theme.surface_r, theme.surface_g, theme.surface_b));
            FillRect(hdc, &ps.rcPaint, bg);
            DeleteObject(bg);

            SYSTEMTIME st;
            GetLocalTime(&st);
            char clk[16];
            tb_format_clock(st.wHour, st.wMinute, 0, st.wSecond, clk, sizeof(clk));
            wchar_t wclk[16] = {0};
            MultiByteToWideChar(CP_UTF8, 0, clk, -1, wclk, 16);

            RECT r = ps.rcPaint;
            r.left = r.right - 90;
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(theme.text_r, theme.text_g, theme.text_b));
            DrawTextW(hdc, wclk, -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            KillTimer(hwnd, 1);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, PWSTR pCmd, int nCmd) {
    (void)hPrev; (void)pCmd; (void)nCmd;
    HANDLE mutex = wl_acquire_single_instance(L"Local\\RustTaskbarSingleInstanceMutex");
    if (!mutex) return 0;

    tb_init(&g_tb, 44);

    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = tb_wnd_proc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"RustTaskbarWindowClass";
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    RegisterClassExW(&wc);

    int sw = GetSystemMetrics(SM_CXSCREEN);
    int sh = GetSystemMetrics(SM_CYSCREEN);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"RustTaskbarWindowClass", L"Win-Lite Taskbar",
        WS_POPUP, 0, sh - g_tb.height_px, sw, g_tb.height_px,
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
