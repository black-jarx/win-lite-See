#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <string.h>
#include "qs_core.h"
#include "wl_theme.h"
#include "wl_win_util.h"

#define HOTKEY_ID 1

static qs_state_t g_qs;
static HWND g_edit = NULL;

static LRESULT CALLBACK qs_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            wl_enable_dark_titlebar(hwnd, 1);
            wl_apply_rounded_corners(hwnd, 2);
            g_edit = CreateWindowExW(0, L"EDIT", L"",
                WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                16, 16, 568, 32, hwnd, (HMENU)101, GetModuleHandleW(NULL), NULL);
            RegisterHotKey(hwnd, HOTKEY_ID, MOD_ALT, VK_SPACE);
            return 0;
        }
        case WM_HOTKEY:
            if (wParam == HOTKEY_ID) {
                ShowWindow(hwnd, IsWindowVisible(hwnd) ? SW_HIDE : SW_SHOW);
                if (IsWindowVisible(hwnd)) { SetForegroundWindow(hwnd); SetFocus(g_edit); }
            }
            return 0;
        case WM_COMMAND:
            if (LOWORD(wParam) == 101 && HIWORD(wParam) == EN_CHANGE) {
                wchar_t buf[QS_MAX_QUERY] = {0};
                GetWindowTextW(g_edit, buf, QS_MAX_QUERY);
                char u8[QS_MAX_QUERY] = {0};
                WideCharToMultiByte(CP_UTF8, 0, buf, -1, u8, QS_MAX_QUERY, NULL, NULL);
                qs_set_query(&g_qs, u8);
                InvalidateRect(hwnd, NULL, FALSE);
            }
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            WlCustomThemeConfig theme = wl_cached_custom_theme();
            WlRgb bg_rgb = wl_rgb_from_hex(theme.base_hex);
            WlRgb acc_rgb = wl_rgb_from_hex(theme.accent_hex);
            WlRgb fg_rgb = theme.light_mode ? wl_rgb_from_hex(0x141C2Bu) : wl_rgb_from_hex(0xF6F9FFu);
            HBRUSH bg = CreateSolidBrush(RGB(bg_rgb.r, bg_rgb.g, bg_rgb.b));
            FillRect(hdc, &ps.rcPaint, bg);
            DeleteObject(bg);

            int indices[QS_MAX_ITEMS];
            size_t count = qs_filter_indices(&g_qs, indices, QS_MAX_ITEMS);
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(fg_rgb.r, fg_rgb.g, fg_rgb.b));
            for (size_t i = 0; i < count && i < 8; i++) {
                RECT row = {16, (LONG)(60 + i * 38), 584, (LONG)(96 + i * 38)};
                if ((int)i == g_qs.selected_index) {
                    HBRUSH sel = CreateSolidBrush(RGB(acc_rgb.r, acc_rgb.g, acc_rgb.b));
                    FillRect(hdc, &row, sel);
                    DeleteObject(sel);
                }
                wchar_t wtitle[QS_MAX_TITLE] = {0};
                MultiByteToWideChar(CP_UTF8, 0, g_qs.items[indices[i]].title, -1, wtitle, QS_MAX_TITLE);
                RECT txt = {row.left + 10, row.top + 8, row.right - 10, row.bottom};
                DrawTextW(hdc, wtitle, -1, &txt, DT_LEFT | DT_SINGLELINE);
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            UnregisterHotKey(hwnd, HOTKEY_ID);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE hPrev, PWSTR pCmd, int nCmd) {
    (void)hPrev; (void)nCmd;
    qs_init(&g_qs);
    if (pCmd && wcsstr(pCmd, L"--self-test") != NULL) {
        return g_qs.count > 0 ? 0 : 1;
    }
    HANDLE mutex = (HANDLE)wl_acquire_single_instance(L"Local\\QuickSearchSingleInstanceMutex");
    if (!mutex) return 0;

    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = qs_wnd_proc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"QuickSearchPopupClass";
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    RegisterClassExW(&wc);

    int sw = GetSystemMetrics(SM_CXSCREEN);
    int sh = GetSystemMetrics(SM_CYSCREEN);
    HWND hwnd = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        L"QuickSearchPopupClass", L"QuickSearch",
        WS_POPUP | WS_BORDER,
        (sw - 600) / 2, sh / 5, 600, 380,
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
