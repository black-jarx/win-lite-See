#ifdef _WIN32
#ifndef UNICODE
#define UNICODE
#endif
#include <windows.h>
#include <string.h>
#include "re_core.h"
#include "wl_theme.h"
#include "wl_win_util.h"

static re_state_t g_re;

static void win_refresh_dir(re_tab_t *tab) {
    re_clear_entries(tab);
    wchar_t pattern[MAX_PATH];
    wchar_t wpath[MAX_PATH];
    MultiByteToWideChar(CP_UTF8, 0, tab->path, -1, wpath, MAX_PATH);
    wsprintfW(pattern, L"%s\\*", wpath);

    WIN32_FIND_DATAW ffd;
    HANDLE hFind = FindFirstFileW(pattern, &ffd);
    if (hFind == INVALID_HANDLE_VALUE) return;
    do {
        if (wcscmp(ffd.cFileName, L".") == 0 || wcscmp(ffd.cFileName, L"..") == 0) continue;
        char name_u8[RE_MAX_NAME] = {0};
        WideCharToMultiByte(CP_UTF8, 0, ffd.cFileName, -1, name_u8, RE_MAX_NAME, NULL, NULL);
        int is_dir = (ffd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 1 : 0;
        uint64_t sz = ((uint64_t)ffd.nFileSizeHigh << 32) | ffd.nFileSizeLow;
        re_add_entry(tab, name_u8, is_dir, sz);
    } while (FindNextFileW(hFind, &ffd));
    FindClose(hFind);
    re_sort_entries(tab);
}

static LRESULT CALLBACK re_wnd_proc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE:
            wl_enable_dark_titlebar(hwnd, 1);
            win_refresh_dir(&g_re.tabs[g_re.active_tab]);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            WlCustomThemeConfig theme = wl_cached_custom_theme();
            WlRgb bg_rgb = wl_rgb_from_hex(theme.base_hex);
            WlRgb fg_rgb = theme.light_mode ? wl_rgb_from_hex(0x141C2Bu) : wl_rgb_from_hex(0xF6F9FFu);
            HBRUSH bg = CreateSolidBrush(RGB(bg_rgb.r, bg_rgb.g, bg_rgb.b));
            FillRect(hdc, &ps.rcPaint, bg);
            DeleteObject(bg);

            re_tab_t *tab = &g_re.tabs[g_re.active_tab];
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(fg_rgb.r, fg_rgb.g, fg_rgb.b));
            RECT addr = {12, 8, 800, 32};
            wchar_t wpath[RE_MAX_PATH] = {0};
            MultiByteToWideChar(CP_UTF8, 0, tab->path, -1, wpath, RE_MAX_PATH);
            DrawTextW(hdc, wpath, -1, &addr, DT_LEFT | DT_SINGLELINE);

            for (size_t i = 0; i < tab->count && i < 24; i++) {
                RECT row = {12, (LONG)(42 + i * 24), 800, (LONG)(64 + i * 24)};
                wchar_t wname[RE_MAX_NAME] = {0};
                MultiByteToWideChar(CP_UTF8, 0, tab->entries[i].name, -1, wname, RE_MAX_NAME);
                DrawTextW(hdc, wname, -1, &row, DT_LEFT | DT_SINGLELINE);
            }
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
    re_init(&g_re, "C:\\");
    if (pCmd && wcsstr(pCmd, L"--self-test") != NULL) {
        return g_re.tab_count == 1 ? 0 : 1;
    }
    HANDLE mutex = (HANDLE)wl_acquire_single_instance(L"Local\\RustExplorerSingleInstanceMutex");
    if (!mutex) return 0;

    WNDCLASSEXW wc = {0};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = re_wnd_proc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"RustExplorerWindowClass";
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, L"RustExplorerWindowClass", L"Win-Lite Explorer",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 960, 640,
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
